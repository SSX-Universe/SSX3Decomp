#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9D28", func_003C9D28);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x18];
    unsigned char Unknown18;
    char Unknown19[3];
    int Unknown1C;
} tUnknown003C9D28Source;

typedef struct {
    void (*Unknown00)();
    char Unknown04[0x18];
    int Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
    int Unknown2C;
    unsigned char Unknown30;
    unsigned char Unknown31;
} tUnknown003C9D28;

void func_003C9C08();
int func_003CE0E0(int id);
int SNDPKTPLAYI_voicetopackethandle(int id);
int func_003CE118(int id);

void func_003C9D28(tUnknown003C9D28* object, const tUnknown003C9D28Source* source)
{
    object->Unknown00 = func_003C9C08;
    object->Unknown28 = SNDPKTPLAYI_voicetopackethandle(func_003CE0E0(source->Unknown1C));
    object->Unknown31 = func_003CE118(source->Unknown1C);
    object->Unknown20 = -1;
    object->Unknown1C = 0;
    object->Unknown24 = 0;
    object->Unknown30 = source->Unknown18;
    object->Unknown2C = 0;
}
#endif
