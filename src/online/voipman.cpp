#include "common.h"
#include "bx/memman.h"
#include "network/gamecomm.h"
#include "online/voipman.h"

INCLUDE_ASM("online/voipman", createVoipMan__Fv);
#ifdef SKIP_ASM
void createVoipMan()
{
    D_004A33F4 = new ("cVoipMan", 0x20000000, 0) cVoipMan;
}
#endif

INCLUDE_ASM("online/voipman", destroyVoipMan__Fv);
#ifdef SKIP_ASM
void destroyVoipMan()
{
    if (D_004A33F4) {
        delete D_004A33F4;
        D_004A33F4 = 0;
    }
}
#endif

INCLUDE_ASM("online/voipman", __8cVoipMan);
#ifdef SKIP_ASM
cVoipMan::cVoipMan()
{
    Unknown0 = 0;
    Unknown4 = 0;
}
#endif

INCLUDE_ASM("online/voipman", _$_8cVoipMan);
#ifdef SKIP_ASM
cVoipMan::~cVoipMan()
{
    voipStop(this);
}
#endif

INCLUDE_RODATA("online/voipman", D_004810A0);

