"""Which rewritten game functions leave ecx and/or edx as they were, and how many argument bytes each takes off the stack.

The game was built with whole-program optimisation: where its compiler knew a function doesn't touch ecx or edx, the
callers keep values in them across the call (0x7CE52D keeps ecx across Value::Band2, for one). A rewrite built the
usual way may change both, so forever.dll puts these rewrites behind a small stub that keeps them
(rewrite::callable in forever/src/rewrite/rewrite.cpp). tools/land.py runs this with the other generated files.

A function counts as keeping a register when none of its instructions write it and every function it calls directly
keeps it too (an indirect call, an import or a call into the unknown counts as writing both). Only claims that are sure
are made: keeping a register the original did change would break a value given back in edx.

usage: kept_regs.py          (writes forever/src/rewrite/kept_regs.inc from your own RCT3plus.exe)
Only addresses and numbers go in the file: none of the game's code."""
import bisect, csv, os, sys
import capstone, pefile
from capstone import x86
from gamepath import HERE, game_exe

BASE = 0x400000
pe = pefile.PE(game_exe(), fast_load=True)
img = pe.get_memory_mapped_image()
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
md.detail = True

rows = list(csv.DictReader(open(os.path.join(HERE, 'docs', 'functions.csv'), encoding='utf-8')))
size = {int(r['address'], 16): int(r['size']) for r in rows}
rewritten = sorted(int(r['address'], 16) for r in rows if r['status'] == 'rewritten')

ECX = {x86.X86_REG_ECX, x86.X86_REG_CX, x86.X86_REG_CL, x86.X86_REG_CH}
EDX = {x86.X86_REG_EDX, x86.X86_REG_DX, x86.X86_REG_DL, x86.X86_REG_DH}
BOTH = 3   # bit 0: writes ecx, bit 1: writes edx
UNKNOWN = None


starts = sorted(size)
TEXT = BASE + pe.sections[0].VirtualAddress   # (the game's code)
TEXT_END = TEXT + pe.sections[0].Misc_VirtualSize


def end_of(at):
    """Where a function ends: the listed size can stop before its last instructions, so on to the next one, 0x40 at most.
    One that isn't listed (reached by a call or a jump) can go on up to the next listed one."""
    k = bisect.bisect_right(starts, at)
    after = starts[k] if k < len(starts) else TEXT_END
    return max(at + size[at], min(at + size[at] + 0x40, after)) if size.get(at) else after


def table_places(jump, at, end):
    """Where a jump through a table (jmp [reg*4 + table]) can go; None when it isn't a table of places in the function."""
    m = jump.operands[0].mem
    if jump.operands[0].type != x86.X86_OP_MEM or m.base or not m.index or m.scale != 4:
        return None
    table = m.disp & 0xffffffff
    places = []
    while BASE <= table < BASE + len(img) - 4:   # (reading on past its end only adds places: it can lose a claim, not make one)
        to = int.from_bytes(img[table - BASE:table - BASE + 4], 'little')
        if not at <= to < end:
            break
        places.append(to)
        table += 4
    return places or None


ins_memo = {}


def instructions(at):
    """A function's instructions, found by following its branches (tables among its code would read as nonsense); a jump
    through a table counts as understood. None when the function isn't known or a path can't be followed."""
    if at not in ins_memo:
        ins_memo[at] = followed(at)
    return ins_memo[at]


def followed(at):
    if not TEXT <= at < TEXT_END:
        return None
    end, todo, found = end_of(at), [at], {}
    while todo:
        a = todo.pop()
        while a not in found:
            if not at <= a < end:
                return None
            i = next(md.disasm(bytes(img[a - BASE:a - BASE + 16]), a), None)
            if i is None:
                return None
            found[a] = i
            if i.mnemonic in ('ret', 'int3'):
                break
            if i.group(capstone.CS_GRP_JUMP) and i.operands:
                op = i.operands[0]
                if op.type == x86.X86_OP_IMM:
                    if at <= op.imm < end:
                        todo.append(op.imm)
                else:
                    places = table_places(i, at, end)
                    if places:
                        todo += places
                        tables.add(a)
                if i.mnemonic == 'jmp':
                    break
            a += i.size
    return [found[a] for a in sorted(found)]


tables = set()   # the jumps through tables that were followed


writes_memo, busy = {}, set()


def writes(at):
    """The registers (bits) a function may write, its callees included."""
    if at in writes_memo:
        return writes_memo[at]
    if at in busy:
        return BOTH   # a cycle: no claim
    ins = instructions(at)
    if ins is None:
        return BOTH
    busy.add(at)
    w = 0
    end = end_of(at)
    for i in ins:
        if i.group(capstone.CS_GRP_CALL) or (i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM
                                              and not at <= i.operands[0].imm < end):
            op = i.operands[0] if i.operands else None
            if op is not None and op.type == x86.X86_OP_IMM:
                w |= writes(op.imm)
            else:
                w = BOTH
        elif i.mnemonic == 'jmp' and i.operands and i.operands[0].type != x86.X86_OP_IMM and i.address not in tables:
            w = BOTH   # a jump through a register or the like: may leave the function
        try:
            _, written = i.regs_access()
        except capstone.CsError:
            w = BOTH
            written = ()
        if any(r in ECX for r in written):
            w |= 1
        if any(r in EDX for r in written):
            w |= 2
        if w == BOTH:
            break
    busy.discard(at)
    writes_memo[at] = w
    return w


def popped(at, seen=()):
    """The argument bytes a function takes off the stack (its ret's number), or None when it isn't clear."""
    ins = instructions(at)
    if ins is None or at in seen:
        return None
    found = set()
    end = end_of(at)
    for i in ins:
        if i.mnemonic == 'ret':
            found.add(i.operands[0].imm if i.operands else 0)
        elif i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type == x86.X86_OP_IMM and not at <= i.operands[0].imm < end:
            p = popped(i.operands[0].imm, seen + (at,))   # a tail call: what that one takes
            if p is None:
                return None
            found.add(p)
    return found.pop() if len(found) == 1 else None


lines, kept, unclear = [], 0, 0
for at in rewritten:
    keep = BOTH & ~writes(at)
    if not keep:
        continue
    n = popped(at)
    if n is None or n % 4 or n > 64:
        unclear += 1
        continue
    kept += 1
    lines.append(f'{{{at:#08x}, {keep}, {n}}},')
out = os.path.join(HERE, 'forever', 'src', 'rewrite', 'kept_regs.inc')
with open(out, 'w', encoding='utf-8', newline='\n') as f:
    f.write('// Made by tools/kept_regs.py: {address, registers the original keeps (1 ecx, 2 edx), argument bytes it pops}\n')
    f.write('\n'.join(lines) + '\n')
print(f'{len(rewritten)} rewritten; {kept} keep ecx or edx ({unclear} more left out: their argument bytes are unclear)')
print(f'wrote {out}')


# ---- the other way round: does any caller count on a register that isn't in the list? ---------------------------------------
IDLE = {'push ecx', 'lea ecx, [ecx]', 'mov edi, edi'}   # (room made on the stack, and filling between instructions)
STACK_CHECK = 0xde120d   # a debug build's check of esp after a call: it saves ecx and edx and puts them back
one_memo = {}


def one(a):
    if a not in one_memo:
        one_memo[a] = next(md.disasm(bytes(img[a - BASE:a - BASE + 16]), a), None)
    return one_memo[a]


def reads_first(a, regs, deep=0):
    """Where code starting at a reads one of these registers before writing it (in the calls it makes too), or None."""
    todo, seen = [a], set()
    while todo:
        a = todo.pop()
        while a not in seen and len(seen) < 80:
            seen.add(a)
            i = one(a)
            if i is None:
                break
            ops = i.op_str.split(', ')
            mine = len(ops) == 2 and i.operands[0].type == x86.X86_OP_REG and i.operands[0].reg in regs
            if mine and (i.mnemonic in ('xor', 'sub') and ops[0] == ops[1] or i.mnemonic == 'or' and ops[1] == '0xffffffff'):
                break   # (set to 0 or -1, whatever it was)
            if f'{i.mnemonic} {i.op_str}' not in IDLE:
                try:
                    read, written = i.regs_access()
                except capstone.CsError:
                    break
                if any(r in regs for r in read):
                    return a
                if any(r in regs for r in written) or i.mnemonic in ('ret', 'int3'):
                    break
                if i.group(capstone.CS_GRP_CALL) and i.operands[0].type == x86.X86_OP_IMM and i.operands[0].imm == STACK_CHECK:
                    a += i.size
                    continue
                if i.group(capstone.CS_GRP_CALL):
                    if i.operands[0].type == x86.X86_OP_IMM and deep < 2 and TEXT <= i.operands[0].imm < TEXT_END:
                        if reads_first(i.operands[0].imm, regs, deep + 1):
                            return a
                    break
                if i.group(capstone.CS_GRP_JUMP):
                    if i.operands[0].type != x86.X86_OP_IMM:
                        break
                    todo.append(i.operands[0].imm)
                    if i.mnemonic == 'jmp':
                        break
            a += i.size
    return None


keeps = {int(l[1:].split(',')[0], 16): int(l.split(',')[1]) for l in lines}
if os.environ.get('KEPT_LIST'):   # (to try the check on another list)
    keeps = {int(l[1:].split(',')[0], 16): int(l.split(',')[1]) for l in open(os.environ['KEPT_LIST']) if l[0] == '{'}
ours, counted = set(rewritten), {}
for f, n in size.items():
    code = bytes(img[f - BASE:f - BASE + n])
    k = code.find(b'\xe8')
    while 0 <= k <= n - 5:
        to = (f + k + 5 + int.from_bytes(code[k + 1:k + 5], 'little')) & 0xffffffff
        if to in ours:
            for bit, regs, name in ((1, ECX, 'ecx'), (2, EDX, 'edx')):
                if not keeps.get(to, 0) & bit:
                    where = reads_first(f + k + 5, regs)
                    if where:
                        counted.setdefault((to, name), []).append((f + k, where))
        k = code.find(b'\xe8', k + 1)
for (to, name), at in sorted(counted.items()):
    print(f'NOT KEPT: {name} by {to:#x}, but the caller at {at[0][0]:#x} reads it after, at {at[0][1]:#x} ({len(at)} calls)')
if counted:
    sys.exit(f'{len(counted)} registers callers count on would be lost')
print('no caller counts on a register that would be lost')
