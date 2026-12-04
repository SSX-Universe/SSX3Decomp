#include "common.h"

extern const unsigned char* _CryptXOR_KeyFirst;   // the key passed to _CryptXOR_Start
extern const unsigned char* _CryptXOR_KeyLast;    // its last byte
extern const unsigned char* _CryptXOR_KeyCurrent; // the next key byte to use, wraps to _CryptXOR_KeyFirst
extern int _CryptXOR_State; // 4 while shut down, 6 once initialised, 5 started, 7 encrypting, 8 decrypting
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
#ifdef SKIP_ASM
int _CryptXOR_Shutdown(void)
{
    _CryptXOR_KeyFirst = 0;
    _CryptXOR_State = 4;
    _CryptXOR_KeyLast = 0;
    _CryptXOR_KeyCurrent = 0;
    return 0;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_IsInitialized);
#ifdef SKIP_ASM
int _CryptXOR_IsInitialized(void)
{
    return _CryptXOR_State != 4;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Start);
#ifdef SKIP_ASM
int _CryptXOR_Start(const void* key, unsigned int keySize)
{
    if (key == 0 || keySize == 0) {
        return 2;
    }
    if (_CryptXOR_State == 4) {
        return 4;
    }
    _CryptXOR_KeyFirst = key;
    _CryptXOR_KeyLast = (const unsigned char*)key + keySize - 1;
    _CryptXOR_KeyCurrent = key;
    _CryptXOR_State = 5;
    return 0;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Encrypt);
#ifdef SKIP_ASM
// 78.7%: retail precomputes the next key pointer in a delay slot, see docs/problematic_functions.md
int _CryptXOR_Encrypt(void* data, unsigned int size)
{
    unsigned char* p;
    unsigned int i;

    if (data == 0 || size == 0) {
        return 2;
    }
    if (_CryptXOR_State == 5 || _CryptXOR_State == 7) {
        p = (unsigned char*)data;
        for (i = 0; i < size; i++) {
            *p++ ^= *_CryptXOR_KeyCurrent;
            if (_CryptXOR_KeyCurrent == _CryptXOR_KeyLast) {
                _CryptXOR_KeyCurrent = _CryptXOR_KeyFirst;
            } else {
                _CryptXOR_KeyCurrent++;
            }
        }
        _CryptXOR_State = 7;
        return 0;
    }
    return _CryptXOR_State;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Decrypt);
#ifdef SKIP_ASM
// 78.7%: retail precomputes the next key pointer in a delay slot, see docs/problematic_functions.md
int _CryptXOR_Decrypt(void* data, unsigned int size)
{
    unsigned char* p;
    unsigned int i;

    if (data == 0 || size == 0) {
        return 2;
    }
    if (_CryptXOR_State == 5 || _CryptXOR_State == 8) {
        p = (unsigned char*)data;
        for (i = 0; i < size; i++) {
            *p++ ^= *_CryptXOR_KeyCurrent;
            if (_CryptXOR_KeyCurrent == _CryptXOR_KeyLast) {
                _CryptXOR_KeyCurrent = _CryptXOR_KeyFirst;
            } else {
                _CryptXOR_KeyCurrent++;
            }
        }
        _CryptXOR_State = 8;
        return 0;
    }
    return _CryptXOR_State;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Stop);
#ifdef SKIP_ASM
int _CryptXOR_Stop(void)
{
    if (_CryptXOR_State == 5 || _CryptXOR_State == 7 || _CryptXOR_State == 8) {
        _CryptXOR_State = 5;
        _CryptXOR_KeyCurrent = _CryptXOR_KeyFirst;
    }
    return 0;
}
#endif

INCLUDE_ASM("crypt/cryptxor", CryptXORQueryType);
#ifdef SKIP_ASM
const void* CryptXORQueryType(void)
{
    return &D_00497528;
}
#endif
