// Out-of-line copies of the inlines in festatenetmainmenu.h, festaterelogin.h, festatenetaccount.h (see
// docs/decomp_workflow.md, "Inline copies").
// The destructors, default constructors and small virtuals of cFEStateStats, cFEStateNetNews, cFEStateRelogin,
// cFEStateNetMessenger and cFEStateReadMessagePopup.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festatenetmainmenu.h"
#pragma implementation "festaterelogin.h"
#pragma implementation "festatenetaccount.h"
#endif
#include "fe/festatenetmainmenu.h"
#include "fe/festaterelogin.h"
#include "fe/festatenetaccount.h"

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", _$_13cFEStateStats);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", onMenuGainFocus__13cFEStateStatsP8cUIGroup);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", _$_15cFEStateNetNews);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", onLoseTransition__15cFEStateNetNews);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", __15cFEStateRelogin);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", _$_15cFEStateRelogin);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", onLoseTransition__15cFEStateRelogin);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", __20cFEStateNetMessenger);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", onLoseTransition__20cFEStateNetMessenger);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", onGainTransition__20cFEStateNetMessengerb);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", __24cFEStateReadMessagePopup);

INCLUDE_ASM("inline/festatenetmainmenu_1E0E98", onLoseTransition__24cFEStateReadMessagePopup);
