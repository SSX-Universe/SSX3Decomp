#include "common.h"
#include "fe/fepopup.h"

INCLUDE_ASM("_Unknown/cPopupInfo_setOffset", setOffset__10cPopupInfoG8t3Vector);
#ifdef SKIP_ASM
void cPopupInfo::setOffset(t3Vector offset)
{
    mvOffset = offset;
}
#endif
