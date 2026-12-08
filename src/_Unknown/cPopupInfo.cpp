#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fepopup.h"
#endif
#include "fe/fepopup.h"

// Out-of-line copies of the inlines in fe/fepopup.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cPopupInfo", setPopupType__10cPopupInfoi);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupType__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD930);

INCLUDE_ASM("_Unknown/cPopupInfo", getMiscData__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setPassUpdate__10cPopupInfob);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD948);

INCLUDE_ASM("_Unknown/cPopupInfo", setOffset__10cPopupInfoG8t3Vector);
#ifdef SKIP_ASM
void cPopupInfo::setOffset(t3Vector offset)
{
    mvOffset = offset;
}
#endif

INCLUDE_ASM("_Unknown/cPopupInfo", getOffset__10cPopupInfo);
#ifdef SKIP_ASM
t3Vector cPopupInfo::getOffset()
{
    return mvOffset;
}
#endif

INCLUDE_ASM("_Unknown/cPopupInfo", setDefaultOption__10cPopupInfoi);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD9B8);

INCLUDE_ASM("_Unknown/cPopupInfo", setReceivePrevCommand__10cPopupInfob);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD9C8);

INCLUDE_ASM("_Unknown/cPopupInfo", setLayerOffset__10cPopupInfoi);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD9D8);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD9E0);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD9E8);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD9F0);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DD9F8);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDA00);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDA08);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDA10);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDA18);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDA20);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDA28);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDA78);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDAC8);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDB18);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", func_001DDB68);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupPostPending__10cPopupInfo);
