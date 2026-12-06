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
#ifdef SKIP_ASM
// Restores one career profile's working copy.
void func_0014FC40(int profile)
{
    for (int character = 0; character < 10; character++) {
        D_00530EC0[profile][character] = cBELibrary::profileLib[profile][character].UnknownBE6;
    }
}
#endif

INCLUDE_ASM("be/beintbagt", func_0014FD80__16cBEBAGTInterfaceiii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_0014FD80(int rider, int grab, int variant)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    D_00530EC0[profile][character].Slots[grab].UberVar[1] = variant;
    return 1;
}
#endif

INCLUDE_ASM("be/beintbagt", func_0014FE08__16cBEBAGTInterfaceiii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_0014FE08(int rider, int grab, int variant)
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    D_00530EC0[profile][character].Slots[grab].Unknown2 &= ~(1 << variant);
    return 1;
}
#endif

INCLUDE_ASM("be/beintbagt", chooseUberVar__C16cBEBAGTInterfaceiib);
#ifdef SKIP_ASM
int cBEBAGTInterface::chooseUberVar(int rider, int grab, bool secondUber) const
{
    if (D_0045AEB8[grab].NumUberVars == 0)
        return -1;
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    int result;
    if (secondUber)
        result = D_00530EC0[profile][character].Slots[grab].UberVar[1];
    else
        result = D_00530EC0[profile][character].Slots[grab].UberVar[0];
    return result;
}
#endif

INCLUDE_ASM("be/beintbagt", func_0014FF90__C16cBEBAGTInterfaceiiPi);
#ifdef SKIP_ASM
// 79.00%: retail computes the entry's address twice in other registers (docs/problematic_functions.md).
tUnknownUberVar* cBEBAGTInterface::func_0014FF90(int rider, int grab, int* count) const
{
    tUnknownUberVar* vars = D_0045AEB8[grab].UberVars;
    int num = D_0045AEB8[grab].NumUberVars;
    *count = num;
    return vars;
}
#endif

INCLUDE_ASM("be/beintbagt", func_0014FFB8__C16cBEBAGTInterfaceiii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_0014FFB8(int rider, int grab, int variant) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return (D_00530EC0[profile][character].Slots[grab].Unknown2 >> variant) & 1;
}
#endif

INCLUDE_ASM("be/beintbagt", func_00150048__C16cBEBAGTInterfaceiii);
#ifdef SKIP_ASM
int cBEBAGTInterface::func_00150048(int rider, int grab, int variant) const
{
    int profile = cBELibrary::getProfileIndex(rider);
    int character = cBELibrary::getCharacterID(rider);
    return (D_00530EC0[profile][character].Slots[grab].Unknown4 >> variant) & 1;
}
#endif

INCLUDE_ASM("be/beintbagt", getGrabAnim__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
tAIAnimID cBEBAGTInterface::getGrabAnim(int aiIndex, int grab) const
{
    return (tAIAnimID)D_0045AEB8[grab].Anim;
}
#endif

INCLUDE_ASM("be/beintbagt", getGrabCycleAnim__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::getGrabCycleAnim(int aiIndex, int grab) const
{
    return D_0045AEB8[grab].Unknown02;
}
#endif

INCLUDE_ASM("be/beintbagt", getGrabName__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::getGrabName(int aiIndex, int grab) const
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

INCLUDE_ASM("be/beintbagt", getTweakCycleAnim__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::getTweakCycleAnim(int aiIndex, int grab) const
{
    return D_0045AEB8[grab].Unknown08;
}
#endif

INCLUDE_ASM("be/beintbagt", getTweakName__C16cBEBAGTInterfaceii);
#ifdef SKIP_ASM
int cBEBAGTInterface::getTweakName(int aiIndex, int grab) const
{
    return D_0045AEB8[grab].Unknown0A;
}
#endif

INCLUDE_ASM("be/beintbagt", getUberAnim__C16cBEBAGTInterfaceiib);
#ifdef SKIP_ASM
tAIAnimID cBEBAGTInterface::getUberAnim(int rider, int grab, bool secondUber) const
{
    // Cheat characters have their own ubers.
    int cheat = cBELibrary::getCheatCharacterID(rider);
    if (cheat) {
        switch (cheat) {
        case 0x14:
            if (grab == 4)
                return static_cast<tAIAnimID>(0xA0);
            break;
        case 0x18:
            if (grab == 4)
                return static_cast<tAIAnimID>(0x9F);
            break;
        case 0x19:
            if (grab == 9)
                return static_cast<tAIAnimID>(0xA2);
            break;
        case 0x1C:
            if (grab == 4)
                return static_cast<tAIAnimID>(0xA1);
            break;
        }
    }
    int variant = chooseUberVar(rider, grab, secondUber);
    return variant >= 0 ? static_cast<tAIAnimID>(D_0045AEB8[grab].UberVars[variant].Anim) : static_cast<tAIAnimID>(0x1B6);
}
#endif

INCLUDE_ASM("be/beintbagt", getUberCycleAnim__C16cBEBAGTInterfaceiib);
#ifdef SKIP_ASM
tAIAnimID cBEBAGTInterface::getUberCycleAnim(int rider, int grab, bool secondUber) const
{
    // Cheat characters have their own ubers.
    int cheat = cBELibrary::getCheatCharacterID(rider);
    if (cheat) {
        switch (cheat) {
        case 0x14:
            if (grab == 4)
                return static_cast<tAIAnimID>(0xD2);
            break;
        case 0x18:
            if (grab == 4)
                return static_cast<tAIAnimID>(0xD1);
            break;
        case 0x19:
            if (grab == 9)
                return static_cast<tAIAnimID>(0xD4);
            break;
        case 0x1C:
            if (grab == 4)
                return static_cast<tAIAnimID>(0xD3);
            break;
        }
    }
    int variant = chooseUberVar(rider, grab, secondUber);
    return variant >= 0 ? static_cast<tAIAnimID>(D_0045AEB8[grab].UberVars[variant].CycleAnim) : static_cast<tAIAnimID>(0x1B6);
}
#endif

INCLUDE_ASM("be/beintbagt", getUberName__C16cBEBAGTInterfaceiib);
#ifdef SKIP_ASM
eTrickNameGrab cBEBAGTInterface::getUberName(int rider, int grab, bool secondUber) const
{
    // Cheat characters have their own ubers.
    int cheat = cBELibrary::getCheatCharacterID(rider);
    if (cheat) {
        switch (cheat) {
        case 0x14:
            if (grab == 4)
                return static_cast<eTrickNameGrab>(0x52);
            break;
        case 0x18:
            if (grab == 4)
                return static_cast<eTrickNameGrab>(0x51);
            break;
        case 0x19:
            if (grab == 9)
                return static_cast<eTrickNameGrab>(0x54);
            break;
        case 0x1C:
            if (grab == 4)
                return static_cast<eTrickNameGrab>(0x53);
            break;
        }
    }
    int variant = chooseUberVar(rider, grab, secondUber);
    return variant >= 0 ? static_cast<eTrickNameGrab>(D_0045AEB8[grab].UberVars[variant].Name) : static_cast<eTrickNameGrab>(0);
}
#endif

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

INCLUDE_ASM("be/beintbagt", func_00150558__FiP16tUnknownBAGTData);
#ifdef SKIP_ASM
// 86.94%: the switch matches; the slot loop differs (docs/problematic_functions.md).
// Sets up a character's default uber variant choices for the first 15 grab slots, then marks every variant
// of each slot available except the first two and the chosen second uber's.
void func_00150558(int character, tUnknownBAGTData* data)
{
    MEM_fill(data, 0, sizeof(tUnknownBAGTData::tSlot) * 15);
    switch (character) {
    case 0:
        data->Slots[0].UberVar[0] = 1;
        data->Slots[0].UberVar[1] = 3;
        data->Slots[1].UberVar[0] = 0;
        data->Slots[1].UberVar[1] = 2;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 2;
        data->Slots[3].UberVar[0] = 1;
        data->Slots[3].UberVar[1] = 2;
        data->Slots[4].UberVar[0] = 0;
        data->Slots[4].UberVar[1] = 7;
        data->Slots[9].UberVar[0] = 1;
        data->Slots[9].UberVar[1] = 3;
        break;
    case 1:
        data->Slots[0].UberVar[0] = 0;
        data->Slots[0].UberVar[1] = 2;
        data->Slots[1].UberVar[0] = 0;
        data->Slots[1].UberVar[1] = 2;
        data->Slots[2].UberVar[0] = 1;
        data->Slots[2].UberVar[1] = 3;
        data->Slots[3].UberVar[0] = 0;
        data->Slots[3].UberVar[1] = 3;
        data->Slots[4].UberVar[0] = 1;
        data->Slots[4].UberVar[1] = 2;
        data->Slots[9].UberVar[0] = 0;
        data->Slots[9].UberVar[1] = 9;
        break;
    case 2:
        data->Slots[0].UberVar[0] = 1;
        data->Slots[0].UberVar[1] = 3;
        data->Slots[1].UberVar[0] = 1;
        data->Slots[1].UberVar[1] = 3;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 2;
        data->Slots[3].UberVar[0] = 0;
        data->Slots[3].UberVar[1] = 2;
        data->Slots[4].UberVar[0] = 0;
        data->Slots[4].UberVar[1] = 8;
        data->Slots[9].UberVar[0] = 1;
        data->Slots[9].UberVar[1] = 3;
        break;
    case 3:
        data->Slots[0].UberVar[0] = 1;
        data->Slots[0].UberVar[1] = 2;
        data->Slots[1].UberVar[0] = 0;
        data->Slots[1].UberVar[1] = 3;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 3;
        data->Slots[3].UberVar[0] = 1;
        data->Slots[3].UberVar[1] = 2;
        data->Slots[4].UberVar[0] = 0;
        data->Slots[4].UberVar[1] = 2;
        data->Slots[9].UberVar[0] = 1;
        data->Slots[9].UberVar[1] = 6;
        break;
    case 4:
        data->Slots[0].UberVar[0] = 1;
        data->Slots[0].UberVar[1] = 3;
        data->Slots[1].UberVar[0] = 1;
        data->Slots[1].UberVar[1] = 2;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 2;
        data->Slots[3].UberVar[0] = 1;
        data->Slots[3].UberVar[1] = 2;
        data->Slots[4].UberVar[0] = 1;
        data->Slots[4].UberVar[1] = 10;
        data->Slots[9].UberVar[0] = 1;
        data->Slots[9].UberVar[1] = 3;
        break;
    case 5:
        data->Slots[0].UberVar[0] = 0;
        data->Slots[0].UberVar[1] = 2;
        data->Slots[1].UberVar[0] = 0;
        data->Slots[1].UberVar[1] = 3;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 2;
        data->Slots[3].UberVar[0] = 0;
        data->Slots[3].UberVar[1] = 2;
        data->Slots[4].UberVar[0] = 0;
        data->Slots[4].UberVar[1] = 3;
        data->Slots[9].UberVar[0] = 1;
        data->Slots[9].UberVar[1] = 7;
        break;
    case 6:
        data->Slots[0].UberVar[0] = 0;
        data->Slots[0].UberVar[1] = 2;
        data->Slots[1].UberVar[0] = 0;
        data->Slots[1].UberVar[1] = 2;
        data->Slots[2].UberVar[0] = 1;
        data->Slots[2].UberVar[1] = 3;
        data->Slots[3].UberVar[0] = 0;
        data->Slots[3].UberVar[1] = 3;
        data->Slots[4].UberVar[0] = 1;
        data->Slots[4].UberVar[1] = 2;
        data->Slots[9].UberVar[0] = 0;
        data->Slots[9].UberVar[1] = 8;
        break;
    case 7:
        data->Slots[0].UberVar[0] = 1;
        data->Slots[0].UberVar[1] = 3;
        data->Slots[1].UberVar[0] = 1;
        data->Slots[1].UberVar[1] = 2;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 2;
        data->Slots[3].UberVar[0] = 1;
        data->Slots[3].UberVar[1] = 3;
        data->Slots[4].UberVar[0] = 0;
        data->Slots[4].UberVar[1] = 9;
        data->Slots[9].UberVar[0] = 0;
        data->Slots[9].UberVar[1] = 2;
        break;
    case 8:
        data->Slots[0].UberVar[0] = 1;
        data->Slots[0].UberVar[1] = 3;
        data->Slots[1].UberVar[0] = 1;
        data->Slots[1].UberVar[1] = 2;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 3;
        data->Slots[3].UberVar[0] = 1;
        data->Slots[3].UberVar[1] = 2;
        data->Slots[4].UberVar[0] = 0;
        data->Slots[4].UberVar[1] = 3;
        data->Slots[9].UberVar[0] = 0;
        data->Slots[9].UberVar[1] = 10;
        break;
    default:
        data->Slots[0].UberVar[0] = 0;
        data->Slots[0].UberVar[1] = 2;
        data->Slots[1].UberVar[0] = 1;
        data->Slots[1].UberVar[1] = 3;
        data->Slots[2].UberVar[0] = 0;
        data->Slots[2].UberVar[1] = 3;
        data->Slots[3].UberVar[0] = 1;
        data->Slots[3].UberVar[1] = 3;
        data->Slots[4].UberVar[0] = 1;
        data->Slots[4].UberVar[1] = 6;
        data->Slots[9].UberVar[0] = 1;
        data->Slots[9].UberVar[1] = 2;
        break;
    }
    tUnknownBAGTData::tSlot* slots = data->Slots;
    for (int i = 0; i < 15; i++) {
        slots[i].Unknown4 = 0;
        slots[i].Unknown2 = 0;
        if (D_0045AEB8[i].NumUberVars != 0) {
            int u2 = slots[i].Unknown2;
            int u4 = slots[i].Unknown4;
            for (int j = 0; j < D_0045AEB8[i].NumUberVars; j++) {
                u2 |= 1 << j;
                u4 |= 1 << j;
            }
            slots[i].Unknown2 = u2;
            slots[i].Unknown4 = u4;
        }
        slots[i].Unknown2 &= ~((1 << slots[i].UberVar[1]) | 3);
        slots[i].Unknown4 &= ~3;
    }
}
#endif

