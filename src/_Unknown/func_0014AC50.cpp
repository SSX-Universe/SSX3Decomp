#include "common.h"
#include "fe/festatecharequip.h"
#include "be/belibrary.h"

INCLUDE_ASM("_Unknown/func_0014AC50", func_0014AC50__20tUnknownBEInterface9i);
#ifdef SKIP_ASM
int tUnknownBEInterface9::func_0014AC50(int rider)
{
    return cBELibrary::getProfileIndex(rider);
}
#endif
