#include "common.h"

extern const unsigned char* _CryptXOR_KeyFirst;   // the key passed to _CryptXOR_Start
extern const unsigned char* _CryptXOR_KeyLast;    // its last byte
extern const unsigned char* _CryptXOR_KeyCurrent; // the next key byte to use, wraps to _CryptXOR_KeyFirst
extern int _CryptXOR_State; // 4 while shut down, 6 once initialised, 5 started, 7 encrypting, 8 decrypting
// A cipher type's function table, the counterpart of ChecksumTypeT (descriptive name; the real one isn't known).
typedef struct CryptTypeT {
    int (*init)(void);
    int (*shutdown)(void);
    int (*isInitialized)(void);
    int (*start)(const void* key, unsigned int keySize);
    int (*encrypt)(void* data, unsigned int size);
    int (*decrypt)(void* data, unsigned int size);
    int (*stop)(void);
} CryptTypeT;

extern const CryptTypeT _CryptXOR_Type; // descriptive name: the cipher type's description (CryptXORQueryType)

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
int _CryptXOR_Encrypt(void* data, unsigned int size)
{
    unsigned int i;

    if (data == 0 || size == 0) {
        return 2;
    }
    if (_CryptXOR_State != 5 && _CryptXOR_State != 7) {
        return _CryptXOR_State;
    }
    for (i = 0; i < size; i++) {
        ((unsigned char*)data)[i] ^= *_CryptXOR_KeyCurrent;
        if (_CryptXOR_KeyCurrent == _CryptXOR_KeyLast) {
            _CryptXOR_KeyCurrent = _CryptXOR_KeyFirst;
        } else {
            _CryptXOR_KeyCurrent++;
        }
    }
    _CryptXOR_State = 7;
    return 0;
}
#endif

INCLUDE_ASM("crypt/cryptxor", _CryptXOR_Decrypt);
#ifdef SKIP_ASM
int _CryptXOR_Decrypt(void* data, unsigned int size)
{
    unsigned int i;

    if (data == 0 || size == 0) {
        return 2;
    }
    if (_CryptXOR_State != 5 && _CryptXOR_State != 8) {
        return _CryptXOR_State;
    }
    for (i = 0; i < size; i++) {
        ((unsigned char*)data)[i] ^= *_CryptXOR_KeyCurrent;
        if (_CryptXOR_KeyCurrent == _CryptXOR_KeyLast) {
            _CryptXOR_KeyCurrent = _CryptXOR_KeyFirst;
        } else {
            _CryptXOR_KeyCurrent++;
        }
    }
    _CryptXOR_State = 8;
    return 0;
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
    return &_CryptXOR_Type;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const unsigned char* _CryptXOR_KeyFirst = 0;
const unsigned char* _CryptXOR_KeyLast = 0;
const unsigned char* _CryptXOR_KeyCurrent = 0;
int _CryptXOR_State = 4;
#endif

#ifdef SKIP_ASM
// .rodata at this point of the file in retail.
const CryptTypeT _CryptXOR_Type = {
    _CryptXOR_Init, _CryptXOR_Shutdown, _CryptXOR_IsInitialized, _CryptXOR_Start,
    _CryptXOR_Encrypt, _CryptXOR_Decrypt, _CryptXOR_Stop,
};
#endif
