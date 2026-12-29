# SSX 3 (2003) decompilation

![Decompilation progress](docs/progress.svg)

A work-in-progress **matching decompilation** of SSX 3 for the PlayStation 2: C++ source that compiles, with the
original toolchain, into a byte-identical copy of the game's executable. The target is the NTSC-U release
(`SLUS_207.72`, SHA-1 `77114dfd1205eaccf1ccc18c5f9650097fa78bd8`). PAL versions may follow once NTSC-U is done.

The game was written in C++, so the decompiled code is C++ too: classes, member functions, constructors and
destructors with the original names wherever they can be recovered. This repository contains no game assets and
no original code; you need your own copy of the game to build it.

- Per-function status: [MATCHING.md](MATCHING.md)
- How faithful the decomp is (names, file splits, code style, compared with other work):
  [docs/accuracy_report.md](docs/accuracy_report.md)

## How it works

- **Splitting.** [splat](https://github.com/ethteck/splat) splits the executable into code and data segments
  (`config/ssx3_us.yaml`), one C++ file per original translation unit.
- **Stubs.** Every function starts as an `INCLUDE_ASM(...)` stub that pulls in its original assembly. Decompiled
  C++ goes directly below the stub under `#ifdef SKIP_ASM`, so the linked build always uses the asm and stays
  byte-identical while the C++ is compared function by function with [objdiff](https://github.com/encounter/objdiff).
  A function counts as done when `scripts/check_func.py` reports `MATCH`.
- **Compiler.** The game was built with SN Systems' `ee-gcc` 2.95.3. The build uses SN BUILD v1.36 (ProDG for
  PS2 3.01) with one patch: v1.36 contains a `vec_mark` peephole that removes empty array-constructor loops but
  never triggers it, while EA's (later) compiler did. `configure.py` makes the patched copy automatically; why and
  what was checked is in [docs/notes/compiler_versions.md](docs/notes/compiler_versions.md).

## Why some code is still assembly

Not everything in the executable was compiled from SSX 3's source, so not everything gets decompiled. The
`asm/` segments in `config/ssx3_us.yaml` that stay assembly are prebuilt libraries that EA linked in as they were:

- **The Sony PS2 SDK** (`sce/...`: libkernl, libgraph, libdma, libdev, libcdvd, libmpeg, libipu, SIF RPC, ...).
  The retail executable carries Sony's library stamps from SDK 2.7.0/2.7.1. EA received these libraries already
  compiled and never had their source.
- **The toolchain's runtime**: SN's `crt0`/`crtstuff`, libc (`memcpy`, `printf`, the soft-double `dpmul`/`dpadd`, ...)
  and libgcc (soft-float, 64-bit division, the C++ runtime's `new`/`delete` and type info). These came with the
  compiler, not from the game.

Decompiling them would only reproduce Sony's and the toolchain's code, so they are left as their original
assembly. The progress figures count game code only: the function totals cover the game's and EA's library
units, and the data percentage leaves out data that only these prebuilt libraries use.

Two more `asm` segments (`2C61E8.s` and `2E7574.s`) are EA code where one function branches straight into the
middle of another. splat can't split that pair into separate functions, so each pair stays one block for now.
EA's own libraries (sound, file I/O, DirtySock, ...) are decompiled like the rest of the game. Where EA
hand-wrote assembly, it stays as inline `asm` blocks inside the C/C++.

At the end of the project these prebuilt files move to a folder of their own (for example `lib/sdk/`). There will
be two build paths: the matching build links these `.s` files, and the second build links a user-supplied Sony SDK
instead. See the roadmap in [AGENTS.md](AGENTS.md).

## Where the names come from

The goal is the original source, not just matching instructions, so names and file layout are only taken from
evidence. Nothing is invented: a function, variable or field with no known name keeps a placeholder.

| Source | What it gives |
|---|---|
| **SSX On Tour (PSP), debug build** (`USRDIR/old/ssxd_dvd.*`) | The main source. Its link map and DWARF debug info give class names, member function signatures, member variables and their types, enums, static data names and the class-to-source-file table. SSX On Tour shares most of SSX 3's engine; PS2 layouts differ in places (4-byte bools, removed or added members), and the PS2 asm always decides. Signatures become GCC 2.95 mangled names (`scripts/psp_align_names.py`, `scripts/placeholder_names.py`). |
| **PS2 prototype builds** (July 17 and September 11 2003, the Korean demo, the PS2 demo) | Builds with asserts left in. Their assert strings name the source files (and so the file splits) and many variables and parameters. |
| **Library knowledge** | Real names for the C libraries linked into the game: GCC's libgcc, the Sony SDK, SN's runtime, and EA's DirtySock networking library (named from Burnout 3's PS2 debug symbols, see [docs/notes/dirtysock_names.md](docs/notes/dirtysock_names.md)). |
| **Other EA games' symbols** | Official EA names for the EA libraries that no SSX build has symbols for, taken from games that link the same libraries: the NASCAR 2005 (GameCube) symbol table and the FIFA Soccer 2005 (GameCube) linker map (both kept as references in [mitsevox/nflstreet2](https://github.com/mitsevox/nflstreet2)), and the NFS Most Wanted DWARF headers in [dbalatoni13/nfsmw](https://github.com/dbalatoni13/nfsmw). They named EA's speech library (SPCH, `src/lib/spch`, which reads the `.hdr` speech banks). A name is used only when the function matches by its place in the file, its arguments and what it does. See [docs/notes/ea_symbol_sources.md](docs/notes/ea_symbol_sources.md) and [docs/notes/speech_hdr.md](docs/notes/speech_hdr.md). |
| **[SSX-Library](https://github.com/GlitcherOG/SSX-Library)** | The SSX games' file formats, for naming loaders, parsers and file record structs. |
| **DevvyDont's SSX 3 decomp** | A separate, C-style decompilation. Used only as a hint (it is a useful cross-check of what a function does); its invented `Class_method` names aren't adopted unless the PSP build confirms them. |

**Placeholders:**

- `func_XXXXXXXX`: a function with no known name. Functions that exist only on the PS2 (not in the PSP build)
  keep this until some evidence names them.
- `D_XXXXXXXX`: unnamed data.
- `UnknownXX[...]`: struct padding for members that aren't known yet.
- `_Unknown/...`: the old name for translation units whose original file wasn't known; every unit is now placed in a real file.

Open questions about names are tracked in [docs/unnamed_symbols.md](docs/unnamed_symbols.md), and functions
that don't match yet in [docs/problematic_functions.md](docs/problematic_functions.md).

## Layout

| Path | Contents |
|---|---|
| `src/` | C++ sources and headers, one `.cpp` per original translation unit |
| `include/` | Shared headers (vector maths, EA maths helpers, C library declarations) |
| `config/ssx3_us.yaml` | The splat config: file splits and data sections |
| `config/symbol_addrs.txt` | Symbol names and addresses, mostly GCC 2.95 mangled names |
| `scripts/` | Build, checking and naming tools ([docs/decomp_workflow.md](docs/decomp_workflow.md) explains them) |
| `docs/` | Workflow, style guide, notes, reports |
| `tools/` | The compiler, objdiff and the task server for contributors |

## Building

You need Linux (WSL2 works), wine, binutils for `mips-linux-gnu`, and the files from an NTSC-U disc.

### Setup (Ubuntu or WSL2)

1. Clone the repository somewhere on the Linux filesystem (not under `/mnt/c` on WSL):
   ```bash
   git clone https://github.com/SSX-Universe/SSX3Decomp
   cd SSX3Decomp
   ```
2. Install the dependencies:
   ```bash
   sudo dpkg --add-architecture i386
   sudo apt-get update
   sudo apt install -y binutils-mips-linux-gnu ninja-build wine python3-venv cpp
   ```
3. Download the compiler (it goes into `tools/cc/`):
   ```bash
   chmod +x ./scripts/setup.sh
   ./scripts/setup.sh
   ```
4. Copy the files from your NTSC-U disc into the `disc` directory the script made.
5. Set up the Python environment:
   ```bash
   python3 -m venv venv
   . venv/bin/activate
   pip install -r requirements.txt
   ```

Use binutils 2.42 or older: binutils 2.45 assembles some MIPS EABI register names wrongly. If your
distribution ships 2.45, build 2.42 and put it first on `PATH` inside the venv.

### Build

```bash
. venv/bin/activate
python3 configure.py -a && ninja        # incremental: objdiff objects (obj/target, obj/current) and the full link
python3 configure.py -c && ninja        # full link: out/SLUS_207.72 must match the SHA-1 above
scripts/verify_build.sh                 # does the full link and prints IDENTICAL when it matches
```

Only files that changed (or include a changed header) are recompiled; add `-c` to start from scratch.

The PAL versions build from the same source with `--version eu100` or `--version eu200` (see [AGENTS.md](AGENTS.md)).

## Contributing

- [docs/decomp_workflow.md](docs/decomp_workflow.md): picking functions, recovering names and layouts, checking
  matches.
- [docs/style_guide.md](docs/style_guide.md): how the C++ is written and named.
- [AGENTS.md](AGENTS.md): the rules that keep the build matching, for people and AI agents alike.
- [docs/task_server.md](docs/task_server.md): the task queue used to share out functions.

Enable the pre-commit hook once per clone, so `MATCHING.md` and the progress graph stay current:

```bash
git config core.hooksPath scripts/hooks
```

## License

The code in this repository is released under the [GNU General Public License v3.0](LICENSE). It doesn't cover
SSX 3 itself: the game's executable, disc data and assets belong to Electronic Arts, and none of them are included
here.
