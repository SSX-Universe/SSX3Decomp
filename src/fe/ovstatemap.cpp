#include "common.h"
#include "fe/ovstatemap.h"

INCLUDE_ASM("fe/ovstatemap", func_002009D0);

INCLUDE_ASM("fe/ovstatemap", onGainTransition__15cUITemplate_MAPb);
#ifdef SKIP_ASM
bool cUITemplate_MAP::onGainTransition(bool gained)
{
    if (gained) {
        setupMenuFocus(mMapState);
        setupMenus();
        setupLocationInfo();
        setShowInfo(mShowInfo);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstatemap", onGainFocus__15cUITemplate_MAP);

INCLUDE_ASM("fe/ovstatemap", func_00200AF0);

INCLUDE_ASM("fe/ovstatemap", isMapEventCompleted__15cUITemplate_MAPG12tMapLocation9eBEPeakID);

INCLUDE_ASM("fe/ovstatemap", isMapEventLocked__15cUITemplate_MAP12eBEGameEvent9eBEPeakID);

