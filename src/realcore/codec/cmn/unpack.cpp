#include "common.h"
#include "refpack.h"

// The RefPack decoder (refdecode.cpp); returns the unpacked size.
int REF_decode(void* dest, const void* compresseddata, int* compressedsize);

// Reads a big-endian number of 3 or 4 bytes.
static inline unsigned int getm(const void* src, int bytes)
{
    const unsigned char* s = (const unsigned char*)src;

    if (bytes == 4) {
        return (s[0] << 24) | (s[1] << 16) | (s[2] << 8) | s[3];
    }
    return (s[0] << 16) | (s[1] << 8) | s[2];
}

INCLUDE_ASM("realcore/codec/cmn/unpack", unpackz);
#ifdef SKIP_ASM
// Unpacks src into dst and returns the unpacked size, or 0 if src is not in a format this build decodes.
// The other recognised EA formats (0x18..0x1E, 0x30..0x34, 0x46 and their 0x80 forms) are accepted but not decoded in
// this build (the type byte is masked with 0xFE, so the 0x01 flag is ignored).
int unpackz(const void* src, void* dst)
{
    const unsigned char* s = (const unsigned char*)src;
    int len = 0;

    if (s[1] == 0xFB) {
        switch (s[0] & 0xFE) {
        case 0x10:
        case 0x90:
            len = REF_decode(dst, src, 0);
            break;
        case 0x18:
        case 0x1A:
        case 0x1C:
        case 0x1E:
        case 0x30:
        case 0x32:
        case 0x34:
        case 0x46:
        case 0x98:
        case 0x9A:
        case 0x9C:
        case 0x9E:
        case 0xB0:
        case 0xB2:
        case 0xB4:
        case 0xC6:
            break;
        }
    }
    return len;
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", unpack);
#ifdef SKIP_ASM
int unpack(const void* src, void* dst)
{
    return unpackz(src, dst);
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", unpacksizez);
#ifdef SKIP_ASM
int unpacksizez(const void* src)
{
    const unsigned char* s = (const unsigned char*)src;
    int len = 0;

    if (s[1] == 0xFB) {
        switch (s[0] & 0xFE) {
        case 0x10:
        case 0x18:
        case 0x1A:
        case 0x1E:
        case 0x30:
        case 0x32:
        case 0x34:
        case 0x46:
            len = getm(s + 2, 3);
            break;
        case 0x90:
        case 0x98:
        case 0x9A:
        case 0x9E:
        case 0xB0:
        case 0xB2:
        case 0xB4:
        case 0xC6:
            len = getm(s + 2, 4);
            break;
        case 0xC0:
            break;
        }
    }
    return len;
}
#endif

INCLUDE_ASM("realcore/codec/cmn/unpack", unpacksize);
#ifdef SKIP_ASM
int unpacksize(const void* src)
{
    return unpacksizez(src);
}
#endif
