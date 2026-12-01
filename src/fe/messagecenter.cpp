#include "common.h"
#include "fe/messagecenter.h"
#include "be/be.h"
#include "be/beintplayer.h"

INCLUDE_ASM("fe/messagecenter", func_001E39F8__Fv);
#ifdef SKIP_ASM
tUnknownMessageList* func_001E39F8()
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147908(0);
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3A30__Fi);
#ifdef SKIP_ASM
bool func_001E3A30(int flag)
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147980(0, flag) != 0;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3A78__Fib);
#ifdef SKIP_ASM
void func_001E3A78(int flag, bool value)
{
    static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147A30(0, flag, value);
}
#endif

