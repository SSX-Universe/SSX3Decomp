#include "common.h"

void voipStartSession(void*);
void voipStopSession(void*);

INCLUDE_ASM("_Unknown/func_00266ED0", func_00266ED0);
#ifdef SKIP_ASM
// Picks between two helpers on the word at +4 of its argument (unnamed; no caller found in C).
extern "C" void func_00266ED0(void* obj)
{
    if (static_cast<int*>(obj)[1] != 0)
        voipStopSession(obj);
    else
        voipStartSession(obj);
}
#endif
