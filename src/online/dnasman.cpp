#include "common.h"
#include "online/dnasman.h"
#include "asyncfile.h"
#include "bx/memman.h"
#include "dnas.h"
#include "netconn.h"
#include "realmem.h"
#include "ustr.h"
#include <string.h>

INCLUDE_ASM("online/dnasman", __16tUnknownDNASAuth);
#ifdef SKIP_ASM
tUnknownDNASAuth::tUnknownDNASAuth()
{
    func_00256228();
}
#endif

INCLUDE_ASM("online/dnasman", _$_16tUnknownDNASAuth);
#ifdef SKIP_ASM
tUnknownDNASAuth::~tUnknownDNASAuth()
{
    func_00256250();
}
#endif

INCLUDE_ASM("online/dnasman", func_00256228__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_00256228()
{
    Unknown18 = -1;
    Unknown04 = 0;
    Unknown08 = 0;
    Unknown0C = 0;
    Unknown10 = 0;
    Unknown14 = 0;
    Unknown00 = 0;
}
#endif

INCLUDE_ASM("online/dnasman", func_00256250__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_00256250() {}
#endif

INCLUDE_ASM("online/dnasman", func_00256258__16tUnknownDNASAuthi);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_00256258(int unknown)
{
    Unknown20 = unknown;
    Unknown14 = 0;
    Unknown1C = 0;
    Unknown00 = 1;
    Unknown04 = new ("ElfData", 0x4000100, 0) char[0x195000];
    Unknown18 = ASYNCFILE_loadat("OVERLAY.DAT", Unknown04, 0x195000);
}
#endif

INCLUDE_ASM("online/dnasman", func_002562D0__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_002562D0()
{
    Unknown1C = 0;
    MEM_fill(&Param, 0, sizeof(Param));
    Param.Unknown48 = Unknown0C;
    Param.Unknown4C = Unknown10;
    Param.Unknown6C = 0;
    Param.Unknown68 = 0;
    Param.Key = D_004A2ED8;
    Param.Unknown60 = sizeof(D_004A2ED8);
    strcpy(Param.Unknown74, NetConnMAC());
    strcpy(Param.Unknown84, "SLUS_20772");
    Param.Unknown94 = 0;
    Param.Unknown98 = Unknown20;
    Param.Unknown9C = 1;
    Unknown00 = 4;
    DirtyDnasStart(&Param);
}
#endif

INCLUDE_ASM("online/dnasman", func_002563A8__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_002563A8()
{
    if (Unknown0C) {
        delete[] Unknown0C;
        Unknown0C = 0;
    }
    if (Unknown04) {
        delete[] static_cast<char*>(Unknown04);
        Unknown04 = 0;
    }
}
#endif

INCLUDE_ASM("online/dnasman", func_002563F8__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_002563F8()
{
    switch (Unknown00) {
    case 0:
        break;
    case 1:
        func_00256460();
        break;
    case 2:
        func_00256510();
        break;
    case 3:
        break;
    case 4:
        func_002565E0();
        break;
    case 5:
        break;
    }
}
#endif

INCLUDE_ASM("online/dnasman", func_00256460__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_00256460()
{
    if (ASYNCFILE_getstatus(Unknown18) == 1) {
        Unknown08 = 0;
        ASYNCFILE_release(Unknown18, 0, &Unknown08);
        if (Unknown04 && Unknown08 > 0) {
            if (DirtyDnasInit(Unknown04, Unknown08) >= 0) {
                Unknown0C = new ("AuthData", 0x4000100, 0) unsigned char[0x10000];
                Unknown18 = ASYNCFILE_loadat("CONFIG.DAT", Unknown0C, 0x10000);
                Unknown00 = 2;
            }
        }
    }
}
#endif

INCLUDE_RODATA("online/dnasman", D_00480428);

INCLUDE_RODATA("online/dnasman", D_00480438);

INCLUDE_ASM("online/dnasman", func_00256510__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_00256510()
{
    if (ASYNCFILE_getstatus(Unknown18) == 1) {
        Unknown10 = 0;
        ASYNCFILE_release(Unknown18, 0, &Unknown10);
        if (Unknown0C && Unknown10 > 0) {
            Unknown00 = 3;
            char key[4];
            memcpy(key, D_004A2EE8, 4);
            int i;
            unsigned char* data;
            for (i = 0, data = Unknown0C; i < Unknown10; i++, data++) {
                *data ^= key[i % 4];
            }
        }
    }
}
#endif

INCLUDE_ASM("online/dnasman", func_002565E0__16tUnknownDNASAuth);
#ifdef SKIP_ASM
void tUnknownDNASAuth::func_002565E0()
{
    if (DirtyDnasUpdate(Unknown14) == 0) {
        MEM_fill(&Unknown0C4, 0, sizeof(Unknown0C4));
        int result = DirtyDnasStop(&Unknown0C4);
        Unknown450[0] = 0;
        Unknown650[0] = 0;
        Unknown850[0] = 0;
        USTR_copy(Unknown450, Unknown0C4.Unknown008);
        USTR_copy(Unknown650, Unknown0C4.Unknown048);
        USTR_copy(Unknown850, Unknown0C4.Unknown148);
        if (result == 0) {
            Unknown1C = 1;
        } else {
            Unknown1C = 0;
        }
        Unknown00 = 5;
    }
}
#endif
