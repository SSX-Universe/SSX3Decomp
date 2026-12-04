#include "common.h"
#include "filesys.h"

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_typeofheader);

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_sizeofheader);

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_debuginfo);

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2740);

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentryz);

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentry);
#ifdef SKIP_ASM
char* BIG_locateentry(const void* data, const char* name, int index, int* offset, int* size)
{
    return BIG_locateentryz(data, name, index, offset, size);
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateoffset);
#ifdef SKIP_ASM
int BIG_locateoffset(const void* data, const char* name)
{
    int offset = 0;

    if (name != 0) {
        BIG_locateentry(data, name, 0, &offset, 0);
    }
    return offset;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2D30);
#ifdef SKIP_ASM
// BIG_locateoffset through BIG_locateentryz.
int func_003E2D30(const void* data, const char* name)
{
    int offset = 0;

    if (name != 0) {
        BIG_locateentryz(data, name, 0, &offset, 0);
    }
    return offset;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2D60);

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2DA8);

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locate);
#ifdef SKIP_ASM
void* BIG_locate(const void* data, const char* name)
{
    int offset = BIG_locateoffset(data, name);
    char* entry = (char*)data + offset;

    if (offset == 0) {
        entry = 0;
    }
    return entry;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2E20);
#ifdef SKIP_ASM
// BIG_locate through func_003E2D30.
void* func_003E2E20(const void* data, const char* name)
{
    int offset = func_003E2D30(data, name);
    char* entry = (char*)data + offset;

    if (offset == 0) {
        entry = 0;
    }
    return entry;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2E50);

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_count);
#ifdef SKIP_ASM
// 94.1%: retail keeps header + 8 in a0 for the 32-bit count, see docs/problematic_functions.md
int BIG_count(const void* data)
{
    const unsigned char* header = (const unsigned char*)data;
    int count = 0;
    int type = BIG_typeofheader(data);

    if (type == 1) {
        count = (header[4] << 8) | header[5];
    } else if (type > 0) {
        if (type < 4) {
            const unsigned char* p = header + 8;
            count = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
        }
    }
    return count;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2F70);

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2FC8);
