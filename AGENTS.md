# SSX 3 decompilation: guide for agents

This repository is a matching decompilation of **SSX 3 (2003) for the PlayStation 2**. The target is
the NTSC-U executable `SLUS_207.72` (SHA-1 `77114dfd1205eaccf1ccc18c5f9650097fa78bd8`). The goal is C++
source that compiles with the original toolchain, EE GCC 2.95.3, into a byte-identical executable.
The game was written in C++, so the decompiled code is C++ too: classes, member functions, constructors and
destructors, enums, and the original names. Don't use C-style `param_1` code or `extern "C"`.

**To decompile functions, follow [docs/decomp_workflow.md](docs/decomp_workflow.md).** It covers picking
targets, recovering names and class layouts, writing the C++, and checking that it matches. Write code and
choose names following [docs/style_guide.md](docs/style_guide.md).

## Working as a task agent

If you were given a worktree and told to take tasks from the task server, follow
[docs/agent_task_prompt.md](docs/agent_task_prompt.md). How the server and reviews work is in
[docs/task_server.md](docs/task_server.md).

## Layout

| Path | Contents |
|---|---|
| `src/` | C++ sources and headers, one `.cpp` per original translation unit. Each function is an `INCLUDE_ASM(...)` stub; decompiled functions add their C++ under `#ifdef SKIP_ASM` directly below the stub. Every function is placed in a real file (the old `src/_Unknown/` folder is gone, 2026-12-12). `src/inline/` holds units that are only out-of-line copies of header inlines (see its README). |
| `config/ssx3_us.yaml` | The splat config: the file splits (`cpp` segments) and data sections. |
| `config/symbol_addrs.txt` | Symbol names and addresses, mostly GCC 2.95 mangled names. |
| `configure.py` | Runs splat and writes `build.ninja`. Use `-c` for a clean regenerate and `-o` to build objects only (`obj/target` = retail asm, `obj/current` = your C++) for objdiff. |
| `asm/` | Splat output (generated, git-ignored). `asm/nonmatchings/<unit>/<func>.s` holds the retail asm of each stub. |
| `scripts/` | Tools: `check_func.py`, `find_candidates.py`, `psp_class.py`, `psp_disasm.py`, `matching_report.py` (the workflow doc explains each). |
| `docs/notes/` | Notes on what functions, globals and objects do. These are leads, not truth. |
| [SSX-Library](https://github.com/GlitcherOG/SSX-Library) | External C# library that reads and writes the SSX games' file formats. Use it to name file-related code: loaders, parsers, chunk and record structs and their fields. Check field order and sizes against the PS2 asm. |
| `disc/` | The retail NTSC-U disc files (`disc/SLUS_207.72` is the build target). Git-ignored. |
| `disc_pal_v100/`, `disc_pal_v200/` | The PAL executables (`SLES_516.97`, v1.00 SHA-1 `5cdfcd1c0265f438b8f89f7551fdfa718ea84525`, v2.00 SHA-1 `fa2abfc5acbf3a10094901f0908b5e64e2960485`) and their `SYSTEM.CNF`, for the PAL builds on the roadmap. Git-ignored. |
| `disc_psp/` | SSX On Tour (PSP). Its debug build (`USRDIR/old/ssxd_dvd.*`) has a full symbol map and DWARF types. Git-ignored. |
| `disc_july17/`, `disc_september112003/`, `disc_koreademo/`, `disc_SSX3PS2Demo/` | PS2 prototype builds with asserts left in. Git-ignored. |

## Building

Build inside WSL or Linux, from the repo root (setup steps are in [README.md](README.md)):

```sh
. venv/bin/activate
python3 configure.py -a && ninja        # everything, incrementally: objdiff objects + the full link
python3 configure.py -c && ninja        # full link: out/SLUS_207.72 must match the SHA-1 above
```

`-a` builds the objdiff objects (obj/target, obj/current) and the linked executable in one incremental build; only changed files (and those including a changed header) recompile. `-c` starts from scratch and is rarely needed. `-o` (objects only) still works.

**PAL builds (set up, not part of the regular work yet).** Agents keep working on NTSC-U only and don't touch
`config/eu100/`, `config/eu200/` or the `VERSION_*` guards. For reference:

```sh
python3 configure.py -c --version eu100 && ninja -f build/eu100/build.ninja   # out: build/eu100/out/SLES_516.97
```

Each PAL version builds from the same source into `build/<version>/`, with `-DVERSION_EU100` / `-DVERSION_EU200`
(NTSC-U gets `-DVERSION_US`). Its splat config and symbols in `config/<version>/` are generated from the NTSC
ones by `scripts/pal_port.py <version> --write` (after a full NTSC link). Code that only one version has goes
under `#ifdef VERSION_US` and similar (all of them are listed in `docs/notes/version_guards.md`). PAL v1.00 and
v2.00 both link byte-identical (2026-12-18). The PAL builds link every unit from asm, so a linked unit's INCLUDE_ASM
build must still give retail's bytes.

## Rules that keep the build matching

- Keep each `INCLUDE_ASM` line when adding C++. The linked build uses the asm, objdiff compares the C++.
- A function counts as done only when `scripts/check_func.py` reports `MATCH`.
- Before finishing a batch, run `scripts/verify_build.sh`; it must print `IDENTICAL`. It also fails when the C/C++
  build uses a variable it doesn't define: give a new variable a definition in its owning unit, not just an `extern`.
- Don't set `gp_value` in the yaml, and don't remove `-fno-exceptions` or change the two assembler rules in
  `configure.py`.
- When the PSP or prototype builds disagree with the retail PS2 assembly, the PS2 assembly wins.
- Every commit that changes code regenerates `MATCHING.md` and `docs/progress.svg` (the progress graphic
  in the README). The pre-commit hook in `scripts/hooks` does it; enable it once per clone with
  `git config core.hooksPath scripts/hooks`. Without the hook, run
  `python3 scripts/matching_report.py` after the dual build and commit both files with your change.

## Unnamed symbols

[docs/unnamed_symbols.md](docs/unnamed_symbols.md) is a numbered to-do list of the functions and
variables that still have placeholder names (`func_`, `D_`, `jtbl_`, raw `$gp` offsets) in code already
examined. When you work on a function, add any unnamed function or variable it uses to that list, with
what you learned about it. When you name one, remove it from the list.

## When a function won't match

If a function isn't at `MATCH` and your last 10 attempts made no progress (the match percentage and the
`!!` rows stay the same), stop working on it:

1. **Record it** in [docs/problematic_functions.md](docs/problematic_functions.md). Give the unit, the
   mangled symbol, the best match percentage, what still differs, and what you tried.
2. **Decide whether your best version does the same thing as the original.** Compare the logic against the
   retail asm: same reads and writes, same calls with the same arguments, same branches and return values.
   - **Same behaviour, different instructions** (register allocation, instruction order, a different but
     equivalent expression): leave the readable version in place under `#ifdef SKIP_ASM`, and put a comment
     above it with the percentage and pointing to the entry in `problematic_functions.md`.
   - **Different behaviour** (it computes or does something the original doesn't): comment out the
     incorrect version, keep it in the file with notes on what you tried and where it goes wrong, and
     replace it with code that is technically correct. That code does exactly what the asm does, even if
     it's a less readable, literal transcription. Mark it in `problematic_functions.md` too.

Either way the `INCLUDE_ASM` line stays, so the linked build keeps matching. A later pass, by a person
or another agent, will review everything listed there.

## Roadmap

- **Variable names from prototype asserts.** The older PS2 builds (`disc_july17`, `disc_september112003`,
  `disc_koreademo`, `disc_SSX3PS2Demo`) still contain assert strings. They have already given file names
  and splits. The next pass will go through the remaining asserts to recover more variable, member and
  parameter names, then add them to `symbol_addrs.txt`, the headers and `docs/notes/`.
- **PAL builds.** After NTSC-U, support the PAL 1.0 and PAL 2.0 executables from the same source tree. The
  build setup is in place (see Building); PAL v1.00 and v2.00 already link byte-identical.
  Each version will be selected with a compile/configure flag (a version define plus its own splat
  config and symbol file), and each will be checked for a byte-identical build the same way NTSC-U is.
- **Review build debug menu.** After the PAL builds, the review build will be added, but only for its debug
  menu: that code will be brought into the source tree. None of the review build's bugs or other
  differences will be carried over.
- **Final cleanup.** Once the decompilation is finished, create a branch named `splat` to keep the final
  state of the splat-based project for later reference. Then, on `main`, remove splat, the scripts, the
  docs and the rest of the tooling until only the game code, the compile script and the asm extractor
  (below) are left.
  - **Prebuilt libraries stay asm.** The Sony SDK libraries (retail stamps SDK 2.7.0/2.7.1: `PsIIlibmpeg 2700`,
    `PsIIlibcdvd 2710`, ...), the toolchain's libc and libgcc (`memcpy`, the soft-double `dpmul`/`dpadd`,
    `__udivdi3`) and EA's hand-written assembly were never compiled from the game's source, so they aren't
    decompiled. They are never committed: they are Sony's and EA's code, and the SDK files stay private.
  - **Users supply their own retail executable.** A setup script checks the user's `SLUS_207.72` against its
    SHA-1 and extracts the pieces the build still takes as asm (the libraries above, EA's hand-written
    assembly, and any function still kept as `INCLUDE_ASM`) into a git-ignored folder. It works from a table of
    names, addresses and sizes plus a disassembler, and writes labelled asm rather than raw `.incbin` byte
    ranges, so the code still links when changes to the game code move addresses. The table has a column per
    version so the PAL builds use the same extractor with their own executables.
  - **The C/C++ build defines its own data.** Every variable the game code uses is defined in C/C++ (2026-12-23),
    so the extractor only has to supply the libraries and EA's hand-written assembly, never game data.
    `scripts/verify_build.sh` keeps it that way: it runs `scripts/undefined_data.py --data` and fails on any name
    not in `config/undefined_data_known.txt` (the few left, each with its reason).
  - **Two build paths.** (1) The matching build links those extracted `.s` files and must produce the retail
    SHA-1.
    (2) The SDK build links real Sony libraries instead: the release closest to retail's 2.7.0/2.7.1 that can
    be found. Of the copies tested so far, that is Tool-Libs 2.4.2 with the tlib_250–255 patches layered in
    order, which leaves 34 linked objects identical and 12 different. So this path is a straight build of the
    game from source, not a byte-identical one, unless an exact 2.7.x release turns up. The user supplies the
    SDK files themselves, as a single zip dropped into a git-ignored tools folder. A setup script checks the
    zip's hashes and unpacks the EE libraries for this path. The repository ships none of the SDK files and
    doesn't link to or automate any download of them.
