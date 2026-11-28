#include "common.h"
#include "be/belibrary.h"

INCLUDE_ASM("_Unknown/cBEProfileLib_setLocationVisited", setLocationVisited__13cBEProfileLib13eBELocationIDb);
#ifdef SKIP_ASM
void cBEProfileLib::setLocationVisited(eBELocationID location, bool visited)
{
    unsigned int bit = 1 << location;
    if (visited) {
        mVisitLocFlags |= bit;
    } else {
        mVisitLocFlags &= ~bit;
    }
}
#endif
