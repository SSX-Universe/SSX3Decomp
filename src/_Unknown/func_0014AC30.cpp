#include "common.h"
#include "fe/festatecharequip.h"
#include "be/belibrary.h"

INCLUDE_ASM("_Unknown/func_0014AC30", func_0014AC30__20tUnknownBEInterface9i);
#ifdef SKIP_ASM
int tUnknownBEInterface9::func_0014AC30(int rider)
{
    return cBELibrary::getCharacterID(rider);
}
#endif
