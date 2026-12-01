#include "common.h"
#include "fe/fecustom.h"

INCLUDE_ASM("_Unknown/func_001A1CB8", setPlayerCtrlMask__9cFECustomcUc);
#ifdef SKIP_ASM
void cFECustom::setPlayerCtrlMask(char userNum, unsigned char mask)
{
    mCtrlMask[userNum] = mask;
}
#endif
