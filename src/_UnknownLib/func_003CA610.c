#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA610", SFILTER_unpackxapfinit);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xC];
    int Unknown0C;
    char Unknown10[0xC];
    int Unknown1C;
    char Unknown20[4];
    int Unknown24;
} tUnknown003CA610Source;

typedef struct {
    void (*Unknown00)();
    void (*Unknown04)();
    char Unknown08[0x14];
    void* Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
    int Unknown30;
    int Unknown34;
    unsigned char Unknown38;
} tUnknown003CA610;

void SFILTER_unpackxapf();
void SFILTER_unpackxapfrestore();
int SNDDRV_getmastervoice(int id);
int SNDPKTPLAYI_voicetopackethandle(int id);
int SNDDRV_getsamplechan(int id);
int __nw__Q23Snd12CEAXABLKDecfUi(int size);
void* __Q23Snd12CEAXABLKDecf(int handle);

void SFILTER_unpackxapfinit(tUnknown003CA610* object, const tUnknown003CA610Source* source)
{
    object->Unknown00 = SFILTER_unpackxapf;
    object->Unknown04 = SFILTER_unpackxapfrestore;
    object->Unknown30 = SNDPKTPLAYI_voicetopackethandle(SNDDRV_getmastervoice(source->Unknown1C));
    object->Unknown38 = SNDDRV_getsamplechan(source->Unknown1C);
    object->Unknown2C = source->Unknown24;
    object->Unknown20 = 0;
    object->Unknown24 = source->Unknown0C;
    object->Unknown28 = 0;
    object->Unknown34 = 0;
    object->Unknown1C = __Q23Snd12CEAXABLKDecf(__nw__Q23Snd12CEAXABLKDecfUi(0xA8));
}
#endif
