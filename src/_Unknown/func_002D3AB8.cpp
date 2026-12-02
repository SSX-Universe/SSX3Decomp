#include "common.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_002D3AB8", setEnumTags__13cEnumMenuItemiPC11tCFMEnumTag);
#ifdef SKIP_ASM
void cEnumMenuItem::setEnumTags(int numTags, const tCFMEnumTag* tags)
{
    NumTags = numTags;
    Tags = tags;
}
#endif
