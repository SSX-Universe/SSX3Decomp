#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B05C0", func_003B05C0);
#ifdef SKIP_ASM
// The object at offset 0x14 of the RCMP object this reads (name unknown); its fifth virtual returns a float.
struct tUnknownRcmpSource {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual float Unknown4();
};

struct tUnknownRcmpHolder {
    char Unknown00[0x14];
    tUnknownRcmpSource* Unknown14;
};

// Asks the object at offset 0x14 for its float value, 0 when there is none.
extern "C" float func_003B05C0(tUnknownRcmpHolder* self)
{
    float result;
    if (self->Unknown14 != 0) {
        result = self->Unknown14->Unknown4();
    } else {
        result = 0.0f;
    }
    return result;
}
#endif
