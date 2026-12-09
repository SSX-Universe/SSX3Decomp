#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B6670", SNDBANK_patchinfo);
#ifdef SKIP_ASM
/* include/snd.h is C++ only, so what this function uses is declared here (names from the PSP build; the callees
   with C++ names use their compiler names). */
typedef struct {
    unsigned short samplerate;
    unsigned char channels;
    unsigned char samplerep;
} SNDSAMPLEFORMAT;

typedef struct {
    char Unknown00[0x18];
    void* ptsdata[6];
    int tsdatasize[6];
} SNDSAMPLEATTR;

typedef struct SNDSAMPLEDESC SNDSAMPLEDESC;

typedef struct {
    void* phdr; /* the bank's header */
    char Unknown04[0xC];
} tUnknownBankEntry;

typedef struct {
    char Unknown000[0x1F4];
    tUnknownBankEntry* banklist; /* indexed by bank handle */
} tUnknownSndGlobals;

extern tUnknownSndGlobals sndgs;

int SNDBANKI_valid(int bank);
void* SNDBANKI_getppatch__FP8BANKVER5i(void* header, int patch);
void SNDI_patchtohdr__FPvP11TAGGEDPATCHP15SNDSAMPLEFORMATP13SNDSAMPLEATTRP13SNDSAMPLEDESCPUc(void* bank, void* patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attributes, SNDSAMPLEDESC* description, unsigned char* flags);
void SNDSYS_entercritical(void);
void SNDSYS_leavecritical(void);
void SNDMEMI_free__FPv(void* ptr);

/* Reads a bank patch's sample format, attributes and description, then drops the attribute's timbre and user data
   copies that the read made. 0 on success, -8 when the bank or patch isn't valid. */
int SNDBANK_patchinfo(int bank, int patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attributes, SNDSAMPLEDESC* description)
{
    void* ppatch;
    int i;

    if (SNDBANKI_valid(bank) < 0) {
        return -8;
    }
    ppatch = SNDBANKI_getppatch__FP8BANKVER5i(sndgs.banklist[bank].phdr, patch);
    if (ppatch == 0) {
        return -8;
    }
    SNDSYS_entercritical();
    SNDI_patchtohdr__FPvP11TAGGEDPATCHP15SNDSAMPLEFORMATP13SNDSAMPLEATTRP13SNDSAMPLEDESCPUc(sndgs.banklist[bank].phdr, ppatch, format, attributes, description, 0);
    for (i = 0; i < format->channels; i++) {
        if (attributes->ptsdata[i] != 0) {
            SNDMEMI_free__FPv(attributes->ptsdata[i]);
            attributes->ptsdata[i] = 0;
            attributes->tsdatasize[i] = 0;
        }
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
