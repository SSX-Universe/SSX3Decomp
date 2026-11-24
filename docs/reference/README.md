# External references

## github.com/DevvyDont/ssx3

A separate decompilation of the same executable (NTSC-U `SLUS_207.72`), written as C-style code with
placeholder names (`cAirPredictor_reset(cAirPredictor* self)`, raw casts). Its project code is CC0; it
grants no rights over the reconstructed game code. Use it as a reference only, never copy it in: a function
it matches shows a statement order and data layout that compile identically with EE GCC 2.95.3, but the
code here must still be written in this project's style with real class names (docs/style_guide.md).

Its README progress graph (2026-11-21) claims 15,024 of 15,107 functions matched (99.5%, 92.7% of code
bytes); its source at b447ec6 (2026-11-24) has 14,939 `#ifdef SKIP_ASM` bodies for 16,559 `INCLUDE_ASM`
stubs, almost all as `extern "C"` functions. So nearly every function not done here has a matching
reference body there. Its `MATCHING.md` is a stale 2026-08-02 snapshot (1,433), and
`devvydont_matched_todo.tsv` was built from that snapshot, so it lists only 980 of them. Find a body by
searching their `src/` for the address or name.

**Decision (2026-11-25): port it.** For each function, take its matching body as the structural reference and
rewrite it in this project's style (member function, real class/member names, no `extern "C"`, no `self`,
no raw casts), then check it with `check_func.py` as usual. `scripts/devvy_body.py <symbol|0xADDR>` prints
its body for a function (needs a clone at `$DEVVY_SRC`, default `../devvy-ssx3`).
