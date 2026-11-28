#include "common.h"
#include "fe/fepopup.h"

INCLUDE_ASM("_Unknown/cPopupInfo_getOffset", getOffset__10cPopupInfo);
#ifdef SKIP_ASM
t3Vector cPopupInfo::getOffset()
{
    return mvOffset;
}
#endif
