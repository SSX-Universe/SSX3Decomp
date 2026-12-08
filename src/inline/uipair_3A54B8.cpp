// Out-of-line copies of the inlines in uipair.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_003A5468.
#include "common.h"
#include "ui/uipair.h"

INCLUDE_ASM("inline/uipair_3A54B8", _$_7cUIPair);
#ifdef SKIP_ASM
cUIPair::~cUIPair()
{
    destroyPair();
}
#endif

INCLUDE_ASM("inline/uipair_3A54B8", getType__7cUIPair);
#ifdef SKIP_ASM
char cUIPair::getType()
{
    return 0x15;
}
#endif

INCLUDE_ASM("inline/uipair_3A54B8", __Q27cUIPair9tAttrPair);
#ifdef SKIP_ASM
cUIPair::tAttrPair::tAttrPair()
{
    unsigned char flags2 = m_ucFlags2 & 0xC0;
    unsigned char flags1 = m_ucFlags1 & 0xC0;
    m_ucFlags1 = flags1;
    m_ucFlags2 = flags2;
}
#endif
