// Out-of-line copies of the inlines in loadscreens.h, cGameLoadState.h, feloadhintstate.h, festateload.h,
// feloadstateinlodge.h, gamemodeman.h, streampause.h (see docs/decomp_workflow.md, "Inline copies").
// The start screen's progressive scan question (allocation tag "cFEStateProgressive"; retail vtable 0x0047CA18).
// The implicit destructor (#pragma implementation of main/loadscreens.h).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "loadscreens.h"
#pragma implementation "gameloadstate.h"
#pragma implementation "feloadhintstate.h"
#pragma implementation "festateload.h"
#pragma implementation "feloadstateinlodge.h"
#pragma implementation "gamemodeman.h"
#pragma implementation "streampause.h"
#endif
#include "main/loadscreens.h"
#ifdef SKIP_ASM
#include "main/loadscreensinline.h"
#endif
#include "main/gameloadstate.h"
#include "fe/feloadhintstate.h"
#include "fe/festateload.h"
#include "fe/feloadstateinlodge.h"
#include "main/gamemodeman.h"
#include "main/streampause.h"

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", _$_19cFEStateProgressive);
#endif

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__19cFEStateProgressive);
#endif

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", onWidgetEvent__19cFEStateProgressiveP8cUIThingUi);
#endif

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", onWidgetMenu__19cFEStateProgressiveP7cUIMenuUiUi);
#endif

// ~cStreamPause between them, as one run of #pragma implementation copies. July 17 has the same functions as one
// group of .gnu.linkonce.t sections, in the same order.

INCLUDE_ASM("inline/loadscreens_245228", _$_14cGameLoadState);

INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__14cGameLoadState);

INCLUDE_ASM("inline/loadscreens_245228", onGainTransition__14cGameLoadStateb);

INCLUDE_ASM("inline/loadscreens_245228", onWidgetCreate__14cGameLoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", _$_22cGameLoadStateOutLodge);

INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__22cGameLoadStateOutLodge);

INCLUDE_ASM("inline/loadscreens_245228", onWidgetCreate__22cGameLoadStateOutLodgeP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", onGainTransition__22cGameLoadStateOutLodgeb);

INCLUDE_ASM("inline/loadscreens_245228", _$_21cGameLoadStateConquer);

INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__21cGameLoadStateConquer);

INCLUDE_ASM("inline/loadscreens_245228", onWidgetCreate__21cGameLoadStateConquerP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", onGainTransition__21cGameLoadStateConquerb);

INCLUDE_ASM("inline/loadscreens_245228", _$_16cFELoadHintState);

INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__16cFELoadHintState);

INCLUDE_ASM("inline/loadscreens_245228", onGainTransition__16cFELoadHintStateb);

INCLUDE_ASM("inline/loadscreens_245228", onWidgetCreate__16cFELoadHintStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", _$_12cFELoadState);

INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__12cFELoadState);

INCLUDE_ASM("inline/loadscreens_245228", onGainTransition__12cFELoadStateb);

INCLUDE_ASM("inline/loadscreens_245228", onWidgetCreate__12cFELoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", _$_19cFELoadStateInLodge);

INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__19cFELoadStateInLodge);

INCLUDE_ASM("inline/loadscreens_245228", onWidgetCreate__19cFELoadStateInLodgeP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", onGainTransition__19cFELoadStateInLodgeb);

INCLUDE_ASM("inline/loadscreens_245228", cmpScores__12cGameModeManPCvT1);

INCLUDE_ASM("inline/loadscreens_245228", cmpTimes__12cGameModeManPCvT1);

INCLUDE_ASM("inline/loadscreens_245228", cmpRanks__12cGameModeManPCvT1);

INCLUDE_ASM("inline/loadscreens_245228", _$_12cStreamPause);

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", _$_28cFEStateProgressiveVerifyPS2);
#endif

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", onCreateScreen__28cFEStateProgressiveVerifyPS2);
#endif

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", onUpdate__28cFEStateProgressiveVerifyPS2);
#endif

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", onWidgetEvent__28cFEStateProgressiveVerifyPS2P8cUIThingUi);
#endif

#ifdef VERSION_US // PAL removed the progressive-scan front-end states
INCLUDE_ASM("inline/loadscreens_245228", onWidgetMenu__28cFEStateProgressiveVerifyPS2P7cUIMenuUiUi);
#endif

INCLUDE_ASM("inline/loadscreens_245228", widgetCreateMultiP__14cGameLoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", widgetCreateQP__14cGameLoadStateP8cUIThing);

INCLUDE_ASM("inline/loadscreens_245228", updateWidget__14cGameLoadStatec);

INCLUDE_ASM("inline/loadscreens_245228", InitwidgetMultiP__12cFELoadStatec);

INCLUDE_ASM("inline/loadscreens_245228", widgetCreateQP__12cFELoadStateP8cUIThing);
