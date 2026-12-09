#include "common.h"


INCLUDE_ASM("_UnknownLib/func_003C8E28", func_003C8E28);
#ifdef SKIP_ASM
// A filter descriptor (name unknown; the PSP's SNDFILTERDEF).
typedef struct {
    int Unknown00;            // passed to the init function
    int Unknown04;            // the size of the filter state
    unsigned short Unknown08; // the priority
    short Unknown0A;
    int (*Unknown0C)(void* state, int param, int channel); // init
    void* Unknown10;          // process
    void* Unknown14;          // release
} tUnknownFilterDef;

// The state the filter's node keeps (the PSP's SFILTERNODE).
typedef struct {
    void* Unknown00;
    void* Unknown04;
    char Unknown08[0x10];
    unsigned short Unknown18;
    char Unknown1A;
} tUnknownFilterNode;

extern char* D_00515D1C; // the mixer's voices, 0x60 bytes each
void func_003C8F48(void* head, tUnknownFilterNode* node);
void* SNDMEMI_allocz__Fi(int size); // SNDMEMI_allocz, a C++ function of the sound library

// Builds a custom filter for a mixer voice from a descriptor and links it into the voice's chain (MIX_filteradd in
// DevvyDont's decomp; name kept func_).
void func_003C8E28(int voice, int channel, tUnknownFilterDef* desc)
{
    char* voiceState = D_00515D1C + voice * 0x60;
    tUnknownFilterNode* node = SNDMEMI_allocz__Fi(desc->Unknown04);
    desc->Unknown0C(node, desc->Unknown00, channel);
    node->Unknown18 = desc->Unknown08;
    node->Unknown00 = desc->Unknown10;
    node->Unknown04 = desc->Unknown14;
    node->Unknown1A = 0;
    func_003C8F48(voiceState + 0x40, node);
}
#endif
