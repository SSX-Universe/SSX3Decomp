// Out-of-line copies of the inlines in feinput.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/___t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallenge.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "feinput.h"
#endif
#include "fe/feinput.h"
#include "ui/uiscreen.h"

// Out-of-line copies of the inlines in fe/feinput.h: cFEInput's constructor, destructor, key getters and getInput,
// and cScreenKeyboard's default constructor, destructor and accessors (#pragma implementation).
INCLUDE_ASM("inline/feinput_1DD508", __8cFEInput);

INCLUDE_ASM("inline/feinput_1DD508", _$_8cFEInput);

INCLUDE_ASM("inline/feinput_1DD508", getKeyReady__C8cFEInput);

INCLUDE_ASM("inline/feinput_1DD508", getVKey__C8cFEInput);

INCLUDE_ASM("inline/feinput_1DD508", getAsciiKey__C8cFEInput);

INCLUDE_ASM("inline/feinput_1DD508", getInput__C8cFEInput);

INCLUDE_ASM("inline/feinput_1DD508", __11tAttrScreen);
#ifdef SKIP_ASM
// Not an inline (retail calls it), but its code sits among these copies.
// A new screen starts focused, with no unpacked buffer of its own.
tAttrScreen::tAttrScreen()
{
    mFocused = true;
    mBufferAlloc = false;
}
#endif

INCLUDE_ASM("inline/feinput_1DD508", _$_15cScreenKeyboard);

INCLUDE_ASM("inline/feinput_1DD508", __15cScreenKeyboard);

INCLUDE_ASM("inline/feinput_1DD508", getHiScoreName__15cScreenKeyboard);

INCLUDE_ASM("inline/feinput_1DD508", getCurrentKey__15cScreenKeyboard);

INCLUDE_ASM("inline/feinput_1DD508", setIncludeNumbers__15cScreenKeyboardi);

INCLUDE_ASM("inline/feinput_1DD508", setIncludeShift__15cScreenKeyboardi);

INCLUDE_ASM("inline/feinput_1DD508", setIncludeSpace__15cScreenKeyboardi);

INCLUDE_ASM("inline/feinput_1DD508", cursorRight__15cScreenKeyboard);

INCLUDE_ASM("inline/feinput_1DD508", cursorLeft__15cScreenKeyboard);
