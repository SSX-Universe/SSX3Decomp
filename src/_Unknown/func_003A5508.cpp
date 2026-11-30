#include "common.h"
#include "ui/uipair.h"

INCLUDE_ASM("_Unknown/func_003A5508", __Q27cUIPair9tAttrPair);
#ifdef SKIP_ASM
cUIPair::tAttrPair::tAttrPair()
{
    unsigned char flags2 = m_ucFlags2 & 0xC0;
    unsigned char flags1 = m_ucFlags1 & 0xC0;
    m_ucFlags1 = flags1;
    m_ucFlags2 = flags2;
}
#endif

