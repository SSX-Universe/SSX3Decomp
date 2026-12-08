// cFEStateCharEquip's small accessors, which retail keeps after cFEStateNetHelpPopup's. Written out of line here.
#include "common.h"
#include "fe/festatecharequip.h"

INCLUDE_ASM("_Unknown/cFEStateCharEquip_1DF9B0", isEquipMode__17cFEStateCharEquip);
#ifdef SKIP_ASM
bool cFEStateCharEquip::isEquipMode()
{
    bool equipping = mMode == 1;
    return equipping;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateCharEquip_1DF9B0", isIconsLoaded__17cFEStateCharEquip);
#ifdef SKIP_ASM
int cFEStateCharEquip::isIconsLoaded()
{
    return mLoaded;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateCharEquip_1DF9B0", setCanSwitchEquipMode__17cFEStateCharEquipi);
#ifdef SKIP_ASM
void cFEStateCharEquip::setCanSwitchEquipMode(int canSwitch)
{
    mCanSwitchMode = canSwitch;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateCharEquip_1DF9B0", canSwitchEquipMode__17cFEStateCharEquip);
#ifdef SKIP_ASM
int cFEStateCharEquip::canSwitchEquipMode()
{
    return mCanSwitchMode;
}
#endif
