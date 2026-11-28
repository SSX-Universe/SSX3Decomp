#include "common.h"
#include "main/memcard.h"

INCLUDE_ASM("_Unknown/cMemCard_DeleteInstance", DeleteInstance__8cMemCardP8cMemCard);
#ifdef SKIP_ASM
void cMemCard::DeleteInstance(cMemCard* pMemCard)
{
    delete pMemCard;
}
#endif
