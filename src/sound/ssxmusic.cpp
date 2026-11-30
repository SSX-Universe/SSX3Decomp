#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/musicsys.h"
#include "sound/bankmanager.h"
#include "sound/audiointerface.h"
#include "ai/rider.h"
#include "be/be.h"
#include "be/beintnewrace.h"

// Unnamed small data (gp+0x530 and gp+0x534).
extern int D_004A3620;
extern char* D_004A3624;

INCLUDE_ASM("sound/ssxmusic", func_0028CD48);

INCLUDE_ASM("sound/ssxmusic", func_0028CDF8);

INCLUDE_ASM("sound/ssxmusic", func_0028CF98__9cSSXAudioiiii);

INCLUDE_ASM("sound/ssxmusic", func_0028D488__9cSSXAudio);

INCLUDE_ASM("sound/ssxmusic", func_0028D5A0__9cSSXAudioi);
#ifdef SKIP_ASM
// Picks the song for the rider's kind and starts it unless it is already the current one.
void cSSXAudio::func_0028D5A0(int index)
{
    if (Unknown6284 != 0x17) {
        int current = GetMusicSys()->func_002B49E0();
        int kind = func_002A1E20(index);
        int song = 0x65;
        if (kind != 1) {
            song = kind == 2 ? 0x66 : 0x67;
        }
        if (song != current) {
            func_0028CF98(0, 0, kind, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028D630);

INCLUDE_ASM("sound/ssxmusic", func_0028D740__9cSSXAudioiP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::func_0028D740(int code, cRider* rider)
{
    if (Unknown6240 != code) {
        bool owner = false;
        if (Unknown62A0 != -1) {
            owner = rider->getAIIndex() == Unknown62A0;
        }
        if (owner) {
            if (Unknown623C == code) {
                Unknown6240 = code;
            } else {
                func_0028D7D8(rider);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028D7D8__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// Releases the rider the music follows (any rider without one) and ends its music code.
bool cSSXAudio::func_0028D7D8(cRider* rider)
{
    bool released = false;
    if (rider == 0) {
        Unknown62A0 = -1;
        released = true;
    } else if (Unknown62A0 != -1 && rider->getAIIndex() == Unknown62A0) {
        Unknown62A0 = -1;
        released = true;
    }
    if (released && Unknown623C) {
        GetMusicSys()->unknownSlot4(Unknown623C + 1);
        Unknown623C = 0;
        Unknown6240 = 0;
    }
    return released;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028D898__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_0028D898()
{
    return Unknown623C;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028D8A0);

INCLUDE_ASM("sound/ssxmusic", func_0028D960__9cSSXAudio);
#ifdef SKIP_ASM
bool cSSXAudio::func_0028D960()
{
    if (Unknown608C == 0 || Unknown608C == 1 || Unknown608C == 3) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028D988);

INCLUDE_ASM("sound/ssxmusic", func_0028DEF0__9cSSXAudioi);
#ifdef SKIP_ASM
// Sets the value at 0x629C; true when it changes.
bool cSSXAudio::func_0028DEF0(int value)
{
    int old = Unknown629C;
    Unknown629C = value;
    return old != value;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028DF08__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028DF08()
{
    Unknown629C = -1;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028DF18__9cSSXAudioi);

INCLUDE_ASM("sound/ssxmusic", func_0028E068__9cSSXAudio);
#ifdef SKIP_ASM
bool cSSXAudio::func_0028E068()
{
    return func_0028DF18(1) != 0;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028E088);

INCLUDE_ASM("sound/ssxmusic", func_0028E100);

INCLUDE_ASM("sound/ssxmusic", func_0028E510);

INCLUDE_ASM("sound/ssxmusic", func_0028E548);

INCLUDE_ASM("sound/ssxmusic", func_0028E888__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028E888()
{
    if (Unknown6254) {
        func_0028E8C0(0x13, 1);
        Unknown6254 = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028E8C0__9cSSXAudioii);

INCLUDE_ASM("sound/ssxmusic", func_0028EF90__9cSSXAudio);

INCLUDE_ASM("sound/ssxmusic", func_0028F000);

INCLUDE_ASM("sound/ssxmusic", func_0028F108);

INCLUDE_ASM("sound/ssxmusic", func_0028F140__9cSSXAudioi);
#ifdef SKIP_ASM
// Changes the music state and sends the music event for it.
void cSSXAudio::func_0028F140(int state)
{
    if (state != Unknown6290) {
        Unknown6290 = state;
        int event;
        switch (state) {
        case 0:
            event = GetMusicSys()->Unknown41C == -1 ? 0 : 9;
            break;
        case 1:
            event = 1;
            break;
        case 3:
            event = 3;
            break;
        case 4:
            event = 4;
            break;
        case 5:
            event = 5;
            break;
        case 6:
            event = 6;
            break;
        case 7:
            event = 7;
            break;
        case 8:
            event = 8;
            break;
        case 2:
        case 9:
            event = 2;
            break;
        default:
            event = -1;
            break;
        }
        if (event >= 0) {
            GetMusicSys()->unknownSlot4(event);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F200__9cSSXAudio);

INCLUDE_ASM("sound/ssxmusic", func_0028F2C0__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F2C0()
{
    if (Unknown6294) {
        GetMusicSys()->func_002B3AC0();
        Unknown6298 = 0;
    } else {
        if (Unknown6298) {
            GetMusicSys()->unknownSlot4(0x24);
        }
        Unknown6298 = 0;
    }
    Unknown6294 = 0;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F328__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F328(int value)
{
    GetMusicSys()->func_002B3B88(value);
    if (GetMusicSys()->func_002B49E0() == -1 && (value == 10 || value == 11 || value == 18)) {
        if (D_004A3620 == 1) {
            GetMusicSys()->unknownSlot3(8);
        }
        GetMusicSys()->Unknown418 = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F3C8__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::func_0028F3C8(int value)
{
    int result = GetMusicSys()->func_002B3BC0(value);
    if (GetMusicSys()->func_002B49E0() == -1 && (value == 10 || value == 11 || value == 18)) {
        if (D_004A3620 == 1) {
            GetMusicSys()->unknownSlot3(8);
        }
        GetMusicSys()->Unknown418 = 0;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F478);

INCLUDE_ASM("sound/ssxmusic", func_0028F520__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F520()
{
    if (func_0028D960()) {
        GetMusicSys()->func_002B3AC0();
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F558__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F558(int location)
{
    Unknown6284 = location;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race && race->getLocation()->locationID == Unknown6284) {
        func_0028EF90();
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F5B8__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F5B8()
{
    Unknown6088 = 0;
    if (!mAudioPaused && cAudioInterface::isInGame()) {
        if (!Unknown5818) {
            PauseSFX();
            Unknown6088 = 1;
        }
        func_00294F78(9);
        if (Unknown608C != 2) {
            cMusicSys* music = GetMusicSys();
            music->func_002B3D48(1.0f);
            func_0028F768();
            music->unknownSlot4(0);
            music->func_002B3C28(0x7F);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F678__9cSSXAudiob);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F678(bool restart)
{
    if (Unknown6088) {
        ResumeSFX();
        Unknown6088 = 0;
    }
    if (Unknown62A8 >= 0) {
        func_0028FA98(1.0f);
        if (restart && func_002A3F90()) {
            func_0028CF98(0, 0, -1, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F700__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F700()
{
    (*Unknown118)->BANK_SyncLoad(0xD, D_004A3624, 0);
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F730__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0028F730()
{
    func_0028FA98(0.0f);
    (*Unknown118)->BANK_UnLoad(0);
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028F768__9cSSXAudio);

INCLUDE_ASM("sound/ssxmusic", func_0028FA98__9cSSXAudiof);
#ifdef SKIP_ASM
// Stops the bank sound at 0x62A8, if one is playing.
void cSSXAudio::func_0028FA98(float fadeTime)
{
    if (Unknown62A8 >= 0) {
        (*Unknown118)->BANKMONITOR_StopHandle(Unknown62A8, fadeTime, MONITOR_BANK);
        Unknown62A8 = -1;
    }
}
#endif

INCLUDE_ASM("sound/ssxmusic", func_0028FAE0__9cSSXAudio);

