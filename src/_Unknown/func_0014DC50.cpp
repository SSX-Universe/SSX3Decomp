#include "common.h"
#include "be/bedbbolt.h"

INCLUDE_ASM("_Unknown/func_0014DC50", func_0014DC50__14cUnknownBoltDBi);
#ifdef SKIP_ASM
tUnknownBoltRecord0C* cUnknownBoltDB::func_0014DC50(int charID)
{
    if (Unknown3EC[charID] > 0) {
        return &Unknown010[Unknown464[charID]];
    }
    return 0;
}
#endif
