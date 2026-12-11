# Split helper brief (SSX 3 decomp, step 5: every _Unknown unit into a real file)

You are a helper on the SSX 3 PS2 matching decompilation, working in your own git worktree. Read AGENTS.md,
docs/style_guide.md and docs/decomp_workflow.md first. The goal: move every `_Unknown/` and `_UnknownLib/` code unit
in YOUR ADDRESS RANGE into a real file, without losing a single match.

## Setup (required before any build)
- Symlink the git-ignored dirs from ~/ssx3 into your worktree: `venv`, every `disc*` dir, `tools/cc/*` and
  `tools/objdiff` (mkdir -p tools/cc first). Without the compiler and objdiff links nothing compiles.
- Always `. venv/bin/activate` (binutils 2.42; without it the build mis-assembles and the verify fails).
- Own Wine prefix: `mkdir -p ~/.wine-pool && cp -a ~/.wine32 ~/.wine-pool/$(basename $PWD)`.
- Builds: `python3 configure.py -a && ninja -j4`. Never touch ~/ssx3. Commit on your branch; never push.
- Commit identity: export GIT_AUTHOR_NAME=GlitcherOG GIT_COMMITTER_NAME=GlitcherOG
  GIT_AUTHOR_EMAIL=54088472+GlitcherOG@users.noreply.github.com GIT_COMMITTER_EMAIL=54088472+GlitcherOG@users.noreply.github.com;
  commit with --no-verify; end the message with "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>". Run
  `python3 scripts/matching_report.py` before each commit and include MATCHING.md + docs/progress.svg.
- Forbidden sources: never use andersfischernielsen/ssx3-decomp. Never commit SDK files.

## Tools
- `python3 scripts/merge_unknown.py <target unit> <start vram> <end vram> [--append|--prepend] --apply` joins a
  run of consecutive units into an existing neighbouring unit, or (no flag) creates a new file. Run it with no args
  for help. `docs/reports/split_proposals.tsv` in ~/ssx3 (copy it) has a proposal per unit: target, confidence,
  evidence.
- PSP evidence: /mnt/c/Ghidra/agent_export/SSXOnTour_PSP/dwarf/psp_function_srcfiles.tsv (function -> source
  file), psp_dwarf_funcs.jsonl, disc_psp/USRDIR/old/ssxd_dvd.map (CRLF), `scripts/psp_disasm.py "<name>"`.
- July 17 prototype: section names in .gnu.linkonce.t and asserts with file paths (disc_july17/).
- `config/static_inits.txt` (one static initialiser per unit) and `config/copy_names.txt` (second copies of inlines)
  are keyed by unit name: when a unit listed there moves, rename the key to the new unit.

## Placement rules
- GCC 2.95 emits a file's functions in source order, then deferred inline copies, static helpers and the static
  initialiser (+ its $I/$D stubs) at the END. So unreferenced/inline-copy/static-init units right after a file are
  usually its tail. A file has at most ONE static initialiser: two initialisers mean two files.
- A unit that holds a static initialiser, or functions the PSP puts in a named file, is strong evidence. Use PSP
  file names (translated to the PS2 tree's directory layout; look at neighbouring real files) for new files.
- Header-inline out-of-line copies that form a run go in ONE src/inline/<header>_<addr>.cpp unit (see
  src/inline/README); merge small adjacent ones.
- When there's no evidence beyond adjacency, use judgement: callers/callees, class membership (methods of a class
  whose other methods live in file X), the data the unit owns. If still nothing, give a descriptive new file name
  (with a `// descriptive file name` comment at the top) only when the content's purpose is clear; otherwise leave the unit in _Unknown and list it in your report with what
  you found.
- Don't join a unit that owns data pieces (.data/.rodata/.sdata lines with its name in the yaml) unless you move the
  data piece too and the build stays identical.

## Linkage rule (user, 2026-12-11): C++ unless proven C
No `extern "C"` in any .cpp. Keep C linkage only with evidence: Sony SDK / libc, or an EA function whose PSP map name
is plain (unmangled). Such C declarations go in the library's include/ header inside its `#ifdef __cplusplus
extern "C" {` guard. Everything else in a .cpp is C++: let it mangle and rename the symbol in config/symbol_addrs.txt
(`python3 scripts/rename_symbol.py <addr> <mangled>`, keep any `descriptive` tag; get the mangled name from `nm
obj/current/<file>.o`), and update any inline-asm `jal` naming it. A C unit (.c) joining a .cpp file: its local
prototypes of C callees must be replaced by the right include/ header (string.h, stdlib.h, filesys.h, realmem.h,
snd.h, sifdev.h...), or the callee calls mangle and the function stops matching.

## Merged-file cleanup
Each former unit brings its own private typedefs and prototypes. Unify them: one struct definition per file (or in
the include/ header if several files use it), one prototype per function, no duplicates. Field offsets checked
against the asm; PSP DWARF names when they exist.

## Done means (per batch; aim for batches of 50-150 units)
- `ninja -j4` builds, `scripts/verify_build.sh` prints IDENTICAL.
- No function that matched before stops matching. Record `python3 scripts/check_func.py --unit <u>` for every
  unit you touch before you start; afterwards every MATCH must still be MATCH (renames are fine; list them).
- Commit "Splits <range>-<n>: ..." on your branch, then SendMessage the manager ("main") with: branch, commit, units
  moved, files created/joined, renames, anything skipped. Then continue with the next batch in your range until
  your range has no _Unknown units left, or only ones you can't place (list them with evidence in the final report).
- Before each new batch, `git merge main` (the manager merges other helpers' work into main) so conflicts stay small.
