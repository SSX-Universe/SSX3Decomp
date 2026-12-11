#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CB280", SFILTER_timestretchinit);
#ifdef SKIP_ASM
typedef struct {
    void* Unknown00; // SFILTER_timestretch
    int Unknown04;
    char Unknown08[0x14];
    unsigned char* Unknown1C;
    int Unknown20;
    float Unknown24;
    int Unknown28;
    int Unknown2C;
    int Unknown30;
    int Unknown34;
    int Unknown38;
    int Unknown3C;
} tUnknown003CB280;

void SFILTER_timestretch();
int SNDDRV_getmastervoice(int source);
int SNDPKTPLAYI_voicetopackethandle(int value);
int SNDI_getb__FPvi(void* data, int size);

// Sets up a reader over a data block: the header byte pair at +1 gives a size (doubled), the next four bytes
// a count.
int SFILTER_timestretchinit(tUnknown003CB280* self, unsigned char* data, int source)
{
    self->Unknown00 = SFILTER_timestretch;
    self->Unknown04 = 0;
    if (source >= 0) {
        self->Unknown20 = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(source));
    } else {
        self->Unknown20 = -1;
    }
    self->Unknown1C = data + 6;
    self->Unknown24 = 1.0f;
    self->Unknown28 = 0;
    self->Unknown2C = data[1] << 1;
    self->Unknown30 = SNDI_getb__FPvi(data + 2, 4);
    self->Unknown34 = 0;
    self->Unknown38 = 0;
    self->Unknown3C = 0;
    return 0;
}
#endif
