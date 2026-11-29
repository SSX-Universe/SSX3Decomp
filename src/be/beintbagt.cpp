#include "common.h"
#include "be/beintbagt.h"
#include "be/belibrary.h"
#include "bx/memman.h"

INCLUDE_ASM("be/beintbagt", getThis__16cBEBAGTInterface);
#ifdef SKIP_ASM
cBEBAGTInterface* cBEBAGTInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEBAGTInt", 0, 0) cBEBAGTInterface;
        instance->discard();
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintbagt", submit__16cBEBAGTInterface);
#ifdef SKIP_ASM
// The working copy of every career's trick table choices; the real name isn't known.
extern tUnknownBAGTData D_00530EC0[3][10];

// Writes the working copy back into the profiles.
void cBEBAGTInterface::submit()
{
    for (int profile = 0; profile < 3; profile++) {
        for (int character = 0; character < 10; character++) {
            cBELibrary::profileLib[profile][character].UnknownBE6 = D_00530EC0[profile][character];
        }
    }
}
#endif

INCLUDE_ASM("be/beintbagt", discard__16cBEBAGTInterface);
#ifdef SKIP_ASM
// Restores the working copy from the profiles.
void cBEBAGTInterface::discard()
{
    for (int profile = 0; profile < 3; profile++) {
        for (int character = 0; character < 10; character++) {
            D_00530EC0[profile][character] = cBELibrary::profileLib[profile][character].UnknownBE6;
        }
    }
}
#endif

INCLUDE_ASM("be/beintbagt", func_0014FC40__Fi);

INCLUDE_ASM("be/beintbagt", func_0014FD80);

INCLUDE_ASM("be/beintbagt", func_0014FE08);

INCLUDE_ASM("be/beintbagt", func_0014FEA8);

INCLUDE_ASM("be/beintbagt", func_0014FF90);

INCLUDE_ASM("be/beintbagt", func_0014FFB8);

INCLUDE_ASM("be/beintbagt", func_00150048);

INCLUDE_ASM("be/beintbagt", getGrabAnim__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
tAIAnimID cBEBAGTInterface::getGrabAnim(int aiIndex, int grab) const
{
    return (tAIAnimID)D_0045AEB8[grab].Anim;
}
#endif

INCLUDE_ASM("be/beintbagt", func_001500F8__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_001500F8(int aiIndex, int grab) const
{
    return D_0045AEB8[grab].Unknown02;
}
#endif

INCLUDE_ASM("be/beintbagt", func_00150118__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_00150118(int aiIndex, int grab) const
{
    return D_0045AEB8[grab].Unknown04;
}
#endif

INCLUDE_ASM("be/beintbagt", getTweakAnim__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
tAIAnimID cBEBAGTInterface::getTweakAnim(int aiIndex, int grab) const
{
    return static_cast<tAIAnimID>(D_0045AEB8[grab].TweakAnim);
}
#endif

INCLUDE_ASM("be/beintbagt", func_00150158__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_00150158(int aiIndex, int grab) const
{
    return D_0045AEB8[grab].Unknown08;
}
#endif

INCLUDE_ASM("be/beintbagt", func_00150178__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_00150178(int aiIndex, int grab) const
{
    return D_0045AEB8[grab].Unknown0A;
}
#endif

INCLUDE_ASM("be/beintbagt", getUberAnim__C16cBEBAGTInterfaceiib);

INCLUDE_ASM("be/beintbagt", func_001502C8);

INCLUDE_ASM("be/beintbagt", func_001503F8);

INCLUDE_ASM("be/beintbagt", getGrabPoints__C16cBEBAGTInterface14eTrickNameGrab);
#ifdef SKIP_ASM
int cBEBAGTInterface::getGrabPoints(eTrickNameGrab grab) const
{
    return cBELibrary::grabPointsDB[grab].pointsPerGrab;
}
#endif

INCLUDE_ASM("be/beintbagt", getGrabPointsPerSec__C16cBEBAGTInterface14eTrickNameGrab);
#ifdef SKIP_ASM
int cBEBAGTInterface::getGrabPointsPerSec(eTrickNameGrab grab) const
{
    return cBELibrary::grabPointsDB[grab].pointsPerSec;
}
#endif

INCLUDE_ASM("be/beintbagt", func_00150558);

