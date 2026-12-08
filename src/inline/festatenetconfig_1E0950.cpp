// Out-of-line copies of the inlines in festatenetconfig.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/festatenetaccount_1E0880.
#include "common.h"
#include "fe/festatenetconfig.h"

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetconfig_1E0950", __22cFEStateChallengePopup);
#ifdef SKIP_ASM
cFEStateChallengePopup::cFEStateChallengePopup()
    : cFEStateNet(0, 0), Unknown6D0(false), Unknown6D8(&D_00441268)
{
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", _$_22cFEStateChallengePopup);
#ifdef SKIP_ASM
cFEStateChallengePopup::~cFEStateChallengePopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", onLoseTransition__22cFEStateChallengePopup);
#ifdef SKIP_ASM
bool cFEStateChallengePopup::onLoseTransition()
{
    return true;
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetconfig_1E0950", __30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
cFEStateChallengeReceivedPopup::cFEStateChallengeReceivedPopup() : cFEStateNet(0, 0)
{
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", _$_30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
cFEStateChallengeReceivedPopup::~cFEStateChallengeReceivedPopup()
{
    static_cast<cFEStateNet*>(mpParentState)->updateSkip();
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", onLoseTransition__30cFEStateChallengeReceivedPopup);
#ifdef SKIP_ASM
bool cFEStateChallengeReceivedPopup::onLoseTransition()
{
    return true;
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetconfig_1E0950", __29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
cFEStateOnlineCharacterSelect::cFEStateOnlineCharacterSelect() : cFEStateNet(0, 0)
{
    Unknown6DC = 0;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", _$_29cFEStateOnlineCharacterSelect);
#ifdef SKIP_ASM
cFEStateOnlineCharacterSelect::~cFEStateOnlineCharacterSelect()
{
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetconfig_1E0950", __17cFEStateNetConfig);
#ifdef SKIP_ASM
cFEStateNetConfig::cFEStateNetConfig() : cFEStateNet(0, 0)
{
    Unknown6D0 = 0;
    Unknown6D4 = 0;
    Unknown6D8 = 0;
    Unknown6DC = 0;
    Unknown6E4 = 0;
    Unknown6E8 = 0;
    Unknown6F0 = 0;
    Unknown6F4 = 0;
    Unknown6F8 = 0;
    Unknown6FC = 0;
    Unknown700 = 0;
    Unknown704 = 0;
    Unknown710 = 0;
    Unknown714 = 0;
    Unknown718 = 0;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", updateSkip__17cFEStateNetConfig);
#ifdef SKIP_ASM
void cFEStateNetConfig::updateSkip()
{
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", func_001DE870__17cFEStateNetConfig);
#ifdef SKIP_ASM
bool cFEStateNetConfig::func_001DE870()
{
    return false;
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetconfig_1E0950", __16cFEStateAuthDNAS);
#ifdef SKIP_ASM
cFEStateAuthDNAS::cFEStateAuthDNAS() : cFEStateNet(0, 0)
{
    Unknown6F4 = 2;
    Unknown6F8 = 0x1E;
    Unknown6D0 = 0;
    mpTextAuth = 0;
    Unknown6E4 = 0;
    Unknown6FC = 0;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", onGainTransition__16cFEStateAuthDNASb);
#ifdef SKIP_ASM
bool cFEStateAuthDNAS::onGainTransition(bool gaining)
{
    return true;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", onLoseTransition__16cFEStateAuthDNAS);
#ifdef SKIP_ASM
bool cFEStateAuthDNAS::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", updateSkip__16cFEStateAuthDNAS);
#ifdef SKIP_ASM
void cFEStateAuthDNAS::updateSkip() {}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", func_001DE870__16cFEStateAuthDNAS);
#ifdef SKIP_ASM
bool cFEStateAuthDNAS::func_001DE870()
{
    return false;
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festatenetconfig_1E0950", __21cFEStateAuthDNASError);
#ifdef SKIP_ASM
cFEStateAuthDNASError::cFEStateAuthDNASError() : cFEStateNet(0, 0)
{
    Unknown6D0 = 0;
    Unknown6D4 = 0;
    Unknown6D8 = 0;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", onLoseTransition__21cFEStateAuthDNASError);
#ifdef SKIP_ASM
bool cFEStateAuthDNASError::onLoseTransition() {
    return true;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", updateSkip__21cFEStateAuthDNASError);
#ifdef SKIP_ASM
void cFEStateAuthDNASError::updateSkip()
{
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", func_001DE870__21cFEStateAuthDNASError);
#ifdef SKIP_ASM
bool cFEStateAuthDNASError::func_001DE870()
{
    return false;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", onGainTransition__21cFEStateNetAccountMemb);
#ifdef SKIP_ASM
bool cFEStateNetAccountMem::onGainTransition(bool gained)
{
    return true;
}
#endif

INCLUDE_ASM("inline/festatenetconfig_1E0950", onLoseTransition__21cFEStateNetAccountMem);
#ifdef SKIP_ASM
bool cFEStateNetAccountMem::onLoseTransition() {
    return true;
}
#endif
