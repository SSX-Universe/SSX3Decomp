# External references

## github.com/DevvyDont/ssx3

A separate decompilation of the same executable (NTSC-U `SLUS_207.72`), written as C-style code with
placeholder names (`cAirPredictor_reset(cAirPredictor* self)`, raw casts). Its project code is CC0; it
grants no rights over the reconstructed game code. Use it as a reference only, never copy it in: a function
it matches shows a statement order and data layout that compile identically with EE GCC 2.95.3, but the
code here must still be written in this project's style with real class names (docs/style_guide.md).

`devvydont_matched_todo.tsv` lists the functions it matched (as of 2026-11-25, 1,433 matching there) that
have no C++ here yet: address, their name, our name. Their source for a function is found by searching
their `src/` for the name.
