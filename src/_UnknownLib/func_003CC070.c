#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC070", func_003CC070);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[2];
    unsigned char Unknown02;
    char Unknown03[0x35];
    unsigned char* Unknown38; // the effect records, ended by type 0
    unsigned char* Unknown3C; // the connection records
} tUnknown005175C0;

typedef struct {
    char Unknown00[5];
    unsigned char Unknown05;
} tUnknown00515B40;

typedef struct {
    char Unknown00[0x1800];
    int Unknown1800;
} tUnknown00515D80;

extern tUnknown005175C0 D_005175C0;
extern unsigned char* D_005175F8[]; // D_005175C0.Unknown38
extern unsigned char* D_005175FC[]; // D_005175C0.Unknown3C
extern tUnknown005175C0* D_00515D40[];
extern void** D_00515D44[];
extern void** D_00515D48[];
extern unsigned char* D_00515D4C[];
extern unsigned char* D_00515D50[];
extern int D_00515D58[];
extern tUnknown00515B40 D_00515B40[];
extern tUnknown00515D80 D_00515D80;
extern int D_00517600[]; // the number of effect records
extern int D_0044E848[]; // each effect type's size
extern int D_0044E870[]; // each effect type's record size

void* SNDMEMI_allocz__Fi(int size);
int SNDI_getb__FPvi(void* data, int size);
void* memset(void* dest, int value, int size);
int func_003CBC20(int first, int second, int third);
int func_003C90C0(void* source, void* target, int output, int input);
void func_003CF7B0(void* effect);
void func_003CF2C0(void* effect);
void func_003CF6F8(void* effect);
void func_003CA870(void* effect);
void func_003CA8A0(void* effect, int* values);
void func_003CEE88(void* effect);
void func_003CEED0(void* effect, int* values);
void func_003CA990(void* effect);
void func_003CA9D8(void* effect, int* values);
void func_003CEFB0(void* effect);
void func_003CEFF8(void* effect, int* values);
void func_003CF498(void* effect);
void func_003CF4D0(void* effect, int* values);
void func_003CF128(void* effect);
void func_003CF158(void* effect, int* values);
void func_003CF998(void* effect);
void func_003CF9D8(void* effect, int* values);

// Builds the effects of the current patch from its records, then connects them (no source names).
void func_003CC070(int rate)
{
    int i;
    int count;
    int last;
    unsigned char* record;
    D_00515D40[0] = &D_005175C0;
    D_00515D48[0] = (void**)SNDMEMI_allocz__Fi(0x1C);
    memset(D_00515D48[0], 0, 0x1C);
    last = D_00515D58[0] - 1;
    D_00515D4C[0] = D_005175F8[0];
    D_00515D50[0] = D_005175FC[0];
    {
        void*** effects = D_00515D44;
        count = SNDI_getb__FPvi((char*)D_00515D40[0] + (last * 4 + 8), 4);
        *effects = (void**)SNDMEMI_allocz__Fi(count * 4);
    }
    record = D_00515D4C[0];
    for (i = 0; i < count; i++) {
        int values[4];
        D_00515D44[0][i] = SNDMEMI_allocz__Fi(D_0044E848[record[0]]);
        memset(D_00515D44[0][i], 0, D_0044E848[record[0]]);
        memset(values, 0, sizeof(values));
        switch (record[0]) {
        case 0:
            func_003CF7B0(D_00515D44[0][i]);
            break;
        case 1: {
            void* effect = D_00515D44[0][i];
            values[0] = SNDI_getb__FPvi(record + 4, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb__FPvi(record + 6, 2);
            func_003CA870(effect);
            func_003CA8A0(effect, values);
            break;
        }
        case 2: {
            void* effect = D_00515D44[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2) << 8;
            values[1] = rate << 8;
            func_003CEE88(effect);
            func_003CEED0(effect, values);
            break;
        }
        case 3: {
            void* effect = D_00515D44[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2) << 8;
            values[1] = rate << 8;
            func_003CA990(effect);
            func_003CA9D8(effect, values);
            break;
        }
        case 4: {
            void* effect = D_00515D44[0][i];
            values[0] = SNDI_getb__FPvi(record + 4, 2) << 8;
            values[1] = SNDI_getb__FPvi(record + 6, 2) << 8;
            values[2] = rate << 8;
            func_003CEFB0(effect);
            func_003CEFF8(effect, values);
            break;
        }
        case 5: {
            void* effect = D_00515D44[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb__FPvi(record + 4, 2) << 8;
            values[3] = SNDI_getb__FPvi(record + 6, 2);
            func_003CF498(effect);
            func_003CF4D0(effect, values);
            break;
        }
        case 6: {
            void* effect = D_00515D44[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2);
            func_003CF128(effect);
            func_003CF158(effect, values);
            break;
        }
        case 7: {
            void* effect = D_00515D44[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2);
            values[1] = rate << 8;
            values[2] = SNDI_getb__FPvi(record + 4, 2) << 8;
            func_003CF998(effect);
            func_003CF9D8(effect, values);
            break;
        }
        case 8:
            func_003CF2C0(D_00515D44[0][i]);
            break;
        case 9:
            func_003CF6F8(D_00515D44[0][i]);
            break;
        }
        if (record[1]) {
            if (record[0] == 9 && D_00515D40[0]->Unknown02 > 10) {
                unsigned char channels = record[1];
                D_00515D48[0][func_003CBC20(D_00515D58[0], D_00515B40[0].Unknown05, channels & 0xF)] = D_00515D44[0][i];
                D_00515D48[0][func_003CBC20(D_00515D58[0], D_00515B40[0].Unknown05, channels >> 4)] = D_00515D44[0][i];
            } else {
                D_00515D48[0][func_003CBC20(D_00515D58[0], D_00515B40[0].Unknown05, record[1])] = D_00515D44[0][i];
            }
        }
        record += D_0044E870[record[0]];
    }
    {
        unsigned char* link = D_00515D50[0];
        for (i = 0; i < SNDI_getb__FPvi((char*)D_00515D40[0] + (last * 4 + 0x20), 4); i++) {
            func_003C90C0(D_00515D44[0][SNDI_getb__FPvi(link, 4)], D_00515D44[0][SNDI_getb__FPvi(link + 4, 4)], link[8],
                          link[9]);
            link += 0xC;
        }
    }
    D_00515D80.Unknown1800 = 3000;
    memset(&D_00515D80, 0, 0x800);
    D_00517600[0] = 0;
    record = D_00515D4C[0];
    while (record[0]) {
        record += D_0044E870[record[0]];
        D_00517600[0]++;
    }
}
#endif
