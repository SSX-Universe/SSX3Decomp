#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fepopup.h"
#endif
#include "fe/fepopup.h"

// Out-of-line copies of the inlines in fe/fepopup.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cPopupInfo", setPopupType__10cPopupInfoi);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupType__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setMiscData__10cPopupInfoi);

INCLUDE_ASM("_Unknown/cPopupInfo", getMiscData__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setPassUpdate__10cPopupInfob);

INCLUDE_ASM("_Unknown/cPopupInfo", getPassUpdate__10cPopupInfo);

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

INCLUDE_ASM("_Unknown/cPopupInfo", getDefaultOption__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setReceivePrevCommand__10cPopupInfob);

INCLUDE_ASM("_Unknown/cPopupInfo", getReceivePrevCommand__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setLayerOffset__10cPopupInfoi);

INCLUDE_ASM("_Unknown/cPopupInfo", getLayerOffset__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setBackgroundType__10cPopupInfo16ePopupBackground);

INCLUDE_ASM("_Unknown/cPopupInfo", getBackgroundType__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setMaxCharacters__10cPopupInfoi);

INCLUDE_ASM("_Unknown/cPopupInfo", getMaxCharacters__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setMinBackgroundSize__10cPopupInfof);

INCLUDE_ASM("_Unknown/cPopupInfo", getMinBackgroundSize__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setUseCenterAlignedOptions__10cPopupInfob);

INCLUDE_ASM("_Unknown/cPopupInfo", getUseCenterAlignedOptions__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setUseCenterAlignedText__10cPopupInfob);

INCLUDE_ASM("_Unknown/cPopupInfo", getUseCenterAlignedText__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupMessage__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupMessage__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupTitle__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupTitle__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxTitle__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupEntryBoxTitle__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupEntryBoxInitial__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupEntryBoxInitial__10cPopupInfo);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoPCc);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoPCUs);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoUi);

INCLUDE_ASM("_Unknown/cPopupInfo", setPopupPostPending__10cPopupInfoPC13tPopupElement);

INCLUDE_ASM("_Unknown/cPopupInfo", getPopupPostPending__10cPopupInfo);
