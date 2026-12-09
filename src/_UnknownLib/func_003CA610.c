#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA610", func_003CA610);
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

void func_003CA460();
void func_003CA5E8();
int func_003CE0E0(int id);
int SNDPKTPLAYI_voicetopackethandle(int id);
int func_003CE118(int id);
int func_003CCEF0(int size);
void* func_003CCF40(int handle);

void func_003CA610(tUnknown003CA610* object, const tUnknown003CA610Source* source)
{
    object->Unknown00 = func_003CA460;
    object->Unknown04 = func_003CA5E8;
    object->Unknown30 = SNDPKTPLAYI_voicetopackethandle(func_003CE0E0(source->Unknown1C));
    object->Unknown38 = func_003CE118(source->Unknown1C);
    object->Unknown2C = source->Unknown24;
    object->Unknown20 = 0;
    object->Unknown24 = source->Unknown0C;
    object->Unknown28 = 0;
    object->Unknown34 = 0;
    object->Unknown1C = func_003CCF40(func_003CCEF0(0xA8));
}
#endif
