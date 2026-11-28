#include "common.h"
#include "ai/dangerman.h"

INCLUDE_ASM("_Unknown/cDangerMan_DeleteTrackedDangerElemRecord", DeleteTrackedDangerElemRecord__10cDangerManPQ210cDangerMan15tDangerElemInfo);
#ifdef SKIP_ASM
void cDangerMan::DeleteTrackedDangerElemRecord(tDangerElemInfo* elem)
{
    elem->state = keDangerElemState_Dead;
    mTrackedDangerElemNum--;
}
#endif
