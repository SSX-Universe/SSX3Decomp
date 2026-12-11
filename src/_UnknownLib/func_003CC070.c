#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC070", SNDMIXI_buildfx);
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

extern tUnknown005175C0 sndfxheader;
extern unsigned char* sndfxbufa[]; // sndfxheader.Unknown38
extern unsigned char* sndfxbufb[]; // sndfxheader.Unknown3C
extern tUnknown005175C0* sndfxdesc[];
extern void** sndfxnodes[];
extern void** sndfxoutputs[];
extern unsigned char* sndfxwork[];
extern unsigned char* sndfxtables[];
extern int sndfxlayout[];
extern tUnknown00515B40 sndmix[];
extern tUnknown00515D80 sndfxsend;
extern int sndfxnumrecords[]; // the number of effect records
extern int sndfxtypesize[]; // each effect type's size
extern int sndfxrecordsize[]; // each effect type's record size

void* SNDMEMI_allocz__Fi(int size);
int SNDI_getb__FPvi(void* data, int size);
void* memset(void* dest, int value, int size);
int SNDI_channelmap(int first, int second, int third);
int SFILTER_connect(void* source, void* target, int output, int input);
void SFILTER_nodeinit(void* effect);
void SFILTER_mixerinit(void* effect);
void SFILTER_splitterinit(void* effect);
int SFILTER_createLPFRC__FP10LPFRCSTATE(void* effect);
void SFILTER_modifyLPFRC__FP10LPFRCSTATEPi(void* effect, int* values);
void SFILTER_createLPFFIR8(void* effect);
void SFILTER_modifyLPFFIR8(void* effect, int* values);
void SFILTER_createHPFFIR8(void* effect);
void SFILTER_modifyHPFFIR8(void* effect, int* values);
void SFILTER_createBPFFIR8(void* effect);
void SFILTER_modifyBPFFIR8(void* effect, int* values);
void SFILTER_twopoleinit(void* effect);
void SFILTER_twopoleset(void* effect, int* values);
void SFILTER_amplfinit(void* effect);
void SFILTER_amplfsetgain(void* effect, int* values);
void SFILTER_echoinit(void* effect);
void SFILTER_echoset(void* effect, int* values);

// Builds the effects of the current patch from its records, then connects them (no source names).
void SNDMIXI_buildfx(int rate)
{
    int i;
    int count;
    int last;
    unsigned char* record;
    sndfxdesc[0] = &sndfxheader;
    sndfxoutputs[0] = (void**)SNDMEMI_allocz__Fi(0x1C);
    memset(sndfxoutputs[0], 0, 0x1C);
    last = sndfxlayout[0] - 1;
    sndfxwork[0] = sndfxbufa[0];
    sndfxtables[0] = sndfxbufb[0];
    {
        void*** effects = sndfxnodes;
        count = SNDI_getb__FPvi((char*)sndfxdesc[0] + (last * 4 + 8), 4);
        *effects = (void**)SNDMEMI_allocz__Fi(count * 4);
    }
    record = sndfxwork[0];
    for (i = 0; i < count; i++) {
        int values[4];
        sndfxnodes[0][i] = SNDMEMI_allocz__Fi(sndfxtypesize[record[0]]);
        memset(sndfxnodes[0][i], 0, sndfxtypesize[record[0]]);
        memset(values, 0, sizeof(values));
        switch (record[0]) {
        case 0:
            SFILTER_nodeinit(sndfxnodes[0][i]);
            break;
        case 1: {
            void* effect = sndfxnodes[0][i];
            values[0] = SNDI_getb__FPvi(record + 4, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb__FPvi(record + 6, 2);
            SFILTER_createLPFRC__FP10LPFRCSTATE(effect);
            SFILTER_modifyLPFRC__FP10LPFRCSTATEPi(effect, values);
            break;
        }
        case 2: {
            void* effect = sndfxnodes[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2) << 8;
            values[1] = rate << 8;
            SFILTER_createLPFFIR8(effect);
            SFILTER_modifyLPFFIR8(effect, values);
            break;
        }
        case 3: {
            void* effect = sndfxnodes[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2) << 8;
            values[1] = rate << 8;
            SFILTER_createHPFFIR8(effect);
            SFILTER_modifyHPFFIR8(effect, values);
            break;
        }
        case 4: {
            void* effect = sndfxnodes[0][i];
            values[0] = SNDI_getb__FPvi(record + 4, 2) << 8;
            values[1] = SNDI_getb__FPvi(record + 6, 2) << 8;
            values[2] = rate << 8;
            SFILTER_createBPFFIR8(effect);
            SFILTER_modifyBPFFIR8(effect, values);
            break;
        }
        case 5: {
            void* effect = sndfxnodes[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2) << 8;
            values[1] = rate << 8;
            values[2] = SNDI_getb__FPvi(record + 4, 2) << 8;
            values[3] = SNDI_getb__FPvi(record + 6, 2);
            SFILTER_twopoleinit(effect);
            SFILTER_twopoleset(effect, values);
            break;
        }
        case 6: {
            void* effect = sndfxnodes[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2);
            SFILTER_amplfinit(effect);
            SFILTER_amplfsetgain(effect, values);
            break;
        }
        case 7: {
            void* effect = sndfxnodes[0][i];
            values[0] = SNDI_getb__FPvi(record + 2, 2);
            values[1] = rate << 8;
            values[2] = SNDI_getb__FPvi(record + 4, 2) << 8;
            SFILTER_echoinit(effect);
            SFILTER_echoset(effect, values);
            break;
        }
        case 8:
            SFILTER_mixerinit(sndfxnodes[0][i]);
            break;
        case 9:
            SFILTER_splitterinit(sndfxnodes[0][i]);
            break;
        }
        if (record[1]) {
            if (record[0] == 9 && sndfxdesc[0]->Unknown02 > 10) {
                unsigned char channels = record[1];
                sndfxoutputs[0][SNDI_channelmap(sndfxlayout[0], sndmix[0].Unknown05, channels & 0xF)] = sndfxnodes[0][i];
                sndfxoutputs[0][SNDI_channelmap(sndfxlayout[0], sndmix[0].Unknown05, channels >> 4)] = sndfxnodes[0][i];
            } else {
                sndfxoutputs[0][SNDI_channelmap(sndfxlayout[0], sndmix[0].Unknown05, record[1])] = sndfxnodes[0][i];
            }
        }
        record += sndfxrecordsize[record[0]];
    }
    {
        unsigned char* link = sndfxtables[0];
        for (i = 0; i < SNDI_getb__FPvi((char*)sndfxdesc[0] + (last * 4 + 0x20), 4); i++) {
            SFILTER_connect(sndfxnodes[0][SNDI_getb__FPvi(link, 4)], sndfxnodes[0][SNDI_getb__FPvi(link + 4, 4)], link[8],
                          link[9]);
            link += 0xC;
        }
    }
    sndfxsend.Unknown1800 = 3000;
    memset(&sndfxsend, 0, 0x800);
    sndfxnumrecords[0] = 0;
    record = sndfxwork[0];
    while (record[0]) {
        record += sndfxrecordsize[record[0]];
        sndfxnumrecords[0]++;
    }
}
#endif
