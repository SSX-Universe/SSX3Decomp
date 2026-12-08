#include "common.h"
#include "fe/festatenetconfig.h"

INCLUDE_ASM("_Unknown/cFEStateAuthDNAS", onGainTransition__16cFEStateAuthDNASb);
#ifdef SKIP_ASM
bool cFEStateAuthDNAS::onGainTransition(bool gaining)
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateAuthDNAS", onLoseTransition__16cFEStateAuthDNAS);
#ifdef SKIP_ASM
bool cFEStateAuthDNAS::onLoseTransition()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateAuthDNAS", func_001E0C20__Fv);
#ifdef SKIP_ASM
void func_001E0C20() {}
#endif

INCLUDE_ASM("_Unknown/cFEStateAuthDNAS", func_001DE870__16cFEStateAuthDNAS);
#ifdef SKIP_ASM
bool cFEStateAuthDNAS::func_001DE870()
{
    return false;
}
#endif
