# src/inline: out-of-line copies of header inlines

Each `.cpp` here holds only **out-of-line copies of inline functions defined in a header**, such as small
accessors (`getEngine`, `getHashName`), empty virtual defaults and inline destructors. None of these files was a
source file in the original game.

## Why these copies exist

The PS2 demo executable keeps its `.gnu.linkonce.t.<mangled name>` sections (over 2,000 of them), which suggests
the retail game was built the same way. When a source file uses an inline function and GCC can't inline it, for
example a virtual called through the vtable, a function whose address is taken, or one that is too large,
GCC emits a copy in a linkonce section. The linker keeps one copy and places it right after the code of the
first source file that emitted it. So in retail these copies sit at the tail of real source files, interleaved
with real code.

## Why they aren't in the real source files

To compare and build them now we have to emit them on purpose. The header gets `#pragma interface`, and one unit
gets `#pragma implementation "<header>"` (inside `#ifdef SKIP_ASM`, above the includes), which makes GCC 2.95
emit every inline in that header, and its vtables, into that unit. Putting the pragma into a real source file
changes what that file emits, and moving the pragma after the includes stops the copies from being emitted
at all (that cost 52 matches once). So each run of copies gets a unit of its own here instead of `_Unknown/`
(the copies have no source file to be sorted into) or the real source file.

## Naming

`inline/<header>_<address>.cpp`: the header whose inlines it emits, and the retail address where the run
starts. One header's copies can land at several places (one per source file that emitted them first), so the
address keeps the units apart. The comment at the top of each file names the unit the copies follow in retail.

## One unit per run (build time)

Every unit costs a compiler start and an object, so keep the count down: **all copies from one header that sit
next to each other in retail go in one unit**, not one file per function. If the run is broken only by unmatched
or unnamed stubs, or by a function that is really an inline of the same header, fold those into the same unit too
(an `INCLUDE_ASM` without C++ is fine there; make the inline-looking function inline in the header if no caller
`jal`s it). Only start a new unit where a real source file's code, or another header's copies, interrupt the run.
When you find a header's copies already split over several small units, merge them.

## Adding one

1. Define the function inline in its class header, with the PS2 signature (const or not exactly as the mangled
   name says).
2. Make sure the header has `#pragma interface`.
3. Give the stub's unit `#pragma implementation "<header>"` at the top, under `#ifdef SKIP_ASM` and above the
   includes, and name the unit `inline/<header>_<address>`.

A unit that also defines real (non-inline) member functions belongs to a real source file. It stays in `_Unknown/`
until it's placed and doesn't come here.

## Bodies still in their unit

The bodies normally go in the header. Some callers only match when the inline body is out of sight. These units keep the definitions separate:

- `wscriptcache_3ADC50`: `cWorld::getMissionScripts` and its siblings in world/world.cpp call the
  `cWScriptCacheEntry` getters (`jal`). With the bodies in world/wscriptcache.h, which world.cpp includes,
  GCC inlines them and 7 functions stop matching.
- `aifwddiff_340970`: `cAIFwdDiffCache::Init` only matches while the `tAIFwdDiff` constructor is out of
  sight at its `new[]`.
- The early online event copies in `event_267E18`, `event_268790` and `setupman_268658` include
  `online/eventinline.h` so the derived destructors can inline their base destructors. The row and setting
  events need the definitions before `setupman.h`. In `setupman_269008` the implicit ready and unready
  destructors call the copy of `online::Event::~Event` at 0x00267E18. Keeping the definition out of
  this unit reproduces that call. The original header boundary is unknown.

## Later

Once the source file that owns a run of copies is known and decompiled, the copies come from that file on their
own, and the unit here can go. When splat is removed at the end, this folder goes too.

## When the header can't take `#pragma interface`

`#pragma interface` stops every ordinary unit from emitting that header's inline copies. If a real source file
emits one of them in retail (a linkonce copy in the middle of the file, such as `RCMP::VIDEO_DRIVER`'s destructor
in movie/ps2/ps2videodriver), the pragma would lose that match. For such a header, leave the pragma out and make
the inline/ unit emit just the copy it needs by taking its address under `SKIP_ASM`, for example
`void (RCMP::AV_MS_TIMER::*UpdateCopy)() = &RCMP::AV_MS_TIMER::Update;` (inline/movieplayer_42E2F0). This emits
the function plus one small data symbol that retail doesn't have, which objdiff ignores.
