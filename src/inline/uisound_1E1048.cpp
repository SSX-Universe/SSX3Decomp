// Out-of-line copies of the inlines in uisound.h, uiengine.h, uiinput.h (see docs/decomp_workflow.md, "Inline copies").
// Out-of-line copies of the inlines in ui/uisound.h, ui/uiengine.h and ui/uiinput.h (see docs/decomp_workflow.md,
// "Inline copies"): the default virtuals of cUISoundInterface, cUICustomInterface and cUIInput, and
// cUILocaleInterface::setTextNumCharFlag. In retail they follow inline/festatenetmainmenu_1E0E98.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uisound.h"
#pragma implementation "uiengine.h"
#pragma implementation "uiinput.h"
#endif
#include "ui/uisound.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"

INCLUDE_ASM("inline/uisound_1E1048", _$_17cUISoundInterface);

INCLUDE_ASM("inline/uisound_1E1048", playSound__17cUISoundInterfacei);

INCLUDE_ASM("inline/uisound_1E1048", soundInitialize__17cUISoundInterface);

INCLUDE_ASM("inline/uisound_1E1048", soundShutdown__17cUISoundInterface);

INCLUDE_ASM("inline/uisound_1E1048", setTextNumCharFlag__18cUILocaleInterfaceb);

INCLUDE_ASM("inline/uisound_1E1048", _$_18cUICustomInterface);

INCLUDE_ASM("inline/uisound_1E1048", onUpdate__18cUICustomInterface);

INCLUDE_ASM("inline/uisound_1E1048", onScreenEvent__18cUICustomInterfaceP9cUIScreenUi);

INCLUDE_ASM("inline/uisound_1E1048", getNextState__18cUICustomInterfaceP8cUIStatei);

INCLUDE_ASM("inline/uisound_1E1048", getPrevState__18cUICustomInterfaceP8cUIStatei);

INCLUDE_ASM("inline/uisound_1E1048", _$_8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", getState__C8cUIInputc);

INCLUDE_ASM("inline/uisound_1E1048", isStart__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isSelect__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isNext__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isPrevious__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isOption__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isMisc__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isNextHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isPreviousHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isOptionHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isMiscHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isNextReleased__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isPreviousReleased__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isOptionReleased__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isMiscReleased__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isUp__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isDown__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isLeft__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isRight__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isUpHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isDownHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isLeftHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isRightHeld__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isRShift1__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isRShift2__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isLShift1__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isLShift2__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isRShift1Held__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isRShift2Held__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isLShift1Held__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isLShift2Held__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isCamZoom__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isCamPan__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", isCamRotate__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", getCamZoom__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", getCamPan__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", getCamRotate__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", keyPressed__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", getKeyReady__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", getVKey__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", getAsciiKey__C8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", setPadNum__8cUIInputUc);

INCLUDE_ASM("inline/uisound_1E1048", isActive__8cUIInput);

INCLUDE_ASM("inline/uisound_1E1048", update__8cUIInput);
