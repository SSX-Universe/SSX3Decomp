#include "common.h"
#include "filesys.h"
#include <string.h>

// The PSP build's getm and getm64 (inlined here): a big-endian number of 1 to 4 bytes (0 for any other
// width), and of 1 to 8 bytes.
static inline unsigned int getm(const void* src, int bytes)
{
    const unsigned char* s = (const unsigned char*)src;

    if (bytes == 1) {
        return s[0];
    }
    if (bytes == 2) {
        return (s[0] << 8) | s[1];
    }
    if (bytes == 3) {
        return (s[0] << 16) | (s[1] << 8) | s[2];
    }
    if (bytes == 4) {
        return (s[0] << 24) | (s[1] << 16) | (s[2] << 8) | s[3];
    }
    return 0;
}

static inline unsigned long getm64(const void* src, int bytes)
{
    if (bytes < 5) {
        return getm(src, bytes);
    }
    return ((unsigned long)getm(src, bytes - 4) << 32) | getm((const char*)src + bytes - 4, 4);
}

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_typeofheader);
#ifdef SKIP_ASM
int BIG_typeofheader(const void* data)
{
    const unsigned char* header = (const unsigned char*)data;
    int type;

    if (((header[0] << 8) | header[1]) == 0xC0FB) {
        type = 1;
    } else {
        unsigned int magic = (header[0] << 24) | (header[1] << 16) | (header[2] << 8) | header[3];
        if (magic == 0x42494746) { // "BIGF"
            type = 2;
        } else {
            type = (magic & 0xFFFFFF00) == 0x42494700 ? 3 : 0; // "BIG" and a digit
        }
    }
    return type;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_sizeofheader);
#ifdef SKIP_ASM
int BIG_sizeofheader(const void* data)
{
    const unsigned char* header = (const unsigned char*)data;
    int size = 0;
    int type = BIG_typeofheader(data);

    if (type == 1) {
        size = getm(header + 2, 2) + 4;
    } else if (type > 0) {
        if (type < 4) {
            size = getm(header + 12, 4);
        }
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_debuginfo__FPCvPiPUi);
#ifdef SKIP_ASM
// Reads the debug trailer at the end of a BIG header: a letter, a three-digit version and a 32-bit stamp.
// Returns the trailer's size (8), or 0 when there is none.
int BIG_debuginfo(const void* data, int* version, unsigned int* stamp)
{
    int size = 0;
    const unsigned char* end = (const unsigned char*)data + BIG_sizeofheader(data);
    const unsigned char* p = end - 8;

    if ((unsigned int)(p[0] - 'A') < 26 || (unsigned int)(p[0] - 'a') < 26) {
        if ((unsigned int)(p[1] - '0') < 10 && (unsigned int)(p[2] - '0') < 10 && (unsigned int)(p[3] - '0') < 10) {
            size = 8;
            if (version != 0) {
                *version = ((char)p[1] - '0') * 100 + ((char)p[2] - '0') * 10 + ((char)p[3] - '0');
            }
            if (stamp != 0) {
                *stamp = getm(end - 4, 4);
            }
        }
    }
    return size;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2740);
#ifdef SKIP_ASM
// The version in a BIG header's debug trailer, or 0.
int func_003E2740(const void* data)
{
    int version = 0;

    BIG_debuginfo(data, &version, 0);
    return version;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_locateentryz);
#ifdef SKIP_ASM
// 99.1%: in the index loop retail computes the name address before copying entry + offsetbytes; see
// docs/problematic_functions.md
char* BIG_locateentryz(const void* data, const char* name, int index, int* offset, int* size)
{
    const unsigned char* entry = (const unsigned char*)data + 16;
    int offsetbytes = 4;
    int sizebytes = 4;
    int i = 0;
    int debugsize = BIG_debuginfo(data, 0, 0);
    const unsigned char* end = (const unsigned char*)data + BIG_sizeofheader(data) - debugsize;
    char* entryname;

    switch (BIG_typeofheader(data)) {
    case 2:
        break;
    case 3:
        // "BIGn": n-byte offsets, sizes of at most 4 bytes
        sizebytes = ((const char*)data)[3] - '0';
        offsetbytes = sizebytes;
        if (sizebytes > 4) {
            sizebytes = 4;
        }
        break;
    case 1:
        entry = (const unsigned char*)data + 6;
        offsetbytes = 3;
        sizebytes = 3;
        break;
    }
    if (name != 0) {
        while (entry < end) {
            entryname = (char*)entry + offsetbytes + sizebytes;
            if (func_003E2490(entryname, name) == 0) {
                if (offset != 0) {
                    *offset = getm64(entry, offsetbytes);
                }
                if (size != 0) {
                    *size = getm(entry + offsetbytes, sizebytes);
                }
                return entryname;
            }
            entry = (const unsigned char*)entryname + strlen(entryname) + 1;
        }
    } else {
        while (entry < end) {
            entryname = (char*)entry + offsetbytes + sizebytes;
            if (i == index) {
                if (offset != 0) {
                    *offset = getm64(entry, offsetbytes);
                }
                if (size != 0) {
                    *size = getm(entry + offsetbytes, sizebytes);
                }
                return entryname;
            }
            i++;
            entry = (const unsigned char*)entryname + strlen(entryname) + 1;
        }
    }
    if (offset != 0) {
        *offset = 0;
    }
    if (size != 0) {
        *size = 0;
    }
    return 0;
}
#endif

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
#ifdef SKIP_ASM
// The address of a BIG archive's member number index (through BIG_locateentry), or null.
void* func_003E2D60(const void* data, int index)
{
    int offset;

    if (BIG_locateentry(data, 0, index, &offset, 0) != 0) {
        return (char*)data + offset;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2DA8);
#ifdef SKIP_ASM
// The address of a BIG archive's member number index (through BIG_locateentryz), or null.
void* func_003E2DA8(const void* data, int index)
{
    int offset;

    if (BIG_locateentryz(data, 0, index, &offset, 0) != 0) {
        return (char*)data + offset;
    }
    return 0;
}
#endif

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
#ifdef SKIP_ASM
// Locates each member named in a comma-separated list, storing their addresses in order. The list is
// split in place while it's read and restored afterwards.
void func_003E2E50(const void* data, char* names, void** addresses)
{
    char* comma;

    do {
        comma = strchr(names, ',');
        if (comma != 0) {
            *comma = 0;
        }
        *addresses++ = BIG_locate(data, names);
        if (comma != 0) {
            *comma++ = ',';
            names = comma;
        }
    } while (comma != 0);
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", BIG_count);
#ifdef SKIP_ASM
int BIG_count(const void* data)
{
    const unsigned char* header = (const unsigned char*)data;
    int count = 0;
    int type = BIG_typeofheader(data);

    if (type == 1) {
        count = getm(header + 4, 2);
    } else if (type > 0) {
        if (type < 4) {
            count = getm(header + 8, 4);
        }
    }
    return count;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2F70);
#ifdef SKIP_ASM
// Copies the name of a BIG archive's member number index (through BIG_locateentry) into buffer; an empty string and
// null when there is no such member.
char* func_003E2F70(const void* data, int index, char* buffer)
{
    char* name = BIG_locateentry(data, 0, index, 0, 0);

    if (name != 0) {
        strcpy(buffer, name);
        return buffer;
    }
    *buffer = 0;
    return 0;
}
#endif

INCLUDE_ASM("realcore/file/cmn/locatbig", func_003E2FC8);
#ifdef SKIP_ASM
// Copies the name of a BIG archive's member number index (through BIG_locateentryz) into buffer; an empty string and
// null when there is no such member.
char* func_003E2FC8(const void* data, int index, char* buffer)
{
    char* name = BIG_locateentryz(data, 0, index, 0, 0);

    if (name != 0) {
        strcpy(buffer, name);
        return buffer;
    }
    *buffer = 0;
    return 0;
}
#endif
