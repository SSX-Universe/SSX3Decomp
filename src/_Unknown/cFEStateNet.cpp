#include "common.h"
#include "fe/festatenetbase.h"
#include "fe/festateoptions.h"

INCLUDE_ASM("_Unknown/cFEStateNet", onInputBegin__11cFEStateNetP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateNet::onInputBegin(cUIInput* input)
{
    return Unknown58;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNet", func_001DE868__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
void cFEStateNet::func_001DE868(cUIState* popup)
{
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNet", func_001DE870__11cFEStateNet);
#ifdef SKIP_ASM
bool cFEStateNet::func_001DE870()
{
    return true;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNet", func_001DE878__11cFEStateNet);
#ifdef SKIP_ASM
int cFEStateNet::func_001DE878()
{
    return D_004A1A70;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNet", fePathIsOnline__11cFEStateNet);
#ifdef SKIP_ASM
bool cFEStateNet::fePathIsOnline()
{
    return D_004A1A70 == 1;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNet", func_001DE890__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001DE890()
{
    Unknown6B0 = 1;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNet", func_001DE8A0__11cFEStateNeti);
#ifdef SKIP_ASM
void cFEStateNet::func_001DE8A0(int value)
{
    Unknown6C4 = value;
}
#endif

INCLUDE_ASM("_Unknown/cFEStateNet", func_001DE8A8__11cFEStateNet);
#ifdef SKIP_ASM
int cFEStateNet::func_001DE8A8()
{
    int result = 0;
    if (mpScreen != 0) {
        result = Unknown48 != 0;
    }
    return result;
}
#endif
