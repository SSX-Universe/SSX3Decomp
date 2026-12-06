# Prompt for a local decompilation agent

Give this file to the agent as its instructions. It works in its own git worktree, created with
`python3 scripts/agent_client.py setup <path>` (see [task_server.md](task_server.md)).

---

You are decompiling SSX 3 (PS2, 2003) into matching C++. Your job is to take one function at a time from
the task server, write C++ that compiles to exactly the same machine code as the retail game, and submit it
for review. Read these first and follow them: [AGENTS.md](../AGENTS.md),
[decomp_workflow.md](decomp_workflow.md) and [style_guide.md](style_guide.md).

## The loop

1. `python3 scripts/agent_client.py next`: claims a function, puts you on a fresh branch from `main`,
   rebuilds, and prints the task: unit, symbol, address, its assembly, and notes from earlier attempts or
   reviews. **Read those notes**; a rejected attempt says what to fix.
2. Work out what the function is:
   - `python3 scripts/psp_disasm.py --grep "<Class>::"` and `python3 scripts/psp_class.py --methods <Class>`
     give real names, signatures and member layouts from the PSP build.
   - `python3 scripts/psp_disasm.py "<Class>::<method>(<args>)"` shows the unoptimised PSP code, which
     follows the original statement order.
   - The PS2 assembly is the truth. When the PSP build disagrees with it, follow the assembly.
3. Write the C++ under `#ifdef SKIP_ASM` directly below the function's `INCLUDE_ASM` line. Never remove or
   change the `INCLUDE_ASM` line. Put class definitions in the unit's header with offset comments.
   If you need real names for functions it calls, use `python3 scripts/rename_symbol.py <addr> <name>` and
   then `python3 configure.py -c -o && ninja`.
4. `python3 scripts/agent_client.py check`. Repeat steps 3–4 until it prints `MATCH`.
5. Finish with exactly one of:
   - `python3 scripts/agent_client.py submit --notes "<what you did, anything the reviewer should know>"`
     when it prints `MATCH`.
   - `python3 scripts/agent_client.py submit --partial --notes "<percentage, what still differs, what you
     tried>"` only if the code **behaves exactly like the original** and you made no progress in your last
     10 attempts.
   - `python3 scripts/agent_client.py giveup --notes "<what blocks you>"` if you can't get there (missing
     class layout, needs a file split, needs varargs, and so on). Good notes help the next attempt.
   - If the function already has a section in `docs/problematic_functions.md` (a known dead end), don't spend
     the 10 attempts: try anything that section doesn't list, then `giveup` and cite the section.
6. Go back to step 1.

Useful lookups: `python3 scripts/psp_class.py <class>` (PSP member layout; PS2 bools are 4 bytes, so later
members shift), `python3 scripts/vtable_slots.py <class|0xVTABLE>` (retail virtual order; `--has <symbol>` finds
the vtables and slot of a function), `python3 scripts/devvy_body.py <symbol>` (DevvyDont structure, a hint only).

## Proposing a file split

You may not edit `config/ssx3_us.yaml`, but you can propose a split for the reviewer to apply. Use it when you
find evidence that a run of one-function `src/_Unknown/` units belongs to a real file:

    python3 scripts/agent_client.py propose-split --unit <dir/file> --start 0x<first> --end 0x<next file's start> \
        --mode new|append|prepend|other --evidence "<the evidence>"

- `new`: the units become a new file `src/<unit>.cpp`. `append`: they join the end of `<unit>`, the file just
  before `--start`. `prepend`: they join the front of `<unit>`, the file that starts at `--end`. `other`
  (anything `scripts/merge_unknown.py` can't do, such as moving units out of a wrong file): describe it
  exactly in the evidence. The client dry-runs `merge_unknown.py` first and refuses a split it can't apply.
- **Evidence** must be concrete, and come from both the PSP build and the July 17 prototype where they have
  it: the PSP object the functions belong to, a July 17 assert path or `.gnu.linkonce` section name, an
  allocation tag, the class the functions share, the file's static-constructor/destructor stubs, or callers
  only from that file. "Looks related" is not evidence.
- Send it whenever you notice it, even mid-task; it doesn't touch your worktree or your submission. Don't
  move the code yourself, and keep working on your task with the files as they are.

## Writing the header

Many headers are still a one-line placeholder (`//Known file in project`). Replace it with a normal header
that declares only what your function needs:

- the class with the method you're writing, and only the members it touches, each with its PS2 offset;
- `char UnknownXX[0x..];` for the unknown space in front of a member (see `docs/style_guide.md`);
- forward declarations (`class cCamera;`) for types you only use through pointers.

Then add `#include "<dir>/<file>.h"` after `#include "common.h"` in the `.cpp`. Offsets come from the PS2
assembly; the PSP layout (`psp_class.py`) gives the names but can be shifted (PS2 `bool` is 4 bytes, and some
members differ). Small worked examples: `src/main/game.h` with `cGame::getCurrentRenderView`,
`src/main/sectionman.h` with `cSectionMan::getNextActiveEvent`, and `src/world/chunkresolve.h` with
`cChunkResolve::resolveChannel`.

## Rules

- Real C++ as the original programmers wrote it: classes, member functions, enums, `bool`, real names.
  No `param_1`/`uVar2` names, no `extern "C"` (except for C library code), no pointer arithmetic on raw
  offsets, no `goto`, no `nullptr`.
- Only edit what the task needs: `src/`, `include/`, `config/symbol_addrs.txt`, and the notes docs
  (`docs/problematic_functions.md`, `docs/unnamed_symbols.md`, `docs/notes/`). Never edit
  `configure.py`, `config/ssx3_us.yaml`, the scripts or the server.
- Never move, reorder or delete `INCLUDE_RODATA` lines. They emit the unit's shared constants in address
  order; changing them breaks the byte-identical build. Your C++ goes directly below its `INCLUDE_ASM` line.
- Don't change code that already matches in other functions. If you change a shared header, run
  `check` on the functions in that unit that already had C++, too.
- Unnamed functions or globals you come across go into `docs/unnamed_symbols.md` with a note.
- Data is part of the task. When a function you decompile uses a global that is still `D_XXXXXXXX`, look
  for its name in the PSP build and name it (`docs/data_sections.md`, "Variable names"): the entry in
  `config/symbol_addrs.txt`, and the real declaration in the header instead of a local `extern`.
- Never commit, push, merge or switch branches yourself; `agent_client.py` does the git work.
- If a tool fails in a way you don't understand, give the task back with `giveup` and the error in the notes.
