# How EE GCC 2.95.3 decides: a source-level guide for matching

This explains, from the compiler's own source, why a function that already does the right thing still comes out
with different registers, instruction order, hoisted constants or loop shape. Read it with
[hard_partials_lessons.md](hard_partials_lessons.md): that doc lists symptoms and the levers that matched real
functions; this one gives the rule behind each, so you can predict what a source change will do before you try it.

Status: version 1, 2026-12-16. Every rule below was read in the GNU source and, where marked **checked**, compared
with a real dump from our build.

## 0. Getting the source and the dumps

- **Compiler source.** The retail compiler is Sony's EE build of GCC 2.95.3 (`tools/cc/eegcc-2.95.3-V1.36-vecmark`).
  Its machine-independent passes (loop, cse, gcse, flow, local/global allocation, reload, scheduling, jump,
  delay slots) are GNU GCC 2.95.3's. The R5900 back end (instruction patterns, costs) is Sony's and is not in the
  GNU tarball, so exact costs and the ready-list latencies may differ; the rules below don't depend on them.
  Get the GNU source (not in the repo):
  ```bash
  mkdir -p ~/gcc-src && cd ~/gcc-src && curl -sSfLO https://ftp.gnu.org/gnu/gcc/gcc-2.95.3/gcc-core-2.95.3.tar.gz && tar xzf gcc-core-2.95.3.tar.gz
  ```
  Files: `gcc/loop.c`, `cse.c`, `gcse.c`, `flow.c`, `local-alloc.c`, `global.c`, `reload1.c`, `haifa-sched.c`,
  `jump.c`, `reorg.c`, `rtlanal.c`, `toplev.c` (pass order and `-O2` flags, `rest_of_compilation`).
- **Dumps.** `scripts/rtl_dump.sh <file.cpp> "<letters>"` writes `rtl_dumps/<unit>.cc.<pass>`. Delete stray
  `*.cc.*` files in the repo root afterwards. The letters:

  | Letter | Pass | File | Use it for |
  |---|---|---|---|
  | `-dr` | RTL as expanded | `.rtl` | what the source turned into, before any optimisation |
  | `-dj` | first jump | `.jump` | |
  | `-ds` | cse | `.cse` | which values were shared (same pseudo) |
  | `-dG` | gcse | `.gcse` | copy propagation, PRE |
  | `-dL` | loop (both passes) | `.loop` | hoisting, givs, strength reduction, loop reversal |
  | `-dt` | cse2 | `.cse2` | |
  | `-df` | flow | `.flow` | lifetimes, dead stores, REG_N_REFS |
  | `-dc` | combine | `.combine` | |
  | `-dN` | regmove | `.regmove` | |
  | `-dS` | sched1 | `.sched` | ready lists before allocation |
  | `-dl` | local-alloc | `.lreg` | per-pseudo refs/live length, block-local allocation |
  | `-dg` | global-alloc + reload | `.greg` | allocation order, spills |
  | `-dR` | sched2 | `.sched2` | final order before delay slots |
  | `-dJ` | jump2 | `.jump2` | cross-jumping (tail merging) |
  | `-dd` | delay slots | `.dbr` | what went into each branch delay slot |

  `scripts/rtl_alloc.py` summarises the `.lreg`/`.greg` priorities.

## 1. Pass order at -O2

`toplev.c: rest_of_compilation`, with the flags `-O2` turns on (`cse-follow-jumps`, `cse-skip-blocks`, `gcse`,
`expensive-optimizations`, `strength-reduce`, `rerun-cse-after-loop`, `rerun-loop-opt`, `caller-saves`,
`force-mem`, `schedule-insns`, `schedule-insns2`, `regmove`; we add `-fforce-addr`):

```
expand → jump → cse → jump → gcse → loop (pass 1) → loop (pass 2, "rerun") → jump → cse2 → flow → combine
→ regmove → sched1 → local-alloc → global-alloc + reload → sched2 → jump2 (cross-jump) → dbr (delay slots) → final
```

Consequences you can use:
- **Loop runs twice.** The `.loop` dump shows every loop twice. Pass 2 sees pass 1's hoisted insns and reduced
  givs, so a decision can change between the passes (loop reversal, section 3.3, only ever happens in pass 2 here).
- **Scheduling happens twice**, on pseudos (sched1, sets live lengths and so allocation priorities) and on hard
  registers (sched2, sets the final order). Delay slots are filled after sched2, from sched2's order.
- **Cross-jumping runs after reload**, so whether two tails merge depends on the registers they ended up in.

## 2. Allocation: who gets a register first

### 2.1 Priority (`global.c: allocno_compare`, `local-alloc.c: QTY_CMP_PRI`)

```
priority = floor_log2(refs) * refs / live_length * 10000 * size
```
- Higher priority is allocated first and takes the first free register in the allocation order. Ties go to the
  **lower pseudo number**, which is the value created first during expansion (roughly source order).
- `refs` is **weighted by loop depth** (`flow.c`: `REG_N_REFS (regno) += loop_depth`, depth 1 outside loops, 2 in
  a loop, 3 in a nested loop). A value used 8 times inside a loop has refs 16, not 8.
- `floor_log2(refs)` makes 1 ref worth 0 and 2-3 refs worth 1 per ref: a value used once never beats anything.
- `live_length` is counted in insns **after sched1**, so moving a use in the source changes it only if the
  scheduler keeps that order.
- Local-alloc (values that live in one basic block) runs before global-alloc and takes its registers first.

**Reading it:** when retail gives value A a register and spills B, and ours does the reverse, compute both
priorities from the `.lreg` dump (refs and live length are printed per pseudo). To lower a value's priority:
fewer references (read it into a temporary, or reread a member), a longer life (use it earlier or later), or move
its uses out of the loop. To raise it, the reverse.

**Ties (`local-alloc.c: combine_regs`, 2026-12-16).** Local-alloc gives an insn's output the register of an input
that dies there, but only between two *local* values. So:
- `x = a + b` where `a` is a named variable used in other blocks (a global pseudo): the sum can't share `a`'s
  register and ties to `b` instead (`addu v1, a1, v1` in retail, where ours tied to the first operand). Making a
  value a variable that is also used elsewhere, or not, flips this (PATHI_queuenode's `wait`).
- A value copied into an argument register dies there only if nothing reads it later: `store v; f(..., v)` ties `v`
  to the argument register (`sra a2, ...; sw a2`), while a store *after* the copy keeps `v` in its own register and
  leaves a `daddu a2, v1` (PATHI_serviceaction: write the field that is passed last).
- `li 1; sllv` sharing one register in retail but not in ours: the shift result is a global pseudo, so the local
  constant can't tie to it.
- One variable reused for two unrelated values is one global pseudo with the sum of the refs and the union of the
  lives; two variables get two priorities. A saved-register swap between two long-lived values can come from that
  (PATHI_queuenode: the byte count and the volume, s2/s3). Likewise several block-scope locals of the same kind
  (`PATHNODE* node` in four cases) versus one function-scope local change the allocation everywhere they are used.

**An inline call sets its parameters in parameter order (`integrate.c: expand_inline_function`, 2026-12-17).**
Each argument that isn't already a register (an address such as `sp + 0xb0`) is copied into the parameter's pseudo,
`this` first, then the others in order. When two such addresses feed one asm and nothing else separates them, sched1
keeps them in that order (equal priority and weight, so the lower luid wins), the first lives longer, and local-alloc
gives the later one v0. `b * a` on a member `operator*` therefore sets &b before &a; retail's DrawPatches set &a
first (a helper taking `(a, b)` reproduces it). A pair of operand registers swapped right before an inlined asm
points at the order the arguments were passed in.

**One counter for several loops is one pseudo (2026-12-17).** `int i;` at function scope reused by four `for` loops
is one global pseudo with the refs and lives of all of them, so its priority (and the register each loop's counter
and reduced pointer get) differs from four `for (int i = 0; ...)` counters. DrawPatches' last loop had its counter
and entry pointer swapped (s1/s2) until each loop got its own `i`.

**Checked:** `cIrradiance::Rotate` (57%): retail spills matrix element m01, ours keeps it. m01 has 8 uses in the
loop (refs 16), more than any row value, so ours gives it a register first. The source must have read m01 in a
way that gave it fewer counted refs, or spread its uses so the live length is longer.

### 2.2 Spill-slot order (`reload1.c`)

Spilled pseudos get stack slots in **pseudo number order** (`for (i = LAST_VIRTUAL_REGISTER + 1; i < max_regno;
i++) alter_reg (i, -1)`). A rotated set of spill slots means the spilled pseudos were created in another order:
look at declaration order, which temporary is named, and the GCSE hash order (lessons 3.8).

**Reload registers are handed out round-robin.** A pseudo that got no hard register and is rematerialised
(a constant mask, say) is loaded into a reload register at each use. `allocate_reload_reg` starts its search at
`last_spill_reg + 1`, and that counter runs across the whole function, so which register a late constant gets
depends on how many reloads came before it anywhere in the function. Different registers for the same
rematerialised constants (renderFlashes__11cCrowdMan2d, 2026-12-16) point at a different number of earlier
reloads, not at the code around the constant.

**An ignored call result still occupies v0.** A call to a function declared with a return value is a
`call_value` even when the result is discarded: it sets v0 with a REG_UNUSED note, and local-alloc doesn't give v0
to a constant born right after the call, so the constant takes v1 and a later reload gets v0. The fix is the callee's
true prototype: `void sceGsResetGraph(...)` matched cPS2GraphicsMan::ApplyDisplayMode (2026-12-16, 99.45% to MATCH).
When two registers are swapped just after a call whose result is unused, check the callee's return type.

**The float-to-int scratch is always an FP reload register, never the int's home.** EE GCC refuses SImode in
every FP register (`register int r asm("$f3")` and `asm("$f4")` both fail with "register number isn't suitable for
data type", checked 2026-12-17), so in `cvt.w.s $fN, $fM; mfc1 $v0, $fN` the $fN is the SFmode scratch reload
picks, not a register the int was allocated to. A different $fN is a reload difference (see above), not a sign that
the int lived in the FP unit.

### 2.3 Preferences travel through a variable that is reused (`global.c: expand_preferences`)

`expand_preferences` runs once, in insn order: when a pseudo dies in an insn that sets another global pseudo and the
two don't conflict, each gets the other's hard-register preferences. So a pointer that dies in a load into a float
variable inherits every preference that variable picked up anywhere in the function, including a GPR from a much later
`(set (reg a1-pseudo) (fix (reg var)))` (a float converted for a call argument). With that preference the pointer
claims the register in pass 0 of `find_reg`, and a higher-priority pseudo that conflicts with it skips it
(`regs_someone_prefers`). A variable reused for an unrelated later value is the usual source: in
`cSSXAudio::UpdateMusic` the air time was reassigned to hold the music volume; giving the volume its own variable
moved the predictor pointer and the sim-done flag to retail's a2/a1 (2026-12-16, 99.70% -> 99.78%). The `-dg` dump
shows the result as `;; N preferences:` (pruned to the pseudo's class, so a float's GPR preferences aren't printed).

**Tying in local-alloc (`combine_regs`).** An insn's output is tied to an input that dies there only if the input
has a quantity (it is local to the block and dies once); for an asm with an `"=f"` output any dying input qualifies.
For a commutative op the first operand is tried first. A widening cast changes which register an `or` with a
constant ties to: `(unsigned long)(int expr) << 32` tied the `or` to the constant's register, `(unsigned long)
(unsigned int)(expr) << 32` to the shifted value (`DrawSpecularPass`, 2026-12-16).

## 3. The loop optimiser (`loop.c`)

**Exit-test rotation (`stmt.c: expand_end_loop`).** When a loop body starts with an exit to the loop's own end
label (a `break` in `while (1) { if (c) break; ... }`) and the body doesn't end in a conditional jump, the exit
test is moved to the bottom and an entry jump added. A `return`, or a jump to any other label, is not the loop's
end label, so it keeps the test at the top (iSPCH_ChooseSentence, 2026-12-16: 74.30% -> 83.33%). A do-while whose
condition is an `&&` still gets rotated.
The scan doesn't stop at the first exit: it keeps going up to 30 insns past it and moves everything up to the
*last* jump to the end label it saw. So in `while (1) { if (n == 0) { if (more) { ...; continue; } break; } body; }`
the whole `if` block (with the code before the `break`) goes to the bottom, while `if (more == 0) break;` first
moves only the two tests and leaves the rest at the top (CDVD_scandir, 2026-12-16: 86.29% -> MATCH; LobbyMSort's
merge loop the same way).
**Exit-test copy (`jump.c: duplicate_loop_exit_test`).** After rotation, the first jump pass copies the moved
test in front of the loop (so it no longer starts with a jump) unless the test contains a label, a call, a
`LOOP_CONT`/`LOOP_BEG` note or more than 20 insns. If retail enters a loop with a jump to its bottom test and ours
has a copy of the test at the top, the original moved more than a plain test: look for a call or a second branch
that rotation took along (the rule above).

### 3.1 Hoisting invariants: the move budget (`move_movables`)

Each loop-invariant insn (a constant load, `this + offset`, a member address) is a *movable*. They are considered
in insn order, and each is moved out of the loop only if

```
threshold * savings * lifetime >= insn_count        (2 * insn_count if the reg was already moved once)
threshold starts at (loop has a call ? 1 : 2) * (1 + n_non_fixed_regs), and drops by 3 after every move
```
- `insn_count` is the loop's real insn count, printed as "Loop from A to B: N real insns".
- `lifetime` is the distance in insns from where the register is set to its last use, printed as "(life N)".
- `savings` is 1, more if equal movables were merged ("done move-insn matches").
- The dump prints "moved to" or "not desirable" for each.

**Checked** on `cDynamicSprayFX::updateChunkySpray` (loop with calls, so threshold about 64, `insn_count` 129):
the first movable (life 33) is moved, the budget falls 64, 61, 58 ... and from the eighth on only
registers with life at least 4 still pass (43 × 4 = 172 ≥ 129); every life-1 constant prints "not desirable".
Every decision for that loop in the dump follows the formula.

**Block notes count in `lifetime`.** loop.c's luids step on every real insn and on every note with a negative
line number, which includes NOTE_INSN_BLOCK_BEG/END. An argument evaluated before an inlined call (the
`%hi(s_defaultDrawState)` of `SetDrawState(sDrawState::s_defaultDrawState)`) and used inside the inline body gets
the inline's block notes added to its life: life 3 instead of 1 in cCrowdMan2d::renderFlashes, so it passes a
budget a life-1 constant would fail (2026-12-16). Writing the copy as `*CurrentDrawState() = state;` expands the
left side (the inline accessor and its notes) first, so the address is set right before its use (life 1). A constant
folded into an expression (`(mode << 22) & 0x400000`) is set right before its use; computed into a local before the
word is loaded (`int value = ...; x = (x & mask) | value;`) it gets life 2 and can be hoisted. Both together
matched renderFlashes (2026-12-17).

What this means in practice:
- **A constant used immediately after it is loaded (life 1) is hoisted only early in a small loop.** In a big loop,
  or a loop with a call (half the budget), it stays inside.
- **Order matters.** Earlier movables use up the budget. An extra movable near the top of the loop (a constant,
  an address) can push a later one out.
- **The loop's size matters.** Adding or removing insns anywhere in the loop changes every decision. That is how
  `cIrradiance::AddDirectional` matched: computing `3z² − 1` inside the loop (more insns at the first pass) gave
  retail's set of hoisted constants and kept rows 7..9 indexed (lessons, "The loop pass's move budget").
- A hoisted constant becomes a register live across the whole loop, often callee-saved; a constant left inside is
  rematerialised (`lui/mtc1`, `lwc1 x(gp)`) at each use. So "retail compares against fs0, ours loads 1.0 again"
  is a hoisting difference, and through it an allocation difference.
- **A one-insn change can be the whole difference.** `cFEStateMountainRoom::updateMarkers` (2026-12-16, Worker B):
  its innermost loop had 256 real insns at the second loop pass, and `this + 0x58` (life 2, savings 2) passed at
  exactly 256. Holding the call result in an `unsigned long` adds its sign extension to the loop (257 insns), the
  address stays inside like retail's, and the function matched. Count the loop (`-dL`) before trying text forms:
  if the decision is one insn away, look for a type that is wider or narrower than needed in the loop body.
- **Two copies of one constant in a loop (combine_movables).** loop.c merges a later movable constant into an
  earlier equal one when the earlier is as wide or wider, so a QImode store of `'%'` after an SImode compare with
  `'%'` shares one register. Retail keeping two means the second was never a movable: in `TagFieldSetString`
  (2026-12-16, Worker B) the store's value is a variable set before the loop. It has to be `long`: cse folds an
  int or char variable (the compare's own mode) back into the compare's constant.

### 3.2 Induction variables and strength reduction (`strength_reduce`)

The loop counter is a *biv*; an address or value computed from it (`base + i*4`) is a *giv*. A giv is turned into
its own stepped pointer ("reduced") unless

```
lifetime * threshold * benefit < insn_count     → "giv of insn N not worth while"
threshold = (loop has a call ? 1 : 2) * (3 + n_non_fixed_regs)
```
A giv that needs a multiply is never reduced; a negative benefit (printed as a negative number) is never reduced.
Givs with the same step are combined into one pointer ("giv at X combined with giv at Y"). So:
- **Indexed in retail, stepped pointer in ours:** the giv was reduced in ours and not in retail, so retail's
  insn count was larger, its giv's lifetime shorter, or its benefit lower. Count insns in both.
- **One pointer in ours, two in retail:** the givs were combined in ours; in retail they had different steps or
  bases, e.g. one went through a different struct or array.
- **A pointer passed as an argument (`&loader->DataPtr`) is a DEST_REG giv and is never combined** with the
  element pointer (`combine_givs_p` only folds a giv into a DEST_ADDR use), so it gets its own stepped register.
  Retail computing it as `element + offset` at each use means it wasn't a giv there. A pointer walked as a biv
  (`p = base; ...; p++`) instead of `&base[i]` gives that: `&p->field` is then a giv with mult 1 and a benefit
  of about 3, "not worth while", so it stays `p + offset` at each use (cRider::loadRider, 2026-12-16, 97.85% ->
  98.26%). The biv's init is then before the loop entry test (a reduced giv's init comes after it, in the
  preheader), which can show in the entry branch's delay slot.
- **Which add values can combine (`simplify_giv_expr`, 2026-12-17).** A register in a giv's add value is expanded
  to the movable that set it only if that movable belongs to the *current* loop pass and its source is a PLUS, MULT,
  ASHIFT, CONST_INT or SYMBOL_REF. So `base + 0x8C` hoisted in pass 2 becomes `(plus base 0x8C)` and combines with
  the other fields of the same element, while a register hoisted in pass 1, or set by a LO_SUM (a constant address
  such as `&table[0].field`) or a copy, stays a plain register: that giv can't be combined with the others and, if
  not worth while, is left as `i*size` (a reduced biv) + register at each use (EnumerateDisplayModes' 0x90 word).
- **A counter-derived value whose init sits after the loop entry test is a giv, not a running sum.** A source
  variable stepped by `v += step` is a biv set before the loop, so its init lands before the entry test (in the
  test's delay slot or above it). `int v = j * step;` in the body is a giv of the counter: strength reduction gives it
  a new register initialised in the preheader, after the test, with the same `addu v, v, step` in the loop
  (BuildPacket's strip loop, 2026-12-17: 86.65% -> 87.85%).
- **gcse PRE hoists a loop-invariant frame address out of a loop.** An address like `sp + 16` (a local array's base)
  computed in a loop body is partially redundant (available on the back edge), so PRE inserts it before the loop
  (often before an earlier array-constructor loop) and the loop sees a plain register: a giv built on it is
  initialised by a copy of that register, not by a fresh `addiu t5, sp, 0x10` (GetTexel, 2026-12-16/17, unsolved).
- **A giv set in conditional code can't derive another giv past a label** (`update_giv_derive` sets
  `cant_derive`): an address taken from it after an `if` is not a giv. Such a giv is not replaceable, though, so
  reducing it leaves a copy where it is set (loadRider: 98.09%).

### 3.3 Loop reversal (`check_dbra_loop`)

A counting-up loop `for (i = 0; i < n; i++)` is turned into a counting-down one (`bgez`/`bgezl` on a decrementing
counter, dump "Can reverse loop" / "Reversed loop and added reg_nonneg") when, in that loop pass, the counter has
**no givs left** and every insn that mentions it is either its increment or the final compare
(`no_use_except_counting`). With strength reduction, pass 1 reduces the givs, so in pass 2 the counter is "only
counting" and gets reversed.

So **retail counting up (`slti`, `bnez`) while ours counts down** means that in retail's pass 2 the counter
still had a use other than counting: a giv that pass 1 left unreduced ("not worth while", section 3.2), or a
plain use (the counter passed to a call, compared with something, converted to float). Look in retail's loop for
a register derived from the counter. `updateChunkySpray`'s landing loop is in this state (open).
The exact test (`check_dbra_loop`, 2026-12-16): `no_use_except_counting` starts true only if the biv has **no givs
at all** (`bl->giv_count == 0`) and the loop has **no extra exit** (`loop_number_exit_count`), then every insn
mentioning the biv must be its increment or one of the last two insns (compare and branch). A giv that pass 1 left
unreduced is still a giv of the counter in pass 2, so the loop is not reversed even if pass 2 then reduces it.
Whether pass 1 reduces a borderline giv (benefit × lifetime × threshold close to the insn count) depends on the
loop's size: in updateChunkySpray, adding six test insns to the 131-insn landing loop was enough to keep it
counting up.

## 4. CSE: when a value is shared (`cse.c`)

CSE works on *extended basic blocks*: it follows a path through jumps (`-fcse-follow-jumps`) and skips over
blocks (`-fcse-skip-blocks`), so a constant or a load at the top of a path is reused further down that path,
even across a branch, as long as the path has one entry. At a join (a label with two predecessors) its table is
cleared.

- **One constant register shared by several uses in ours, a fresh load per use in retail:** retail had a join (an
  `if`, a loop head) between the uses, or the uses were in different paths. Example: in `updateChunkySpray` ours
  loads 1.0 once for the first clamp and CSE shares it with the second clamp and later code; retail reloads it.
- The shared register then counts as one pseudo for allocation, with all those refs (section 2.1).
- **A named constant is only a separate value if it isn't `const` (2026-12-17).** `const float limit = 1.0f;` is
  folded to the literal by the front end and compiles exactly like `1.0f`. A plain `float limit = 1.0f;` is a user
  variable: its own pseudo, set where it is declared. Declared at the top of a loop body (before a branch) and used
  by two later clamps, it gave updateChunkySpray retail's clamp code: the compares use the hoisted 1.0 and each
  clamp result is preset with a fresh `lui/mtc1` (98.05% -> 98.81%).
- **A local set several times in one block is one interval to local-alloc (2026-12-17).** A user variable assigned
  three times in a straight-line chain (`r = (r * x + c) * x + d;` three times) gets a quantity, so its output
  ties are refused at each assignment, but the quantity spans from its first set to its last death and is
  allocated by priority: with more refs than the temporaries between the assignments it takes the first free
  register over the whole chain and pushes those temporaries to the next one (BuildDepthFogTable's exp series).
- **Which paths cse follows (`cse.c: cse_end_of_basic_block`, checked 2026-12-17).** The fall-through scan stops
  at the first CODE_LABEL. A conditional jump is followed when its label has one use and is preceded by a barrier
  (the else arm of an if/else: "TAKEN"), or when it jumps around a block with no labels in it (`if (c) x = k;`
  with no else: "AROUND", cse continues after the skipped block). So an `if` without an else lets cse carry a
  value straight past it, while an if/else or a `?:` ends the path at its join label (the then arm falls into it).
  At most 9 followed jumps per path (PATHLENGTH 10). resolveItemMotion__14cWipeoutMotion (98.85% -> MATCH): a
  stack temporary's address computed in the push block was reused (kept in s0) for a call argument three `if`s
  later because the clamp between them was `if (extra < k) extra = k;`; the PSP's `extra = half < k ? k : half`
  (half evaluated twice) ends the path and the address is formed at the call as in retail. When retail forms a
  frame address (or reloads a constant) at a later use that ours shares from an earlier block, look for an `if`
  in between that retail wrote with an else arm or as a ternary.
- gcse (`gcse.c`) later does copy propagation and partial redundancy elimination across the whole function: a copy
  at a join that retail keeps and ours doesn't is usually gcse (lessons 3.9).
- **GCSE's PRE is pure lazy code motion** (`lcm.c: pre_lcm`, no availability). An expression is only shared with
  a later copy if its first computation is *anticipatable* at the start of its block, i.e. no operand is set
  earlier in that block. The function's first block holds the copies of the incoming arguments, so `offset % 0x800`
  in the first block is never shared with a later `offset / 0x800`; put a branch before it and it is
  (CDVD_readstep, 2026-12-16: 91.33% -> 98.78%). A branch that is still a branch at GCSE time but ends up as a
  `movn`/`movz`: an if/else whose arm is two insns (a load and a subtract), which the first jump pass can't turn
  into a conditional move (it needs a single-insn arm) but a later pass can after CSE.
- **gcse's cprop only uses sets that reach the start of the block** (`cprop_insn` tests `cprop_avin` of the use's
  block). A pointer set to a constant in an earlier block is replaced by the constant in every later address
  (`(mem (reg p))` becomes `(mem (const_int))`), while a set in the same block is left to cse and combine. Combine
  folds `(set p C)` into the one store that uses it when p dies there. So a constant address kept in a register in
  retail (cPS2GraphicsMan::Init's `lui a1, 0x7000; sd zero, 0(a1)` next to an `$at` store of the +8 half) means the
  constant didn't reach that use at gcse time or the pseudo was spilled and rematerialised by reload (2026-12-17).
- **With `-fforce-addr` every constant address starts as its own pseudo (2026-12-17).** `*(u_long*)0x70000008 = 0`
  expands to `(set rN 0x70000008)` plus `(set (mem rN) 0)` (`-dj`), and combine folds the set into the store when rN
  dies there, giving `sd $0,0x70000008` (gas expands it with `$at`). A constant address left in a named register
  (`lui a1, 0x7000; sd zero, 0(a1)`) is that pseudo surviving combine: its set had a second use, or was in another
  block and gcse cprop didn't replace it.
- **PRE also hoists loop-carried increments.** A pointer bumped once per pass of an outer loop (`p += 4`) can get
  its `p + 4` computed at the top of the loop body into a new register (LCM's earliest point), which then lives
  across everything in between. LobbyMSort: retail does this for one pointer, ours for two.
- **PRE's new registers are numbered in hash-bucket order** (`pre_delete` walks the expression table bucket by
  bucket). The bucket is a hash of the RTL, which includes the operands' pseudo numbers, so which of two PRE'd
  values gets the lower pseudo (and so the lower spill slot, section 2.2) depends on those numbers, not on source
  order (PATH_createstream, iSPCH_ChooseSamples).
- **PRE's inserted copies are in expression-index order, not hash order.** `pre_insert` walks the expressions by
  index (the order they were first seen while the table was built, i.e. insn order), so the `PRE/HOIST: end of bb N,
  insn I, copying expression E` lines come out sorted by E while the reaching pseudos are numbered by hash. Two
  independent copies keep that order through both schedulers. renderBigRadio (2026-12-16): `this + 0x494` is
  expression 57 and `sp + 0x120` expression 61, so the texture base is set before the widths base; reading
  `widths[i]` before the texture in the loop body swaps the expressions but also the order the givs are created in.
  **A reference splits the two orders (2026-12-17, matched it).** `const float& width = widths[i];` at the top of
  the body computes the element address (and so `sp + 0x120`) first, which sets the expression order, but the load
  through it comes after the texture load, so the texture giv is still created first. A `const float*` to the
  element does the same. To swap PRE's insertion order without moving a load, take the address early.

- **A copy of an address register in retail can be an inline's parameter.** An inline's parameter is a pseudo
  set from the argument; when several inline calls take the same `&array[i]`, cse makes the later ones copies of
  the first and they keep their own registers (`daddu a2, v0, zero`). Written out without the inline, cse folds
  the addresses into one register with offsets (`cGraphMenuItem::render`, 2026-12-16).
- **An inline's parameter also changes how an array-member address is summed.** `&this->arr[n].text` passed
  straight to a call comes out `this + (n*size + off)` (`addiu off; addu this`); passed to an inline wrapper that
  forwards it, it comes out `(n*size + this) + off` (`addu this; addiu off`). onUpdate__13cOVStateHUD1P
  (2026-12-17): retail's textSmartLimit destination had the second form because it went through cFont's 4-argument
  inline `textSmartLimit(str, width, dest, max)` (in the PSP map), like the textExtent wrapper beside it.
- **A zero copied from an unrelated flag's register (`daddu b, a, zero`) can be two bools.** In
  onUpdate__13cOVStateHUD1P (2026-12-17) retail's countdown flag started as a copy of `eventSet`'s zero. Only the
  PSP's form gave it: `bool countDown = false;` at the top of the block and `countDown = isTimed && !noCheckPoints;`
  (a bool from a bool expression). An int flag, or a bool set through an if or a ternary, gave `daddu b, zero, zero`
  (mechanism not traced; likely cse finding the other bool's register in the class of 0).

- **cse puts an operand with a known constant value second** (`fold_rtx`, 2026-12-17, worker A). For a commutative
  op, once cse knows op0 is a constant (a `li`/`lui` it saw set in the same extended block), it swaps it into the
  second position, even when the constant doesn't fit the insn and stays in a register. So `and a0, a0(const), v1`
  in retail, with the constant as the first source operand, means cse did not know that register's value there; no
  expression order, named-constant local, `&=` or inline helper written next to the use changes it
  (PATHI_serviceaction's handle mask; the .rtl dump has the constant first, the .cse dump second). Tree-level fold
  already puts a literal constant second.
- **`lh` versus `lhu` for a halfword that is only copied** (2026-12-17, worker A). A short field stored straight into
  another halfword is a HImode move (`lhu`/`sh`). Retail's `lh` means the value went through an int: a block-local
  `int current = track->Node;` and then the store gives `lh`; a function-scope variable reused for it also gives `lh`
  but in another register (a global pseudo); casts in the store expression don't (PATHI_serviceaction).

## 5. Flow: dead stores and lifetimes (`flow.c`)

- A store to memory followed by another store to the same address with no read in between is deleted
  (`mem_set_list`). So writing a stack temporary twice keeps only the second store.
- Flow computes `REG_N_REFS` (weighted by loop depth) and `REG_LIVE_LENGTH`, the inputs of section 2.1. It also
  sets loop depth from the `LOOP_BEG`/`LOOP_END` notes, so anything the loop pass moved out of the loop stops being
  weighted.

## 6. Scheduling (`haifa-sched.c`)

Both scheduling passes pick from the ready list with `rank_for_schedule`, in this order:
1. Higher **priority** (the length of the longest dependence chain from this insn to the block's end, in
   latencies).
2. sched1 only: the insn that adds **less register pressure**.
3. Relative to the insn just scheduled: prefer one that does **not** depend on it (or depends with latency 1),
   then an anti/output dependence, then a true dependence.
4. The insn with **more insns depending on it**.
5. **Original order** (the lower insn number, i.e. source order).

Two observed consequences (2026-12-16). Rule 2 counts a pseudo dying in an insn as -1: in setRankedSettings the
argument load `a0 = this->field` (where `this` dies) beats `a1 = byte load` (weight 1), so the byte load comes second.
And the copy of a call's result into a pseudo is issued straight after the call (onCreateScreen of
cOVState_PEAKCHALLENGE_RESULTS, `-fsched-verbose=5`), which frees v0 for the temporaries that follow.

Most order differences that survive the first four rules come down to rule 5, so swapping two independent
statements in the source swaps them in the output. When it doesn't, the two insns differ in priority (a longer
chain behind one of them) or are tied to other insns by a dependence: check the `.sched`/`.sched2` ready lists.

**sched1 moves insns between blocks.** Before reload, haifa schedules whole regions, not just blocks: a loop
body (or an acyclic stretch) of at most 10 blocks and 100 luids, where every insn *and note* counts
(`MAX_RGN_BLOCKS`, `MAX_RGN_INSNS`, `too_large`). Within a region it hoists insns into a block that dominates
them ("interblock") and, with `-fschedule-speculative` (on by default), past a branch they might not run after
("speculative"). The `.sched` dump states the count at the end of each function: `;; Procedure
interblock/speculative motions == N/M`. Signs in a diff: argument setup (`a1`, `a2`, `a3 = 0`) or a loop
counter's decrement shows up above a branch that retail leaves it below, retail's branch-likely
(`bltzl`/`beqzl`) slots become plain branches with the moved insn in the slot, and the function comes out a
few insns shorter. The whole function falls back to single-block scheduling if its CFG is "nonregular"
(`is_cfg_nonregular`: a jump table or any other non-jump label reference, a computed jump, nonlocal goto or EH
labels) or if a block is unreachable. A region that is too large is split instead. To test this, compile
with `-fno-sched-interblock` (or `-fno-sched-spec`): if the diffed spot then has retail's shape, the
difference is the region, not the expression.
A scan of all 96 partials with `-fno-sched-interblock`, `-fno-sched-spec`, `-fno-schedule-insns` and
`-fno-schedule-insns2` (2026-12-16, `~/ssx3-manager-tools/sched/flagscan.py`) found this cause only in
`OnEndObjectUse`; turning off sched1 also raises `SNDI_precalcaztospkrvol` (72.86% to 81.18%).
`-fsched-verbose-3` (with `-dS`) prints the regions (`rgn N nr_blocks M` and their blocks) in the `.sched` dump.
**Exit-block rule (2026-12-16, from `find_rgns`):** the DFS that finds loops sets `dfs_nr` only for a block it leaves through an edge, and haifa makes no edges to EXIT. So a block whose only successor is the function exit (the usual last block: the return label, or straight-line code after the last loop) keeps `dfs_nr == 0`, counts as *unreachable*, and the whole function gets single-block regions. Interblock motion therefore only happens in functions whose last block is a loop latch (the function ends with a loop). `cRider::OnStartObjectUse` (ends with a call) has none; `OnEndObjectUse` (ends with the sound-handle loop) has regions.
Only insns *inside* blocks count toward the 100, and expression statements with no effect are dropped before they
leave notes. Example: `cRider::OnEndObjectUse` (6 interblock/4 speculative
motions in ours; `-fno-sched-interblock` gives retail's `bltzl` and the `b` over the null arm).

**Register weight decides between equal stores (sched1, checked 2026-12-16).** Several stores of one value with
the same priority (`Init__15cPS2GraphicsMan`: one aligned pointer stored to three members) are not issued in
source order: sched1's second rule prefers the insn that lowers register pressure, which is the store carrying
the REG_DEAD note of the value, i.e. the *last* one in source order. That store comes first, the others follow in
source order. So to get retail's store order A, B, C, write B, C, A. `-fsched-verbose-5` with `-dS` prints each
insn's priority and the "dependences resolved" order.

**A long run of stores gets a barrier every 33 (`sched_analyze_1`, 2026-12-17).** When the pending memory list
passes 32 entries, haifa flushes it at the next store: that store depends on everything pending, and every later
memory insn depends on it. In a block of 60 constant stores (initMessageCategories__Fv) the 34th store in source
order is a fixed point that no other store crosses, so adding or removing a store earlier in the source moves the
barrier. `-fsched-verbose-5` shows it as the one store with dozens of dependents.

**A hoisted constant high part loses sched1's death credit (2026-12-17).** A `%hi(sym)` moved out of the loop by
loop.c becomes a REG_EQUIV pseudo that reload rematerialises. It no longer dies at its use, so sched1's
register-pressure rule doesn't pull that use ahead of independent argument moves, and the reload register it gets
depends on which argument registers are already live. In onGainTransition__24cOVState_FINAL_STANDINGSb the `"%d"`
high passes the second loop pass's budget by one insn (life 3, threshold 58, loop 173), so ours sets `a0` before
`a1 = "%d"` and the score address reload takes a1. When retail sets an argument register "early" for no visible
reason, check in `-dL` whether that constant was hoisted in ours.

**Alias analysis lets loads of plain statics pass struct stores (`alias.c`, checked 2026-12-16).** A load of a
static scalar (a `static float` member or global read by name: fixed address, MEM_SCALAR_P) is judged not to
conflict with a store to a struct member through a pointer (`this->member`: varying address, MEM_IN_STRUCT_P), so
sched1 hoists the load above the store. Read through an inline accessor that returns `float&`, the MEM is no
longer marked scalar and the load stays below the store. Retail loading a static after a member store where ours
loads it first points at such an accessor (cPS2BezierMan::DrawPatches 97.18% -> 99.90% with
`cDetailSystem::PS2SparkleSize()`; the reverse of lessons 4.2, which is about stores through references).

**Two identical statements count twice in global-alloc's refs, at loop depth (2026-12-17).** REG_N_REFS weights each use by its loop depth, so an append written in two arms of a loop (`mItems[mNumItems] = x; mNumItems++;` in an if and in an else-if) gives the array-base copy two depth-2 uses where one shared append gives one. That moved buildItemList's base copy from 9 refs to 7 refs and from floor_log2 3 to 2, which fixed two register ties at once. jump2's cross-jumping merges the two arms after reload, so both forms end in the same code. When retail has one shared tail where the source seemingly needs two, count the refs both ways (`scripts/rtl_alloc.py`) before treating it as a cross-jump. A smaller loop can also change loop.c's hoisting decisions (the threshold is about 64 insns in a loop with a call): buildItemList's `li -1` was then hoisted; see the next paragraph for how it matched.

**A bool inline accessor adds loop insns that are gone by the end (2026-12-17).** A test written through an inline
`bool isOwned() { return (Unknown2 & 2) > 0; }` instead of `!(entry->Unknown2 & 2)` gives the same final code
(`lhu; andi; bnel`), but the inline's bool result costs two more real insns in the loop at both loop passes; combine
removes them later. That is enough to flip a borderline move_movables decision: buildItemList's store loop had 64 real
insns at the second pass, so its life-1 `li -1` (threshold 64) was hoisted into `s8`; with the accessor the loop has
66 and the constant stays in the loop as in retail (MATCH). When one constant is hoisted and the loop is one or two
insns short (`-dL`: "moved to" at N, "not desirable" at N+2), try the flag or comparison as the accessor the class
already has a sibling of (`isEquipped()` here).

**A member-array accessor costs one loop insn per call at the loop passes (2026-12-17).** `modes->getAIRiderChar(rider)`
(`return iCharacters[rider];` in an inline) instead of `modes->iCharacters[rider]` computes `this + 0x18` as its own
insn before the index add; combine folds the offset back into the load later, so the final code is the same. Two such
calls took onGainTransition__24cOVState_FINAL_STANDINGSb's rider loop from 173 to 175 real insns at the second loop
pass, enough for the life-3 `%hi("%d")` to fail the move budget (58 * 3 = 174 < 175): MATCH. `getDidNotFinish`
alone (a bool accessor that only loads a static bool array) left the count at 173: the bool-accessor rule above needs
a comparison in the inline. Use the PSP's accessor names when it has them.

**An inline that returns a global pointer also adds a loop insn per call (2026-12-17).** `GameComm()->mError`
through the PSP's `static inline cGameComm* GameComm() { return cGameComm::mGameComm; }` gives the same final
code as `cGameComm::mGameComm->mError`, but each inlined call copies its return value through one more pseudo,
which counts as a real insn at both loop passes until combine removes it. cInputSync::preupdate reads the session
six times in its outer loop; with GameComm() for each and the PSP's bool `disconnected()` for the connected
test, the second pass counts 257 real insns (254 before) and the pad stride 24 (life 2, savings 2: hoisted at
256 or fewer) stays in the loop as in retail (MATCH; either accessor alone was not enough). When a constant is hoisted in ours only, and the
PSP reads a global through a getter (`GameComm()`, `getGraphicsMan()`, `getAppMan()`), write it through that getter.

**A "global" that keeps landing one slot off may be a struct member (2026-12-17).** gNumAIRidersToPreselect
(0x4A4E8C) resisted ten passes in three functions: its reads came after the argument move, its store after the
constructor's `this`, always one instruction from retail. It is the second word of the 8-byte object at 0x4A4E88,
which fe/all_in_one_fe defines as one struct with a constructor zeroing both words. Accessed as a member of that
global struct (`gNetChallengePending.mNumAIRidersToPreselect`) instead of a plain scalar, the plain statements
scheduled as in retail and setRankedSettings, onWidgetCreate and challengePlayer matched with no tricks (a struct
member is MEM_IN_STRUCT_P, not a fixed scalar, which changes the alias and dependence decisions above). When a gp-relative
variable sits inside a neighbour's size, or a static initialiser writes it together with the word before it, try
it as a member before trying statement forms.

**sched2 ties go to the insn with more dependents (`haifa-sched.c`, 2026-12-16).** After priority (and, in
sched1 only, the register-weight rule), rank_for_schedule prefers the insn that more later insns depend on. After
reload, reusing a hard register adds anti and output dependences, so two independent inline-asm dot products can be
swapped by sched2 even though expand and sched1 keep them in source order (updateHalfPipeCam: the sqrt reuses the
second dot's register, so that dot gets one more dependent and goes first). When the order differs only after
sched2, look at the register reuse, not the source order. `-fsched-verbose-5` with `-dR` prints the dependents.

**An asm can't tie its output to its input (`local-alloc.c`, 2026-12-16).** block_alloc only ties an output to a
dying input of a recognized insn (insn_code >= 0) or a plain move, so `asm("sqrt.s %0, %1" : "=f"(r) : "f"(x))`
always gives r a quantity of its own, while mul.s ties the product to its first operand. To put an asm's result in
its input's register, the input and the result have to be one variable (`x = f(x)`).

**An asm result next to a dying input: `"=f"` may share, `"=&f"` never does (2026-12-17).** Local-alloc gives an asm
output its own quantity, but with `"=f"` that quantity may still take the register of an input that dies in the asm
(`min.s fv0, fv0, fs1`). With `"=&f"` the output is born before the inputs die, so it gets a different register
(`min.s fv1, fv0, fs1`). A multi-instruction asm that writes `%0` before reading a later input needs the earlyclobber
anyway, so a fused min/max clamp written as one asm block gives retail's apart registers where two separate
`"=f"` inlines don't (cSSXAudio::UpdateMusic, 99.78% -> 99.89%).

**An address split across two statements isn't reassociated (`combine.c`, 2026-12-16).** `p = base; p += i;` gives
(base + C) + i*4 as two insns; combine only merges 2 into 1 or 3 into 2, so it can't rewrite them as
(i*4 + base) + C. That form comes from get_inner_reference (the variable offset first, then the constant
bit position) when an ARRAY_REF/COMPONENT_REF is expanded as a memory reference.

**Set and shift one variable to share the constant's register (2026-12-16).** `x = 1 << i` with x used in two
blocks makes the shift result a global pseudo and the 1 a block-local one, and local-alloc can't tie a local to a
global, so the 1 gets its own register (`li v0, 1; sllv a1, v0, s3`). Written `x = 1; x <<= i;` the constant and the
shift are one pseudo and land in one register (`li a1, 1; sllv a1, a1, s3`; PATHI_serviceaction).
The same form also changes sched1's order when the registers don't: `1 << x` kills two pseudos (weight -1) and is
pulled ahead of independent insns of weight 0, `bits = 1; bits <<= x;` kills one and ties them, so insn order
decides (cFEStateMainMenu::onWidgetEvent, 2026-12-17: retail's vtable %lo before the shift, 98.53% -> MATCH).
It also keeps a constant out of loop.c's movables (2026-12-17): `bit = 1; bit <<= n;` sets the pseudo twice, so
the 1 is not a movable and later equal constants in the loop can't merge into it (combine_movables only merges
into a set-once movable at least as wide). When retail rebuilds a constant at each use in a loop (`li v0, 1; bne`
instead of `xori`), suspect a hoisted pseudo that got no hard register, and look for an earlier, wider constant
that must not be the merge root (cMusicSys constructor: the `1L << n` song mask, 99.29% -> MATCH).

**Global-alloc ties go to the lower pseudo, and PRE numbers by hash (2026-12-16).** Hoisted `%hi` values (PRE
temporaries) often have equal priority (same refs, same live length); allocno_compare then takes the lower pseudo
first, and PRE created them in hash-bucket order. A `(high (symbol_ref))` hashes by the symbol's string, so two
symbols declared next to each other (sndfxbufa, sndfxbufb) hash one apart at every bucket count, and their order
can't be swapped by changing the insn count. Changing a value's live length (where it is stored) is the only lever.
2026-12-17: the string is the symbol's real name, so the order depends on names we don't have. In
SNDMIXI_restorefx2 (retail's natural store order bufa, bufb, tables, work) renaming the four descriptive symbols
alone moves the hoisted `%hi` values between s6, s7, s8 and none (four name sets, four different allocations).
A partial whose only difference is which hoisted `%hi` value of a descriptively named global gets which register
can't be fixed from the source until the real names turn up. **Solved the same day:** with the real names
(FIFA 2005 / MOH: modlist, conlist, pconhead, plisthead) the order still needed the right table size, S = 43
instead of 41, and one extra pre-GCSE insn from writing the count address as `(char*)p->Counts + (n - 1) * 4`
gave it (MATCH). The string part of the hash is `h += (h << 7) + c` over the name's bytes (32-bit), plus a constant
for `(high:SI (symbol_ref))`; it fits every bucket seen at S = 41. So: first find the real names, then look for
the bucket count that gives retail's order (a diagnostic extra call shows whether it works), then a natural form
with that many insns before GCSE. Struct members don't help: `x.a = 0` is expanded as
`addiu base, %lo(x)` plus offsets from one base register, never a separate `%hi(x+off)` per member.

**Local-alloc priority favours short lives (2026-12-16).** Block-local quantities are allocated in order of
floor_log2(refs) * refs * size / (death - birth) in the sched1 order, each taking the first free register in
REG_ALLOC_ORDER (v0, v1, a0...). A two-ref value used right after it is set therefore takes v0. A value in a0 or
a2 in retail usually had a longer life in retail's sched1 order (DrawSpecularPass, SNDSTRMI_parsedata,
PATHI_queuenode).

**Global-alloc skips registers a conflicting pseudo prefers (2026-12-16).** find_reg's first pass leaves out every hard register in regs_someone_prefers, the preferences of the pseudos it conflicts with, so a high-priority pseudo can be pushed off v1 by a lower one that merely prefers v1. Preferences come from copies and from arithmetic sets (both operands of a commutative op), including local pseudos already given a register by local-alloc. Reusing one pointer variable for two `&table[i]` computations sums their preferences (SNDPLATFORM_memalloc).

**Sched1 promotes insns that birth a live-out, single-set pseudo (2026-12-16).** In haifa's adjust_priority (before reload) an insn that becomes ready, sets a pseudo that is live at the block end and has REG_N_SETS == 1 gets max_priority. So after a call, the copy of its result and a load into a user variable used in a later block jump ahead of higher-priority block-local loads. A variable set twice loses that promotion (PATHI_calcwaitbeat's timing load). The same holds for a call's result: reusing an earlier `cUIText*` variable for
the next lookup keeps its v0 copy from jumping ahead, so v0 stays busy and the following block-local chain moves to a0
(cOVState_PEAKCHALLENGE_RESULTS::onCreateScreen, 2026-12-17, 97.99% -> MATCH: the help text reuses the title's variable).

**PRE copy or PRE computation (`gcse.c`, 2026-12-16).** When an expression is computed twice and the first
computation is available at the second, PRE deletes the second and inserts a copy right after the first
(`PRE/HOIST: ... copying expression N to reg R`, a `daddu` next to the first computation). When it is only
anticipated (needed later on every path but not yet computed in the same form), PRE inserts a new computation at
the end of the earlier block. Retail recomputing an expression late in a block where ours has an early copy means
the first computation was not the same RTL in retail (RenderIndexedTriList, open).

**Equal stores keep their luid order in sched2 (2026-12-17).** Copies of three floats into a stack vector
(`lwc1` x3, `swc1` x3) tie on priority and on dependents in sched2, so the loads and the stores each go out in
insn order, which is sched1's order. The registers come from local-alloc, whose ties go to the quantity born
first. So a copy whose loads and stores run in the same order (y, z, x) but whose first register goes to the
component handled last (x in f0) can't come from reordering statements: the x value needs a shorter life or more
refs in sched1 (getFrameRoot's DecodeQuat input, open).

## 7. Delay slots (`reorg.c`)

After sched2 each branch's delay slot is filled:
1. **From before the branch** (`fill_simple_delay_slots`): the closest earlier insn that the branch doesn't depend
   on and that doesn't conflict with the insns it would be moved past.
2. Otherwise **from a thread** (`fill_slots_from_thread`), the insns at the branch target or the fall-through. It
   walks that thread in order and takes the first insn that
   - doesn't use or set anything set by an earlier insn of the thread it skipped, and doesn't set anything they
     use,
   - doesn't set a register **live at the other path** (`opposite_needed`, from `mark_target_live_regs`),
   - **can't trap** (`may_trap_p`): any floating-point arithmetic and division count as trapping; loads from
     `$gp` or the stack don't.

   If nothing qualifies, the branch gets an annulled (`...l`, "likely") form taking the first insn of the
   thread, or a `nop`.
- **Retail fills the slot with a different insn of the thread than ours:** either the sched2 order of the thread
  differs (the first eligible insn is another one), or the insn ours took sets a register live on the other path
  in retail (so retail had to skip it). Compare `.sched2` order first, then which registers are live at the target.
- `bc1tl`/`bnezl` (annulled) in retail where ours has a plain branch and a moved insn: nothing in the thread was
  eligible in retail.
- **The same insn in the delay slot of several `b`s to one label is often one statement after the join.**
  `fill_slots_from_thread` copies the target's first insn into each jump's slot, so retail's `b L; sw s2, 0x18(s1)`
  at the end of three arms is the same output as one `text->setMiscData(index)` after the if/else chain. The two
  forms differ before reload, though: three copies count three times in the variable's refs (times the loop
  depth), which can flip an allocation near-tie (setupMenus__15cUITemplate_MAP, 2026-12-17: 99.71% -> MATCH; the
  PSP build showed the single call).

- **A delay slot takes only a one-insn candidate, and gcc's length for a load from `symbol+offset` is 2.** The
  check is `eligible_for_delay`, which needs length 1. A load from a symbol is length 1 when the symbol is known
  small data (`simple_memory_operand` returns its SYMBOL_REF_FLAG), but for `(const (plus (symbol_ref) offset))`
  that function tests the MEM's code instead of the address's and always returns 0, so the load is "2 insns" to
  gcc even though the assembler later emits one gp-relative `lwc1`. So the elements `t[1]`, `t[2]`, ... of a
  small-data table are never taken for a delay slot, while `t[0]` (a bare symbol) is. Retail filling a slot with
  the *last* of several gp-relative loads, skipping earlier independent ones, means those were table elements at an
  offset. **Solved this way:** `EA::Math::fASin` and `fATan` (96.31% and 96.84% -> MATCH, worker A, 2026-12-17):
  the four arcsine coefficients are one 16-byte table `kASinCoeff[4]`, in `.sdata` (a section attribute, since
  -G8 would put 16 bytes in `.data`; retail reads it through `$gp`), so the bc1f slot gets coefficient 1. It was
  not liveness at the other path, as the earlier notes here guessed.

## 8. Cross-jumping (`jump.c`, jump2 after sched2)

Two code paths that end in the same insns jumping to the same place are merged into one copy
(`find_cross_jump`, minimum 2 matching insns, 1 when the merge saves a jump). It compares insns after reload, so
registers must also match. Retail keeping two copies that ours merges means retail's tails differed in some insn
(a register, an operand order, an extra store), or the jump structure didn't give them a common target.

**Where the surviving copy sits.** A tail written as `call; return;` stays where its block is laid out, and identical
`call; return;` tails elsewhere are folded into it; a `break` goes to the copy after the switch instead. So when
retail has two copies of a tail (one right after some block and one at the end, reached only by the default), the
first is an explicit `call; return;` at the end of that block's case and the second is the code after the switch.
cFEStateStats::onWidgetEvent (2026-12-16, 96.58% -> MATCH): the gain-focus case and its results-row hit (inside the
loop) each end with their own call and `return`, the lose-focus copy folds into them, and only the default reaches
the call after the switch.

**A join that starts after a merged tail.** Because jump2 merges tails after sched2, a sequence that is one copy in
retail can have been two copies (one per arm) when it was scheduled. The join block then starts after it, and the
independent insns that follow can't move up into its latency gaps. Retail running a chain (add.s, cvt.w.s) at a
branch target with nothing unrelated in between, where ours fills the stalls, points at the chain being written in
both arms (MIX_setlowpass, 2026-12-16: 90.41% -> 98.38%).

## 9. A method for a stuck function

1. Classify the diff with lessons section 2.
2. Pick the pass from this doc and dump it (`rtl_dump.sh`), for ours and, where possible, reason backwards from
   retail's asm what that pass must have decided there.
3. Compute the rule's inputs on both sides: insn counts, lifetimes, refs, priorities, ready lists. Tools that help:
   `~/ssx3-manager-tools/sym/mipsfp.py` (symbolic execution of a float loop: shows whether two builds compute the
   same expression trees), objdiff counts of `lwc1`/`swc1`/`mul.s` per function.
4. Change the source so the input changes the way retail's must have: more or fewer insns in a loop, a value
   created earlier or later, a join that stops CSE, a counter used by something.
5. If the numbers say the source has to contain something that no plain C++ would contain, stop and record the
   finding in `problematic_functions.md`; the permuter may find it.

## 10. Constants: where a value comes from

- **Float literals `li.s` can't encode go to memory.** FLT_MAX (`0x7f7fffff`) and -FLT_MAX are not loaded with
  lui/ori/mtc1 like 0.7071068f; GCC puts them in .sdata as unnamed constants and loads them with
  `lui %hi` / `lwc1 %lo`, not gp-relative, even though they sit in small data. So a retail lui/%lo load of an
  unnamed .sdata float is a literal in the source, not a variable (`cPlayerShadow::CalculateShadowProjection`,
  2026-12-16: 96.57% -> 98.85%). A named variable of the same size is loaded through $gp; an `extern float x[]`
  with no size gets lui/%lo too but is the wrong form.
- **OR/AND chains with constants fold at the tree level.** fold-const's associate step gathers every constant of
  an `a | C1 | b | C2` chain into one, before RTL exists; with a 64-bit constant cse folds it again even when one
  part is a local `int n = 3` shifted. Look at the `.rtl` dump: if the combined constant is already there, no
  later pass is to blame.
- **A constant is built in one register.** GCC and the assembler build a 64-bit constant in its destination
  (`ori a0, zero, 0xc000; dsll32 a0, a0, 14` for 3 << 60). Retail's `addiu v1, zero, 3; dsll32 a0, v1, 28`,
  with two registers, is a real shift of a register holding 3, a value cse did not know when it folded
  (BuildPacket__12cPS2GridMesh, 2026-12-16). **Found (2026-12-17):** it is a variable set before the loop
  (`unsigned long nreg = 3;`) shifted in its own statement (`p[2] = ... constants ...; p[2] |= nreg << 60;`). In one
  expression fold's associate puts the shift next to the other constants (`VAR | (S | C)`) and the loop hoists `S | C`
  as one invariant; as a separate statement the shift is used at once (life 1), stays in the loop, and the pseudo
  holding 3 gets no register, so reload rematerialises `addiu 3` right before the `dsll32` (the same happened to
  0x412 through a `regs` variable, reloaded into s8). A constant a saved register or reload register picks up
  inside a big loop, set again each iteration, points at this: a named-constant variable that was spilled.
- **An inline function boundary stops tree folding.** 2.95 inlines on RTL, so constants passed as arguments are
  only propagated by cse, after fold-const has run. `addr | ((num << 16) | (flg << 15)) | cmd` in an inline called
  with flg 1 keeps `(num << 16) | 0x8000` as one value ORed into the address, while the same text in the caller folds
  the 0x8000 next to the address. Retail ORing a constant into a sub-expression before the rest is a sign of an
  inline helper (BuildPacket's VIF unpack codes, 2026-12-17). An inline that divides a parameter (`bytes / 16`)
  loses the caller's `n * 2 / 16 -> n / 8` simplification, so it is visible the other way too.
- **`a + (b + C)` becomes `(a + C) + b`** (the second split in fold's associate: `ARG0 + (VAR + CON)` gives
  `(ARG0 + CON) + VAR`). So retail's `addiu v0, X, -1; addu v0, v0, W` is `X + (W - 1)`, and `X - 1 + W` gives the
  other order (`W - 1` first). WriteFogDraw's scissor restore, 2026-12-17.
- **A sub-expression ORed in as one value is a variable (or an inline).** `A | B | (C << 37 | K)` folds the
  constant K away from C; retail computing `C << 37 | K` first and ORing it into `A | B` had the pair in its own
  variable (WriteFogDraw's TEX0 word, 2026-12-17: 91.14% -> 94.06%).
- **`a + C + b` becomes `a + (b + C)`.** fold's associate turns `(VAR + CON) + ARG1` into `VAR + (ARG1 + CON)`, so
  `base + 2 + n` computes `n + 2` first (`addiu v0, v0, 2; addu a2, base, v0`), while `base + (n + 2)` can end up as
  `(base + 2) + n` sharing an earlier `base + 2` (BuildPacket's vertAddr, 2026-12-17).
- **`x - 0.0f` and `x + 0.0f` are never folded**, even with the zero known; `x * 1.0f` is.
- **Constant terms move inside the expression (fold-const associate).** `count + 4 - cs` becomes
  `count - (cs - 4)` (`addiu v0, v1, -4; subu a1, a1, v0`); retail's `addiu v0, a1, 4; subu a1, v0, v1` is
  written `count + (4 - cs)`. Likewise `p + n - 4` on a float pointer gives `(p + n*4) - 16` and `p + (n - 4)` gives
  `p + (n*4 - 16)`, and `a & 0xFF000000 & b` comes out `a & (b & 0xFF000000)`: write the grouping retail's
  instruction order shows (SFILTER_rsf, PATHI_serviceaction, 2026-12-16). The operand order of a final `addu`
  follows the source too (`history[i + cs]` vs `history[cs + i]`).

## 11. Inline asm

- **A `"memory"` clobber hides stack values from reload_cse.** After reload, reload_cse replaces a load from a
  spilled pseudo's stack slot with a register already known to hold it, for example the register an asm input
  was reloaded into. A `"memory"` clobber on the asm forgets every memory equivalence, so the value is loaded from
  the stack again. Retail's `daddu v0, s8, zero` (return the count the asm got in s8) where ours has
  `lw v0, 0x0(sp)` means the retail asm had no `"memory"` clobber (SFILTER_rsf, 2026-12-16: the last
  difference of the function).
- An asm's register inputs are reloads when the values are spilled: the register in the operand (here s8) is
  chosen by reload, not by the allocator, so it isn't a register-pressure question.
- **An asm's inputs are counted once per output** (flow.c `mark_used_regs`, 2026-12-17). An asm with n outputs is a
  PARALLEL of n SETs that share one input vector, and flow walks the inputs of every SET, so each input pseudo gets n
  refs (an asm with no outputs counts them once). Writing an asm's stores as `"=m"` outputs instead of `sqc2 0x30(%0)`
  on a pointer input raises every input's priority (section 2.1). IsPatchInt matched when its bounding-box asm wrote
  `"=m"(cell->mMax), "=m"(cell->mMin)`: each corner pointer gained one use per call in the inner loop, which reordered
  global alloc into retail's registers. When an allocation needs a group of asm inputs raised by the same amount, look
  at how the asm's results are written.

- **A constant inside a sum is moved out by fold, a variable holding it is not.** `a + (b + 0x20)` becomes
  `(a + b) + 0x20` at the tree level; with `int k = 0x20;` and `a + (b + k)` the tree keeps its shape, operand 0
  (`a`) is expanded first, and cse later turns `b + k` into an addiu. Since sched1 breaks ties by insn number, this
  decides which of two independent insns comes first and so which value dies first (live lengths, section 2.1).
  Retail computing `a` before `b + C` with the sum shaped `a + (b + C)` points at such a variable
  (SHAPEI_pixeloffset16, 2026-12-16: 87.35% -> MATCH).

## 12. Jump, allocation and loop notes (2026-12-16)

- **A flag set from a constant becomes sltu; set from a variable it stays a conditional move** (jump.c, 2026-12-16).
  `match = 1; if (v == 0) match = 0;` and `if (v != 0) match = 1;` both go through jump.c's store-flag path and come
  out as `sltu`. Retail's `daddu v1, <reg holding 1>; movz v1, zero, v` means the value was not a constant when
  jump1 ran: `if (v != 0) match = ok;` with `ok` a variable gives the move, and gcse's cprop (or loop.c) only makes
  the 1 a constant afterwards (iSPCH_ChooseSentence).
- **A conditional `x |= y` on an `unsigned short` stays a branch; on an `int` jump.c makes it or + movn**
  (2026-12-17). jump1's conditional move needs the arm to be one `x = b` insn; the promoted unsigned short or is
  more than that at jump1, so `if (match) bits |= bit;` stays `bnezl match; or bits, bits, bit` (delay slot), while
  an `unsigned int bits` becomes `or t, bits, bit; movn bits, t, match`. Writing it through a pointer (`*mask |=
  bit`) also stays a branch but keeps the value in memory. In iSPCH_ChooseSentence the per-case flags also came out
  as retail's `daddu v1, <reg holding 1>; movz v1, zero, v` once each case was `match = 0; if (v != 0) match = 1;`
  inside a static inline helper that returns match (NASCAR's iSPCH_TestValidParm), where the same statements written
  in the loop body gave sltu (87.54% -> 92.15%).
- **Retail spilling a value that ours keeps in a register: check for a saved-but-unused s register.** If the prologue
  saves an s register that no instruction uses, global alloc gave it to a pseudo and reload then spilled that hard
  register. The pseudo's priority decided which register it got before the spill, so the other pseudos are shifted
  up by one (iSPCH_ChooseSentence: result had s5 in retail, mode and i+1 went to s6/s7).
- **-frerun-loop-opt's second loop pass can merge every `&global` in a loop into one hoisted register.** Pass 1
  hoists the PRE copy of `(high sym)`; then all the `lo_sum`s in the loop have the same operands, so pass 2 moves one
  (`Insn N: ... move-insn ... moved to M`) and the others become its matches (`done move-insn matches N`). It then
  holds `&sndgs` in an s register for the whole loop and cse2 merges loads through it. Compiling with
  `-fno-rerun-loop-opt` (diagnosis only) shows what the code looks like without that pass (SNDPLATFORM_set3dpos).
- **The PRE bucket order can be changed through the table size** (2026-12-16, worker A). The bucket is the RTL hash
  mod S, and S is (n/2)|1 of the pre-GCSE insn count n. For `(ashift:SI (reg T) 2)` the hash is 13272 + T and for
  `(ashift:DI (subreg:DI (reg P) 0) 32)` it is 13368 + P (codes from 2.95's rtl.def: REG 54, CONST_INT 49, SUBREG
  56, ASHIFT 80, PLUS 68; SImode 6, DImode 7; the plus formula in scripts/rtl_gcse_hash.py follows from the same
  numbers). Two such values a fixed distance apart swap order only when the lower one's bucket wraps past S, so
  adding or removing a few insns before GCSE (for example `if (a || b || c) return x;` written as three `if`s, each
  with its own return, which adds jumps but no code) can move them across. PATH_createstream: S 139 to 141 put the
  tracks offset in retail's 0xC slot.
- **Testing a bucket-count hypothesis without guessing source (2026-12-18, partials helper 7).** Before hunting for
  a source form, check that n alone is the cause: put k empty `__asm__ volatile("");` statements (each is one insn
  before GCSE and emits nothing) just before the final `return`, with k chosen to reach the target S. getFrameData
  (n 546 -> 548/549) then gives MATCH, which proves the four spill slots are only the table size; AddTexture
  (n 441 -> 448/449) doesn't, so something else (a pseudo number) has to move too. Put the padding at the end: an
  empty volatile asm is a scheduling barrier, and at the top or mid-function it moves other code (99.39%). Never
  land it.
- **A compiled-out assert adds nothing before GCSE (2026-12-18).** `if (!cond) {}`, `(void)(cond)`, `if (0) {...}`
  and `do {...} while (0)` forms are removed by jump1 and cse's trivially-dead pass, so an empty release assert can't
  explain a pre-GCSE insn-count gap (getFrameData, seven forms, n unchanged).
- **n counts RTL structure, not spelling.** In getFrameData some forty rewrites that only change operand order
  (`a * b`, `b > a`), literal spelling (`1` vs `1.0f`, `0.0` vs `0.0f`), `static_cast` vs implicit conversion,
  `this->`, `for(;;)` vs `while`, pre/post increment, a local vs the member it copies, or add an inline level whose
  parameter copies cse removes, all left n unchanged. What moves it: an extra comparison on a value that is already
  boolean (`(x < y) != 0` adds one `sgtu` that combine removes later), a different number of basic blocks (if/else
  assignment vs a ternary into a variable), a declaration that changes a temporary's lifetime, or a header inline
  whose body has more insns (an else arm written as a struct copy).
- **CSE reuses the latest constant register of any width for a narrower store** (2026-12-16, worker A). After
  `p->short_field = -1`, later `p->char_field = -1` stores take the HImode -1 register; with the char stores first and
  the short store after them, the short gets its own `li -1`. Retail's split of which stores share a constant
  register shows the order the stores were written in (PATH_createstream: Unknown2E and the fades share, Unknown2C is
  separate, so Unknown2C was written after the fades).
- **A result preset before an `if` and a result set in an else arm allocate differently** (2026-12-16, worker A).
  `result = -0xD; if (free) {...}` makes the preset part of the result's live range from before the test, while
  `if (taken) { result = -0xD; } else {...}` keeps it in the arm; global alloc gave the first a1 and the second
  retail's v1 (PATH_createstream).
- **A source change that fixes one spot but breaks registers elsewhere: look for a reused variable in between**
  (2026-12-17, worker C). In resolveInstanceChain the REF-tag `or` written with the shifted address second gave
  retail's registers for the tag but moved `last` to v1 (95.40%, 16 bytes shorter). The function-scope `index`, reused
  in five branches, was one global pseudo with v0/v1 preferences live beside `last`; a block-scope `int blockIndex`
  in the tag's branch made it a separate pseudo and the whole function matched. When a form gives retail's code at the
  diff and loses elsewhere, split the variables shared across the branches before giving up on the form.
- **A variable's pseudo number is fixed where it is declared, so the declaration point moves PRE buckets**
  (2026-12-17, worker C). A user variable gets its pseudo when the declaration is expanded, before its initializer and
  before the temporaries of any statement after it. PRE's `(plus (reg B) (const_int K))` hashes as
  `(13258 + B + K) mod S`, so a base pointer declared a few statements earlier has a lower B and can move a run of
  address offsets across the wrap at S without changing a single instruction. checkCollisions__17cCameraTriggerMan:
  `nash` declared before the clearFlags call (B 129 -> 125) moved `nash + 0x8C` from bucket 0 to 497 and gave retail's
  spill-slot order. `scripts/rtl_gcse_hash.py` prints B and the buckets for each try.

- **A copy keeps its source alive only if the source's last use comes later** (2026-12-17, cse.c `make_regs_eqv`). After
  `src = rightEnd;`, cse puts src in rightEnd's class; src becomes the class head (and so the register later code
  reads) only if it lives beyond the cse block and its REGNO_LAST_UID is after rightEnd's. With `left = src;` written
  last, after `rightEnd = right + rightCount`, src survives as its own register; written right after `src = ...`, every
  use is rewritten to rightEnd and src dies. Retail testing a variable that ours folds into a copy points at the
  statement order (LobbyMSort, 93.48% -> 95.91%).
- **2.95's PRE has no availability** (lcm.c `pre_lcm`; 2026-12-17). Earliest/latest use only anticipatability and
  transparency, and DELAYOUT starts at zero, so: (1) an expression in an outer-loop latch that is transparent through
  an inner loop is never delayed into the inner loop and is inserted at the inner loop's entry blocks ("PRE/HOIST: end
  of bb N" for both the top block and the duplicated exit test); (2) when each arm of an if/else computes E and the
  join computes E again, each arm is LATE and OPTIMAL, so PRE inserts a *second* E at the end of each arm instead of
  copying the arm's value. cse2 makes that a copy of the arm's register, and sched1 may hoist the copy above a call
  (haifa ties an insn to the last call only when its pseudo crosses no call), so the two overlap and take two
  registers (cMCOverlayManager::SetState, LobbyMSort).
- **Identical `return K;` arms are if-converted before cse** (2026-12-17). `if (c) return K; return K;` becomes
  `v0 = c ? r : r` in the first jump pass, so whatever fed `c` is dead before flow. And the function-end copy of a
  return has a `(use (reg v0))` before its `return`, which a mid-function `v0 = K; return` lacks, so jump2's return
  cross-jumping never merges the two (cFEStateLobbyMenu::onWidgetPair).
- **gcse cprop treats several sets of one constant as one available set** (2026-12-17). The SET table hashes
  `(reg, const)`, so `x = 0` in both arms (or before the `if` and again in an arm) still propagates into a later
  `mem = x` and gives `sw zero`. A store of a register holding 0 in retail means the value was not a constant pseudo at
  gcse (cSSXAudio::ResetMusicLevel).

- **Uncalled functions at the end of a C unit are public inline functions** (toplev.c `rest_of_compilation`,
  2026-12-17). Every inlinable function gets DECL_DEFER_OUTPUT, so its out-of-line copy is not written where it is
  defined but at the end of the file (`wrapup_global_declarations`, in definition order), and only because it is
  public. So a run of functions at the end of a unit's split that nothing calls, whose bodies also appear inlined
  earlier in the unit, were `__inline__` definitions above their callers. Define them that way instead of a static
  inline copy plus a separate definition: lib/spch/spchpick's iSPCH_RepeatEvent, iSPCH_InitSentencePickInfo and
  iSPCH_CheckFrequency (inlined in iSPCH_ChooseSentence) match as one definition each; the uncalled run there starts
  at iSPCH_DecodeWeight.
- **Conditional moves are made only before reload; the arm swap that sets them up also runs after it** (jump.c,
  2026-12-17). `x = a; if (c) x = b;` becomes movn/movz only while `! reload_completed`. The rewrite
  `if (c) { x = a; goto l; } x = b;` -> `x = a; if (c) goto l; x = b;` has no such check, so jump2 does it after
  reload too, and then dbr puts `x = a` in the branch's delay slot. Retail showing `bnez c, end; x = a (slot);
  x = b` where ours has `x = b; movn x, a, c` means the if/else survived every jump pass before reload; that rewrite
  is refused while `x = a` may trap or carries a REG_NOTE other than its own value (cSSXAudio::Lift, open).
- **A constant's movable merges add up** (loop.c `combine_movables`). Equal constants in one loop share one movable
  whose savings and lifetime are the sums, so three life-1 uses of `1` are judged as 3 x 3 = 9 against the insn count.
  For the song loop of cMusicSys::cMusicSys (a loop with calls) the threshold works out at 63 or 64. Merging needs
  the later register set once, not used outside the loop, and no wider than the first.

## 13. Static initialisers

- **Write a curve or table object the way the other units write that kind of object, even when the stores come out
  the same.** A static initialiser is one block of stores, so its registers depend on the shape of every object's
  RTL, not only on the stores. util/all_in_one_util's 19 four-key curves written as a struct with a constructor of
  eight float stores gave retail's stores in nearly retail's order, but every register differed from the first
  instruction on (77.14%); written as `t2Vector x[4] = { t2Vector(x0, y0), ... }`, the form cfm_sav_curves.h's
  curves use, the function matched (func_002D2988, 2026-12-16). A uniform register offset from the start (ours
  t4/s0 where retail has t5/s1) means the RTL differs, not the order of the definitions.
- **The same address computed twice in one block means two symbols.** CSE shares `(symbol_ref X)` within a block,
  so two `lui`/`addiu` pairs of the same D_ address in a static initialiser come from two labels at that address
  (render/vifpacket's VU program tables: 61.87% -> 82.77% with a second extern for each repeated entry).
- **An array of objects with an empty constructor leaves a counting loop** (`li v0, n-1; li v1, -1; addiu v0, -1;
  bne`). Its counts give the dimensions: a 2-D array gives two nested loops, or only the outer loop plus a dead
  `li` of the inner count; a large array (`tBxVertex[262]`) can lose its loop and keep only the dead `li` of n-1.
  A stray `addiu v0, zero, 0x105` in an initialiser is such a remnant: look for a 262-element static in the PSP map.
- **A byte store of -1, then `andi`/`or 0xFFFFFF00`/sw of the same word** is an 8/24 bitfield constructor with
  (-1, -1): tAnimID's kAnimIDInvalid, a header static that many units have (render/vifpacket's "kOpaqueWhite32").
- **loop.c hoists every `(high sym)` of the initialiser above its first loop**, so which high parts end up in s
  registers (and which are rematerialised before use) is global-alloc's choice over the whole function.
- **Rematerialised addresses rotate through the spill registers.** A hoisted address that gets no register is
  reloaded at each use into the next spill register (a3, a4..a7, t4..t7, then s0, which survives calls and is
  inherited from then on). The rotation position depends on every reload before it, so a run like retail's a3..t7
  against ours t5..t7 (fe/all_in_one_fe2's kHUDTextureNames, 2026-12-16) shows a different number of reloads
  earlier in the function, not a difference at that object.
- **CSE forgets everything every 1000 insns (`cse.c: cse_basic_block`, 2026-12-17).** `if (code != NOTE &&
  num_insns++ > 1000) flush_hash_table ();`: in a block longer than that (a static initialiser before its first
  loop is one block, since calls don't end blocks here), a constant or `(high sym)` reused across a flush point
  gets a new pseudo after it. Two registers holding the same small constant in retail (fe/all_in_one_fe2: 1 in s8
  and again in s7) where ours has one points at a flush falling elsewhere, i.e. a different RTL length before it,
  not at the code around the constant. Count the non-note insns of the `.jump` dump (the CSE input) to find ours.

## GCC 2.95 internals: what moves the pre-GCSE insn count

Background is in docs/hard_partials_lessons.md section 3.8: GCSE's expression hash table has S = (n/2)|1 buckets,
n being the insn count in the `-dF` (addressof) dump, and PRE numbers its temporaries in bucket order, so a
function whose spill slots are rotated with otherwise identical code needs a different n. `scripts/rtl_gcse_hash.py`
prints n and S for a function.

## Construct catalogue (2026-12-18)

Measured in a scratch unit with the real compiler (`-O2`, the project's C++ flags): each row compiles a base form
and a variant as two functions, counts their insns in the addressof dump and compares the final asm text.
"same" means the final code is identical. The harness takes a list of (base, variant) bodies; anything worth
checking can be added the same way.

n only counts insns that survive jump1 and cse1 (with its trivially-dead-insn sweep). Anything cse1 can copy-
propagate or fold disappears before GCSE, so most spelling choices are invisible to n. What survives is a value
that is **computed and then tested**: a comparison stored into a pseudo (an `scc` insn) that a later jump reads.
cse1 keeps both; combine merges them into the branch long after GCSE.

| Construct (base -> variant) | delta n | final code |
|---|---|---|
| **Equality test stored, then tested**: `if (a != b)` -> `bool r = a != b; if (r)` (also `int r`, or an inline `bool f() const { return a != b; }` in the `if`) | **+2** | same |
| The same with `==` | +2 | same |
| The same in a `while` condition (the loop test is duplicated by loop rotation) | **+4** | same |
| `if (!o->same(k))` with `same()` an inline returning `a == b` | +2 | same |
| `if (k == 0)` / `if (k)` -> `bool z = k == 0; if (z)` / `bool z = k != 0` | +1 | same |
| Pointer test through a bool: `bool has = p != 0; if (has)`, or an inline `bool hasP() const { return p != 0; }` | +1 | same |
| `int same = 0; if (a == b) same = 1; if (same)` | +4 | same |
| `switch (a - b) { case 0: ... }` for `if (a == b)` | +1 | same |
| `if (a == b) return true; return false;` -> for `return a == b;` (also `!=`, `>=`) | +1 | same |
| ... the same for `<` | +2 | same |
| Inline bool member over an int member (`bool isSet() const { return flags != 0; }`) in an `if` | +1 | same |
| Inline `bool hasFlag(int m) const { return (flags & m) != 0; }` in an `if` | +1 | same |
| Float compare passed as a bool argument: `use(a < b)` -> `use((a < b) != 0)` | +1 | same |
| `<` stored in a bool or tested through an inline (`bool r = a < b; if (r)`) | 0 | same |
| `>=` stored in a bool / through an inline | +1 | changes (one more insn) |
| Float compare stored in a bool and tested (`bool r = t < f; if (r)`, inline `alive(t)`) | +3 | changes (+4 insns) |
| A bool from `&&` of two equalities, stored and tested | +4 | changes |
| `(a != b) == true`, `!!(a != b)`, `static_cast<bool>(a != b)`, `(c) ? true : false` | 0 | same |
| `(a < b) != 0` in an `if`, `!(a < b)` vs `a >= b`, `== false` | 0 | same |
| Accessor for a plain member (`getLife()`, `const int& lifeRef()`, `getNode()`, `self()->`) | 0 | same |
| Inline wrapper that forwards (`fwd(k)` -> `clampi(k, 10)`), inline with an early return, default argument | 0 | same |
| Inline taking a pointer, a `const T&` or an int by value; inline that copies its parameter to a local | 0 | same |
| Inline taking a struct **by value** (`rdv(V4 v)`, `setV(V4 v)`) | +1 | changes (block copy) |
| Struct returned by value (`V4 getV()`) or by const reference, then copied into a local | 0 | same |
| `const` local, `const` member function, `this->`, `o->n += k` vs `o->n = o->n + k`, `++x` vs `x++`, `x += 1` | 0 | same |
| `for` vs `while` vs `for (;;) { if (!c) break; }` vs guarded `do-while` | 0 | same |
| A one-case `switch` for an `if`, int-to-float through a local, `short`/`unsigned char` promoted through a local | 0 | same |
| `V4 p = V4(...) + q` vs `V4 p(V4(...) + q)`, `t4Vector a = t4Vector(...)` vs `t4Vector a(...)` | 0 | same |
| `t4Vector(t3Vector(!v), 0)` (extra t3Vector copy, as the PSP debug build shows) | 0 | same |
| `t3Vector::operator!` as eamath.h has it (named return value) vs returning constructed vectors in each branch | 0 | same |
| The same with a plain `t3Vector result; ... return result;` | +1 | changes |
| `operator!` written as `v * (1 / length)` / `return v;` | -2 | changes |
| Local array of a type with an empty constructor (`E4 a[4]`) vs a POD array | +5 | changes (constructor loop) |
| `new T[n]` of a type with an empty constructor vs POD | +8 | changes |
| `if (p) delete[] p;` vs `delete[] p;` | 0 | same |
| Struct assignment vs member-wise copy of a 16-byte vector | +7 | changes |
| `v += w` vs `v = v + w` (t4Vector) | +3 | changes |
| `m = t4Matrix(t4Matrix::Identity)` vs `m = t4Matrix::Identity` | +3 | changes |

### What this means for the slot-rotation partials

- Almost every honest respelling leaves n alone. The levers that move n without changing the code are all of
  one kind: an integer equality (or a null test) whose truth value is **stored and then tested**, either in a
  named `bool`/`int` local or through an inline function returning `bool`. Each such `if` adds 2 (1 for a test
  against zero or a pointer), each such `while` adds 4. `<` comparisons add nothing; `>=` and float compares change
  the code.
- So when n is short by 1, 2 or 4, look in the PSP debug build and July 17 for an inline `bool` helper (it shows up
  as a call in the PSP debug code) used in an `if`/`while` condition, or a named condition variable.
- Placement doesn't matter for n (S depends only on the count), but the new pseudos renumber everything after
  them; the PRE hash uses the base pseudo, so add the construct after the last base pseudo involved (in practice
  anywhere after the parameters and the frame).
- Confirmed on a real partial: **getFrameData (visualfx/avalanche) MATCHES** with
  `bool moved = keyFrame != m_lastKeyFrame; if (moved) {` (n 546 -> 548, S 275). Not landed: the PSP debug code
  tests the two values directly (`beq`), and a single-use bool local is a redundant temporary under the source
  rules. Recorded in docs/problematic_functions.md.

The harness is a short script: it writes the cases into `rtl_dumps/probe.cpp`, runs
`scripts/rtl_dump.sh rtl_dumps/probe.cpp -dF`, counts `insn`/`jump_insn`/`call_insn` per function in the
addressof dump and diffs the function bodies in the `.s` output with labels normalised.
