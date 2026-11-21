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
