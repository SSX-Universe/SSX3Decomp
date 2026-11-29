# Accuracy compared with DevvyDont/ssx3

Both projects decompile the same executable (`SLUS_207.72`, 15,107 functions by the same splat count) and both link byte-identical. They aim at different end products: DevvyDont matches with C-style code first and improves readability afterwards; we write real C++ (classes, member functions, GCC 2.95 mangled names, vtables) from the start, with names checked against the PSP debug build and the July 17 prototype.

## Matching progress

Same four states DevvyDont reports (match / 90-99% / under 90% / not attempted).

| | DevvyDont (their chart, 21 Nov) | Ours (30 Nov) |
|---|---|---|
| Functions matched | 15,024 (99.5%) | 6,260 (41.4%) |
| Attempted, 90-99% | (in the 0.5% remainder) | 71 |
| Attempted, under 90% | (in the 0.5% remainder) | 20 |
| Not attempted | (in the 0.5% remainder) | 8,756 |
| Code bytes matched | 92.7% (3.12 of 3.37 MB) | 21.86% |

Their figure is their own chart (not rebuilt here). Ours is the objdiff report on main; 98.6% of the functions we have attempted match exactly.

## Readability, the same five criteria

DevvyDont scores every function 0-5 (one point each for: documented, named variables, named function, real types, natural constants) and reports a self-assessed **4.68 / 5**. Their scorer isn't published, so both trees were scored here by the same mechanical checks, over every decompiled body (`#ifdef SKIP_ASM`):

| Criterion (mechanical check) | DevvyDont | Ours |
|---|---|---|
| Bodies scored | 12,541 | 6,177 |
| Documented (comment directly above) | 98% | 28% |
| Named variables (no argN/unk_/tmp/D_ in body) | 97% | 94% |
| Named function (not func_) | 99% | 84% |
| Real types (no raw offset casts, no `self`) | 94% | 100% |
| Natural constants (no raw float bit patterns) | 100% | 100% |
| **Mean score** | **4.87 / 5** | **4.06 / 5** |

## Real C++ (not in their criteria)

| Check | DevvyDont | Ours |
|---|---|---|
| Symbols with real GCC 2.95 C++ mangling | 16% | 99% |
| Written as member functions | 78% | 91% |
| `__asm__("name")` labels binding C++ to flat names | 8,506 | 0 |
| `extern "C"` in game source | 18,071 | 1 (C library code only, per the style guide) |

Their functions are mostly free functions bound to flat names like `cAI_cAI` through `__asm__` labels, so the object files carry C-style symbols rather than what the original C++ compiled to. Ours compile to the original mangled names, which is what makes the PSP/July 17 names verifiable and the eventual source a faithful C++ reconstruction.

## Takeaways

- **Coverage:** DevvyDont is far ahead (99.5% vs 41.4% of functions). Its bodies remain our structural reference (`scripts/devvy_body.py`), so its lead shortens our path; it doesn't change our target.
- **Correctness of what we have:** 98.6% of attempted functions match exactly; every partial is recorded and behaves like the original.
- **Our biggest readability gap is documentation:** 28% of our bodies have a comment above them, against 98% of theirs. Everything else is level or ahead (types and constants), and naming is close (84% vs 99%, ours from verified sources).
- **Suggested next step:** make a short doc comment above every decompiled function part of the worker bulletin and the review check, and backfill the existing bodies in a pass.
