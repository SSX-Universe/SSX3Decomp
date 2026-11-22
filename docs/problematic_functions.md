# Problematic functions

Functions that didn't reach `MATCH` after repeated attempts and need review. See "When a function won't
match" in [AGENTS.md](../AGENTS.md) for when to add one.

**Status** is one of:

- `equivalent`: the readable C++ in `src/` behaves the same as the original but doesn't compile to the same
  instructions.
- `literal`: the readable attempt behaved differently, so it's commented out (with notes) and replaced by a
  correct but less readable transcription of the asm.

Add new entries at the bottom of the table, and put details in a section below it.

| Unit | Symbol | Best | Status | What differs |
|---|---|---|---|---|
| util/menu | `render__13cEnumMenuItemRC5tRect` | 78.47% | equivalent | Loop layout: retail enters the loop through a jump to the test and hoists `%hi` of the "-- Invalid --" string above the loop |
| util/menu | `__15cExpandMenuItem` | 69.17% | equivalent | Embedded cExpandMenuItemMenu construction: extra saved register for `&ExpandMenu`; retail stores its vtable relative to `this` |
| util/menu | `__15cExpandMenuItemiP9cMenuItem` | 50.43% | equivalent | Same as above, and retail has no `ItemRect` constructor loop in this constructor while the default constructor does |
| input/inputparse | `lookupButtonName__15cInputMapParserPCc` | 95.09% | equivalent | Register numbering only (the number is in a2 in retail, a0 here) |
| input/inputparse | `lookupConfigName__15cInputMapParserPCc` | 89.99% | equivalent | Same number-parsing pattern as lookupButtonName, used twice |
| input/inputparse | `error__15cInputMapParserPCce` | not started | n/a | Needs the EE compiler's varargs (`va_list`) layout: retail passes a pointer to the saved a2 area to `vsprintf`; the toolchain ships no `stdarg.h` |
| input/inputparse | `parseSum__15cInputMapParser` | 97.33% | equivalent | Copy of the new node pointer: retail builds the node in v0 and moves it to s1; the compiled code goes through v1 |
| input/inputparse | `parseProduct__15cInputMapParser` | 97.39% | equivalent | Same new-node copy difference as parseSum |
| input/inputparse | `parseBinaryFunc__15cInputMapParserQ215cInputMapParser9eNodeType` | 95.17% | equivalent | min/max results: retail branches to a shared store, the compiled code stores in each case |
| input/inputparse | `parseTerm__15cInputMapParser` | 97.83% | equivalent | Which register carries node-type constants and the return value at the node-building returns |

<!--
Template for the details section of an entry:

## <unit>: <mangled symbol>

- **Best:** 97.5% (`scripts/check_func.py <unit> <symbol>`)
- **Differs:** what the `!!` rows show, e.g. s0/s1 swapped in the loop, or two stores in the opposite order.
- **Tried:** the variations you tried and what each one changed.
- **Ideas:** anything not yet tried.
-->

## util/menu: render__13cEnumMenuItemRC5tRect

- **Best:** 78.47%, from a `while (i != NumTags)` loop that takes `&Tags[i++]` (`scripts/check_func.py util/menu render__13cEnumMenuItemRC5tRect`).
- **Differs:** retail starts with `b <test>` and a `lui` of the "-- Invalid --" string in its delay slot, so the
  loop test isn't duplicated before the loop and the string's `%hi` is hoisted out of it. The compiled
  versions copy the test to the top (`lw NumTags; beqz`) and load the string after the loop. Register
  choice inside the loop also differs (v1/a4 vs a0/a1).
- **Tried (14):** `for` with `<` and `!=`; `while`; `continue` forms; `Tags[i++]` through a pointer and a
  reference; the PSP debug shape (endless loop with `if (i == NumTags)` first, using `return` and `break`);
  a separate `invalid` string variable; break then render once.
- **Ideas:** the string may have been a file-static `const char*` or array (the PSP build loads it through a
  global pointer); try a static array, or a different `NumTags`/`Tags` access such as a local copy before
  the loop.

## util/menu: __15cExpandMenuItem and __15cExpandMenuItemiP9cMenuItem

- **Best:** 69.17% and 50.43%. Parked after 3 attempts (fewer than the usual 10) to keep moving; the C++
  behaves the same as the original.
- **Differs:** the compiled versions keep `this + 0x18` (the embedded `ExpandMenu`) in its own saved
  register and store the `cExpandMenuItemMenu` vtable at `0x12C(s0)`; retail passes `this + 0x18` only
  in `a0` and stores the vtable at `0x144(this)`. Retail's default constructor runs an empty 70-iteration
  loop (the `ItemRect[70]` elements' empty `tRect()` constructor), but the `(int, cMenuItem*)`
  constructor has no loop at all.
- **Tried:** `cExpandMenuItemMenu` with an inline empty constructor and with an implicit one (no change);
  `tRect` without a default constructor (doesn't compile: `tRect rect;` is used elsewhere).
- **Ideas:** `ItemRect` may have been a different element type, or the arrays may differ between builds;
  try `Title` set in the body instead of the initializer list; try `ExpandMenu.Item = this` placed before
  other statements; check the PSP debug versions with `psp_disasm.py "cExpandMenuItem::cExpandMenuItem(int, cMenuItem *)"`.

## input/inputparse: lookupButtonName__15cInputMapParserPCc (and lookupConfigName)

- **Best:** 95.09% (lookupConfigName: 89.99%). Behaves the same.
- **Found:** the PSP debug build shows inline `cInputMapParser::isDigit(char)` and `isAlpha(char)` helpers
  (`isAlpha` sets a local bool), and the button parse nested inside `if (isDigit(*p))` with
  `button = button * 10 - '0' + *p++`. That fixed the instruction shapes; only register numbers differ now.
- **Tried:** open-coded range checks, `(unsigned char)` casts, early returns vs nesting, arithmetic order,
  declaring `button` at function scope, splitting `*p++`.
- **Ideas:** a shared inline helper that parses the number (both functions use the same code); the
  original `isDigit` may take an `int`.

## input/inputparse: error__15cInputMapParserPCce

- **Not started:** the body is `sprintf(text, "%s(%d): ", FileName, LineNumber); vsprintf(text + n, format,
  args); ErrorFlag = true;` with `char text[1024]`. Retail saves the variadic registers (a2..t3, f12..f18)
  and passes the address of the saved a2 to `vsprintf`. A `stdarg.h` built on `__builtin_next_arg` passes
  a different address, so it isn't equivalent. This needs the real EE GCC `va-mips.h` (EABI) definitions.

## input/inputparse: parseSum__15cInputMapParser

- **Best:** 97.33%. Behaves the same.
- **Differs:** only the two newParseNode() tails: retail stores through v0 and copies it to s1 (left), the
  compiled code first copies v0 to v1.
- **Tried (5):** if/else vs switch for the operator (switch is right); declaring `op` before `constant`
  (fixed the s3/s4 swap); `constant = right` before the negation; per-branch vs shared tails, and the
  order of `left = node` and `node->Child[1] = right`.
- **Also tried:** assigning straight to `left` through a `prev` copy (worse: 92%, an extra saved register).
- **parseProduct** has the same structure and the same leftover difference (97.39%).

## input/inputparse: parseBinaryFunc__15cInputMapParserQ215cInputMapParser9eNodeType

- **Best:** 95.17%. Behaves the same.
- **Found:** min/max are inline `min.s`/`max.s` asm (ternaries don't produce them); pow goes through an
  inline `EA::Math::fPow(x, y)` (that loads `y` before the `logf` call, as retail does); the x == 0 branch of
  `fATan2` is if/return, not a ternary.
- **Differs:** the Min and Max cases store `a->Value` themselves; retail jumps to the store shared with the
  atan2 tail.
- **Tried:** a `result` local stored once after the switch, with and without a `default` (both worse).

## input/inputparse: parseTerm__15cInputMapParser

- **Best:** 97.83%. Behaves the same.
- **Found:** a `const char* name = TokenText` local, the unexpected-identifier error after an
  `if (identifier) { ... }` block, and one `node` variable for the whole function each moved it closer.
- **Differs:** at the returns that build a node, retail puts the node-type constant in v0 and copies the node
  into v0 separately; the compiled code uses v1 for the constant. One extra `nop` at the loop head.
- **Tried:** a single `return node` after the switch with `break`s (worse, 90.7%).
