#include "common.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "sound/bankmanager.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("sound/ssxSpeech", func_0029F0A0__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_0029F0A0()
{
    if (GetCurrSetVolume(keVolumeControl_Character) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_0029F0D8__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_0029F0D8()
{
    if (ReplayMode() || GetCurrSetVolume(keVolumeControl_DJ) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_0029F128__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_0029F128()
{
    if (GetCurrSetVolume(keVolumeControl_PA) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_0029F160__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_0029F160()
{
    if (GetCurrSetVolume(keVolumeControl_ArcadeSpeech) == 0.0f) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_0029F198);

INCLUDE_ASM("sound/ssxSpeech", func_0029F2B0__Fii);
#ifdef SKIP_ASM
int func_0029F2B0(int identity, int flag)
{
    if (flag == 0) {
        switch (identity) {
        case 6:
            return 0x1;
        case 3:
            return 0x2;
        case 0:
            return 0x4;
        case 8:
            return 0x8;
        case 1:
            return 0x10;
        case 4:
            return 0x20;
        case 9:
            return 0x80;
        case 7:
            return 0x40;
        case 5:
            return 0x100;
        case 2:
            return 0x200;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_0029F330);

INCLUDE_ASM("sound/ssxSpeech", func_0029F378);

INCLUDE_RODATA("sound/ssxSpeech", D_00482E88);

INCLUDE_RODATA("sound/ssxSpeech", D_00482E98);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EA8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EB8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EC8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482ED8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EE8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482EF8);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F08);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F18);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F28);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F38);

INCLUDE_RODATA("sound/ssxSpeech", D_00482F48);

INCLUDE_ASM("sound/ssxSpeech", func_0029F3F8);

INCLUDE_ASM("sound/ssxSpeech", func_0029F5E0__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_0029F5E0()
{
    (*Unknown118)->BANK_UnLoad(0xE);
    (*Unknown118)->BANK_UnLoad(0xF);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_0029F620);

INCLUDE_ASM("sound/ssxSpeech", func_0029F660);

INCLUDE_ASM("sound/ssxSpeech", func_0029FCC8);

INCLUDE_ASM("sound/ssxSpeech", func_0029FF80__9cSSXAudioP6cRideri);

INCLUDE_ASM("sound/ssxSpeech", func_002A02D8__9cSSXAudioP6cRider);

INCLUDE_ASM("sound/ssxSpeech", func_002A0560);

INCLUDE_ASM("sound/ssxSpeech", func_002A0A30__9cSSXAudioP6cRiderT1ii);

INCLUDE_ASM("sound/ssxSpeech", func_002A0E70);

INCLUDE_ASM("sound/ssxSpeech", func_002A1028);

INCLUDE_ASM("sound/ssxSpeech", func_002A10C0__9cSSXAudioi);

INCLUDE_ASM("sound/ssxSpeech", func_002A1138__9cSSXAudioii);

INCLUDE_ASM("sound/ssxSpeech", func_002A1280__9cSSXAudioii);

INCLUDE_ASM("sound/ssxSpeech", func_002A1388);

INCLUDE_ASM("sound/ssxSpeech", func_002A1400__9cSSXAudioP6cRider);

INCLUDE_ASM("sound/ssxSpeech", func_002A1560);

INCLUDE_ASM("sound/ssxSpeech", func_002A16B0);

INCLUDE_ASM("sound/ssxSpeech", func_002A1778);

INCLUDE_ASM("sound/ssxSpeech", func_002A1820);

INCLUDE_ASM("sound/ssxSpeech", func_002A19D8);

INCLUDE_ASM("sound/ssxSpeech", func_002A1B58__9cSSXAudioiP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1B58(int event, cRider* rider)
{
    switch (event) {
    case 2:
        func_002A1400(rider);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A1B88__9cSSXAudioiii);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1B88(int event, int arg1, int arg2)
{
    if (event == 0) {
        func_002A1138(arg1, arg2);
        return 1;
    } else if (event == 1) {
        func_002A1280(arg1, arg2);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A1BD0__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1BD0()
{
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A1BD8);

INCLUDE_ASM("sound/ssxSpeech", func_002A1D48);

INCLUDE_ASM("sound/ssxSpeech", func_002A1DA0__9cSSXAudioii);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1DA0(int identity, int flag)
{
    if (flag == 0) {
        switch (identity) {
        case 6:
            return 0x1;
        case 3:
            return 0x2;
        case 0:
            return 0x4;
        case 8:
            return 0x8;
        case 1:
            return 0x10;
        case 4:
            return 0x20;
        case 9:
            return 0x40;
        case 7:
            return 0x80;
        case 5:
            return 0x100;
        case 2:
            return 0x200;
        }
    }
    return 0x1000;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A1E20__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1E20(int index)
{
    switch (index) {
    case 0:
    case 1:
    case 5:
    case 8:
    case 11:
    case 14:
    case 17:
    case 18:
        return 1;
    case 2:
    case 3:
    case 6:
    case 9:
    case 12:
    case 15:
    case 19:
    case 20:
        return 2;
    case 4:
    case 7:
    case 10:
    case 13:
    case 16:
    case 21:
        return 4;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A1E68);

INCLUDE_ASM("sound/ssxSpeech", func_002A1FA0);

INCLUDE_ASM("sound/ssxSpeech", func_002A2018);

INCLUDE_ASM("sound/ssxSpeech", func_002A20D0);

INCLUDE_ASM("sound/ssxSpeech", func_002A2188);

INCLUDE_ASM("sound/ssxSpeech", func_002A2260);

INCLUDE_ASM("sound/ssxSpeech", func_002A2318);

INCLUDE_ASM("sound/ssxSpeech", func_002A23D0);

INCLUDE_ASM("sound/ssxSpeech", func_002A24B0);

INCLUDE_ASM("sound/ssxSpeech", func_002A2568);

INCLUDE_ASM("sound/ssxSpeech", func_002A2638);

INCLUDE_ASM("sound/ssxSpeech", func_002A26F0);

INCLUDE_ASM("sound/ssxSpeech", func_002A27D8);

INCLUDE_ASM("sound/ssxSpeech", func_002A2860);

INCLUDE_ASM("sound/ssxSpeech", func_002A2938);

INCLUDE_ASM("sound/ssxSpeech", func_002A2A10);

INCLUDE_ASM("sound/ssxSpeech", func_002A2AD0);

INCLUDE_ASM("sound/ssxSpeech", func_002A2B88);

INCLUDE_ASM("sound/ssxSpeech", func_002A2C30);

INCLUDE_ASM("sound/ssxSpeech", func_002A2CF0);

INCLUDE_ASM("sound/ssxSpeech", func_002A2DA0);

INCLUDE_ASM("sound/ssxSpeech", func_002A2E50);

INCLUDE_ASM("sound/ssxSpeech", func_002A3170);

INCLUDE_ASM("sound/ssxSpeech", func_002A31C0);

INCLUDE_ASM("sound/ssxSpeech", func_002A32B0);

INCLUDE_ASM("sound/ssxSpeech", func_002A3358);

INCLUDE_ASM("sound/ssxSpeech", func_002A3400);

INCLUDE_ASM("sound/ssxSpeech", func_002A34D0__9cSSXAudioP6cRiderbi);

INCLUDE_ASM("sound/ssxSpeech", func_002A3708);

INCLUDE_ASM("sound/ssxSpeech", func_002A3860);

INCLUDE_ASM("sound/ssxSpeech", func_002A39E0__9cSSXAudio);

INCLUDE_ASM("sound/ssxSpeech", func_002A3AA0);

INCLUDE_ASM("sound/ssxSpeech", func_002A3B18);

INCLUDE_ASM("sound/ssxSpeech", func_002A3C00__9cSSXAudioP6cRideri);

INCLUDE_ASM("sound/ssxSpeech", func_002A3CE8__9cSSXAudioP6cRideri);

INCLUDE_ASM("sound/ssxSpeech", func_002A3DE0__9cSSXAudioP6cRideri);

INCLUDE_ASM("sound/ssxSpeech", func_002A3EB8);

INCLUDE_ASM("sound/ssxSpeech", func_002A3F90__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A3F90()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    return func_002A3FD8(newRace->getLocation()->locationID);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3FD8__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::func_002A3FD8(int location)
{
    return location >= 17 && location <= 21;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3FE8__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A3FE8()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    return func_002A4030(newRace->getLocation()->locationID);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4030__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::func_002A4030(int location)
{
    return location >= 14 && location <= 16;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4040__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4040()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    return cBENewRaceInterface::newRace.cGameMode == kGAMEMODE_HALFPIPE;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4078__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4078()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (func_002A40E0(newRace->getLocation()->locationID)) {
        return 1;
    }
    char mode = cBENewRaceInterface::newRace.cGameMode;
    if (mode == 0) {
        return 1;
    }
    return mode == 5;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A40E0__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::func_002A40E0(int location)
{
    return static_cast<unsigned int>(location) < 5;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A40E8__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A40E8()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (func_002A4158(newRace->getLocation()->locationID)) {
        return 1;
    }
    char mode = cBENewRaceInterface::newRace.cGameMode;
    if (mode == 1) {
        return 1;
    }
    int result = 0;
    if (mode == 6) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4158__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::func_002A4158(int location)
{
    return location >= 5 && location <= 7;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4168__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4168()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (func_002A41C8(newRace->getLocation()->locationID)) {
        return 1;
    }
    return cBENewRaceInterface::newRace.cGameMode == kGAMEMODE_BIGAIR;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A41C8__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::func_002A41C8(int location)
{
    return location >= 8 && location <= 10;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A41D8__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A41D8()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (func_002A4238(newRace->getLocation()->locationID)) {
        return 1;
    }
    return cBENewRaceInterface::newRace.cGameMode == kGAMEMODE_TIMETRIAL;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4238__9cSSXAudioi);
#ifdef SKIP_ASM
bool cSSXAudio::func_002A4238(int location)
{
    return location >= 11 && location <= 13;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4248__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4248()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    // Two returns: with one shared case label the compiler makes a range check, which retail doesn't have.
    switch (cBENewRaceInterface::newRace.cGameEvent) {
    case 4:
        return 1;
    case 5:
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4290__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4290()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    return cBENewRaceInterface::newRace.cGameEvent == 4;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A42C8__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A42C8()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    eBEGameEvent gameEvent = static_cast<eBEGameEvent>(cBENewRaceInterface::newRace.cGameEvent);
    if (gameEvent >= 6) {
        if (gameEvent < 12) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4318__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4318()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    eBEGameEvent gameEvent = static_cast<eBEGameEvent>(cBENewRaceInterface::newRace.cGameEvent);
    if (gameEvent >= 6) {
        if (gameEvent < 9) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4368__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4368()
{
    cBE::getBE()->getInterface(kInt_Newrace);
    eBEGameEvent gameEvent = static_cast<eBEGameEvent>(cBENewRaceInterface::newRace.cGameEvent);
    if (gameEvent >= 9) {
        if (gameEvent < 12) {
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A43B8);

INCLUDE_ASM("sound/ssxSpeech", func_002A4550__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A4550()
{
    Unknown5740 = 0;
    Unknown5744 = 0;
    Unknown574C = 0;
    Unknown5750 = 0;
    Unknown5754 = 0;
    Unknown5758 = 0;
    Unknown5760 = 0;
    Unknown5768 = 0;
    Unknown576C = 0;
    Unknown5770 = 0;
    Unknown5774 = 0;
    Unknown577C = 0;
    Unknown5784 = 0;
    Unknown5788 = 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4590__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A4590(int resetAll)
{
    Unknown57F8 = 0;
    Unknown57FC = 0;
    Unknown5804 = 0;
    Unknown5808 = 0;
    Unknown5800 = -1;
    Unknown5810 = -1;
    if (resetAll) {
        Unknown580C = -1;
    }
    Unknown5814 = 23;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A45C0);

INCLUDE_ASM("sound/ssxSpeech", func_002A4660);

INCLUDE_ASM("sound/ssxSpeech", func_002A4718__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4718()
{
    cBENewRaceInterface* newRace =
        static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int location = newRace->getLocation()->locationID;
    if (location == Unknown5814 || Unknown5814 == 23) {
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4770);

INCLUDE_ASM("sound/ssxSpeech", func_002A49E8);

INCLUDE_ASM("sound/ssxSpeech", func_002A4A38__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4A38()
{
    if (Unknown5818 != 0) {
        return func_002A10C0(10) != 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4A68__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::func_002A4A68()
{
    Unknown5818 = 0;
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4A78);

