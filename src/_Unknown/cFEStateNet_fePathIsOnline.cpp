#include "common.h"
#include "_Unknown/cFEStateNet.h"
#include "fe/festateoptions.h"

INCLUDE_ASM("_Unknown/cFEStateNet_fePathIsOnline", fePathIsOnline__11cFEStateNet);
#ifdef SKIP_ASM
bool cFEStateNet::fePathIsOnline()
{
    return D_004A1A70 == 1;
}
#endif
