#include "common.h"
#include "fe/festatenetmainmenu.h"
#include "fe/festaterelogin.h"
#include "fe/festatenetaccount.h"

// The destructors, default constructors and small virtuals of cFEStateStats, cFEStateNetNews, cFEStateRelogin,
// cFEStateNetMessenger and cFEStateReadMessagePopup.

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", _$_13cFEStateStats);
#ifdef SKIP_ASM
cFEStateStats::~cFEStateStats()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", onMenuGainFocus__13cFEStateStatsP8cUIGroup);
#ifdef SKIP_ASM
void cFEStateStats::onMenuGainFocus(cUIGroup* group) {}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", _$_15cFEStateNetNews);
#ifdef SKIP_ASM
cFEStateNetNews::~cFEStateNetNews()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", onLoseTransition__15cFEStateNetNews);
#ifdef SKIP_ASM
bool cFEStateNetNews::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", __15cFEStateRelogin);
#ifdef SKIP_ASM
cFEStateRelogin::cFEStateRelogin() : cFEStateLogin(0) {}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", _$_15cFEStateRelogin);
#ifdef SKIP_ASM
cFEStateRelogin::~cFEStateRelogin()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", onLoseTransition__15cFEStateRelogin);
#ifdef SKIP_ASM
bool cFEStateRelogin::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", __20cFEStateNetMessenger);
#ifdef SKIP_ASM
cFEStateNetMessenger::cFEStateNetMessenger() : cFEStateNet(0, 0) {}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", onLoseTransition__20cFEStateNetMessenger);
#ifdef SKIP_ASM
bool cFEStateNetMessenger::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", onGainTransition__20cFEStateNetMessengerb);
#ifdef SKIP_ASM
bool cFEStateNetMessenger::onGainTransition(bool firstTime)
{
    updateSkip();
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", __24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
cFEStateReadMessagePopup::cFEStateReadMessagePopup() : cFEStateNet(0, 0) {}
#endif

INCLUDE_ASM("_Unknown/cFEStateStats_1E0E98", onLoseTransition__24cFEStateReadMessagePopup);
#ifdef SKIP_ASM
bool cFEStateReadMessagePopup::onLoseTransition()
{
    return true;
}
#endif
