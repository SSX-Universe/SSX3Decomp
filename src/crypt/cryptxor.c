#include "common.h"

extern int _CryptXOR_State;     // 4 while shut down, 6 once initialised, 5/7/8 while running
extern const char D_00497528[]; // the cipher type's description (CryptXORQueryType)

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Init);
#ifdef SKIP_ASM
int _CryptXOR_Init(void)
{
    if (_CryptXOR_State != 4) {
        return 3;
    }
    _CryptXOR_State = 6;
    return 0;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Shutdown);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_IsInitialized);
#ifdef SKIP_ASM
int _CryptXOR_IsInitialized(void)
{
    return _CryptXOR_State != 4;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Start);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Encrypt);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Decrypt);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Stop);

INCLUDE_ASM("crypt/cryptxor", CryptXORQueryType);
#ifdef SKIP_ASM
const void* CryptXORQueryType(void)
{
    return &D_00497528;
}
#endif
