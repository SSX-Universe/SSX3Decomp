# Style and naming guide

How decompiled code in `src/` should look. The naming rules come from the original symbols: the
SSX On Tour (PSP) debug map and DWARF types, the PS2 prototype asserts, and names already confirmed
in this repo. **When a real name is known, always use it, even if it breaks these patterns.** The rules
below are for choosing names that aren't known yet, so that guesses look like the rest of the code.

## Files

- One `.cpp` per original translation unit, with the original lower-case file name and directory:
  `src/util/menu.cpp`, `src/wscript/wscriptman.cpp`. Names come from the prototype asserts and the PSP
  map (see `src/readme.md`); keep their spelling, including odd cases such as `sound/ssxAudio.cpp`.
- A header with the same name holds the classes of that file: `src/util/menu.h`. Include guards are
  `DIR_FILE_H` (`UTIL_MENU_H`).
- Include project headers by path from `src` (`#include "util/menu.h"`). C library headers use angle
  brackets (`#include <string.h>`); stand-ins for those are in `include/`.

## Type names

| Kind | Prefix | Examples |
|---|---|---|
| Class (has methods, often virtuals) | `c` | `cMenuSys`, `cWScriptProcess`, `cReplayFrameList` |
| Plain struct / record / value type | `t` | `tRect`, `tARGB`, `t3Vector`, `tTrigger`, `tSSXScriptBankInfo` |
| Enum | `e` (newer code) or `t` (older code) | `eInputStates`, `eBEMedalID`, `tMenuKeys`, `tMIR` |
| Engine / platform library class | `cBX`, `cPS2`, `cBx` | `cBXString`, `cBxReplayFrame` |

- Types nested in a class keep the same prefixes: `cInputMapParser::tParseNode`,
  `cColorMenuItem::tCMIColor`, `cInputPreProcessor::tInputSource`.
- Plural or role nouns for managers: `...Man` (`cWScriptMan`, `cTransitionMan`), `...Interface` for back-end
  facades (`cBEMissionInterface`), `...List`, `...Pool`, `...State`.

## Members

- **Data members are PascalCase with no prefix:** `MenuDepth`, `FocusItem`, `Items`, `NumItems`,
  `CurrentToken`, `FreeParseNodes`. This is by far the most common style.
- Counts are `NumX` (`NumItems`, `NumTags`, `NumIdentifiers`), maxima `MaxX`, flags `IsX`/`HasX` or a plain
  adjective (`Active`, `Human`, `Local`, `Disabled`).
- Linked lists use `Next`/`Prev`, and a list owner uses `Head`/`Tail` or `List`.
- Some back-end (`be/`) and later code uses `m`/`m_`/`b` prefixes (`m_missionSet`, `mNextLocation`,
  `bIsBamLocation`). Keep those where the debug info gives them; don't invent new ones.
- Singletons are a static member called `instance`, or a global `TheX` (`TheWScriptMan`).

## Functions

- **Methods are camelCase** in most systems: `getFocus`, `onGainFocus`, `addItem`, `removeHead`,
  `setMinMax`. About 80% of the PSP methods use this style.
- **Some subsystems use PascalCase methods**: audio (`cSSXAudio::PauseAudio`, `RiderCreated`), the
  graphics managers, the script engines (`cSSXScriptEngine::IsPauseMenuAllowed`), the memory-card overlay,
  TRC, and `tSSXScriptBankInfo::Clear`. Follow the style of the class you're in.
- Common verbs: `init`/`purge` (set up / free everything), `reset`, `update`, `render`/`preRender`,
  `input`, `load`/`unload`, `add`/`rem` (`addItem`, `remItem`, `remAllItems`), `find`, `lookup`,
  `create`/`destroy`, `read`/`write` (`readFromReplayFrame`, `writeToReplayFrame`).
- Accessors: `getX`/`setX`, `isX`/`hasX`. One-line accessors are inline in the header.
- Event handlers start with `on`: `onGainFocus`, `onLoseFocus`, `onCommand`, `onChange`.
- Free functions are camelCase (`prettyFloat`) or follow their library's style: C libraries keep their own
  (`md5_init`, `memcpy`), the BX engine layer uses `BX`/`bx` prefixes (`BXsrand`, `bxFailAssert`,
  `BXFILE_exists`).

## Constants and enumerators

The original code uses several enumerator styles. Match the enum you're extending; for new guesses,
prefer `k` + PascalCase:

| Style | Examples |
|---|---|
| `k` + PascalCase | `kMenuKeyUp`, `kTokenSemicolon`, `kNodeConstant` |
| `k` + group + `_` + name | `kIS_MenuLeft`, `kButtonModifier_Held`, `kMEDAL_GOLD` |
| Upper-case group prefix | `MIR_PopMenu`, `MIGF_FromOutside`, `CMI_Red` |

Magic numbers that have a known meaning become named enumerators or are explained in a comment.

## Unknown names

- Keep `func_XXXXXXXX` / `D_XXXXXXXX` names until there is evidence for a real one. Don't invent names to make
  code look finished.
- When you must name something yourself (a local variable, a parameter, a member the PSP build doesn't have),
  pick a plain descriptive name in the style above. For a member whose purpose is unknown, use its offset:
  `int Unknown94;` or `char Unknown04[0xA8];`, with a comment saying what is known.
- Record unnamed functions and globals in [unnamed_symbols.md](unnamed_symbols.md).

## Code layout

```cpp
// What the function does, when that isn't obvious from its name.
tMIR cBoolMenuItem::input()
{
    tMIR result = cMenuItem::input();

    if (isLocked() || result != MIR_Null) {
        return result;
    }

    if (getKey() == kMenuKeySelect) {
        *Flag = !*Flag;
        Menu->onChange(this);
    }
    return result;
}
```

- 4-space indents, no tabs. Function braces go on their own line; control-statement braces go on the same
  line, and they are always used, even for one statement.
- Use `0` for null pointers (pre-C++11; there's no `nullptr`) and `true`/`false` for `bool`.
- Float literals have an `f` suffix (`0.0f`, `1.0f`).
- Keep the statement order needed for a match, but otherwise write the most natural form. Split long
  conditions over lines at `&&`/`||`.
- Headers list members in offset order with offset comments (`/* 0x48 */ tMenuKeys Key;`) and mark where
  the vtable pointer sits (`/* 0x10 */ // vtable pointer`). Put the size of the class in its comment.
- Comments explain intent or something non-obvious (what Head and Tail mean, a constant's meaning, why
  the code does something odd). Don't narrate the code line by line, and don't leave decompiler leftovers
  (`param_1`, `uVar3`, `// WARNING`).
- Use C++ the way this compiler era did: classes with access specifiers, `virtual`, references, inline
  accessors, `new`/`delete`. No templates beyond what the original uses, no STL, no exceptions, no RTTI.
