#include "common.h"
#include "world/chunkresolve.h"
#include "object/keyframeanim.h"

INCLUDE_ASM("_Unknown/cAnimFrame_setAnimRecord", setAnimRecord__10cAnimFramePC11tAnimRecord);
#ifdef SKIP_ASM
void cAnimFrame::setAnimRecord(const tAnimRecord* record)
{
    AnimRecord = record;
    Vals[0] = record->m_fvTranslation.x;
    Vals[1] = record->m_fvTranslation.y;
    Vals[2] = record->m_fvTranslation.z;
    Vals[3] = record->m_fvRotation.x;
    Vals[4] = record->m_fvRotation.y;
    Vals[5] = record->m_fvRotation.z;
}
#endif
