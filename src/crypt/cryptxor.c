#include "common.h"

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Init);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Shutdown);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_IsInitialized);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Start);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Encrypt);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Decrypt);

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Stop);

INCLUDE_ASM("crypt/cryptxor", CryptXORQueryType);
