#include "common.h"
#include "sound/banksys.h"

// The one bank system (set by its constructor, cleared here).
extern cBankSys* D_004A3664;

INCLUDE_ASM("_Unknown/func_0028FEA0", _$_8cBankSys);
#ifdef SKIP_ASM
cBankSys::~cBankSys()
{
    delete[] mBank;
    delete[] mPatch;
    D_004A3664 = 0;
}
#endif
