#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CA028", func_003CA028);
#ifdef SKIP_ASM
typedef struct {
    int Unknown00;
    char Unknown04[8];
    int Unknown0C;
    char Unknown10[0x18];
    void (*Unknown28)();
} tUnknown003CA028Source;

typedef struct {
    void (*Unknown00)();
    void (*Unknown04)();
    char Unknown08[0x14];
    void* Unknown1C;
    int Unknown20;
    int Unknown24;
    int Unknown28;
} tUnknown003CA028;

void func_003C9F58();
void func_003C9FF8();
void func_003CA000();
int func_003CCEF0(int size);
void* func_003CCF40(int handle);
void func_003CCF60(void* object, int arg1, int size, int count);

void func_003CA028(tUnknown003CA028* object, tUnknown003CA028Source* source)
{
    object->Unknown00 = func_003C9F58;
    object->Unknown04 = func_003CA000;
    object->Unknown20 = source->Unknown00;
    object->Unknown24 = source->Unknown0C;
    object->Unknown28 = 0;
    object->Unknown1C = func_003CCF40(func_003CCEF0(0xA8));
    source->Unknown28 = func_003C9FF8;
    func_003CCF60(object->Unknown1C, object->Unknown20, object->Unknown24 * 4, object->Unknown24);
}
#endif
