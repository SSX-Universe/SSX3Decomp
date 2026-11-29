#include "common.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "sound/bankmanager.h"
#include "sound/ssxaudio.h"
#include "sound/speechsys.h"
#include "sound/audiointerface.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/ridermetrix.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "sound/bankmonitor.h"
#include "sound/streamsys.h"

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

INCLUDE_ASM("sound/ssxSpeech", func_0029F198__9cSSXAudio);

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

INCLUDE_ASM("sound/ssxSpeech", func_0029F330__FP6cRider);
#ifdef SKIP_ASM
int func_0029F330(cRider* rider)
{
    int identity = rider->getIdentity();
    return func_0029F2B0(identity, rider->getCheatIdentity());
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_0029F378__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::func_0029F378(cRider* rider)
{
    switch (rider->getCheatIdentity()) {
    case 0:
        return rider->getIdentity();
    case 14:
    case 16:
    case 21:
        return 6;
    default:
        return 7;
    }
}
#endif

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

INCLUDE_ASM("sound/ssxSpeech", func_002A1028__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1028(int value)
{
    tUnknownSpeechSys* speech = GetSpeechSys();
    int stream = speech->func_002B1220(0);
    int handle = reinterpret_cast<cStreamSys*>(Unknown118)->func_002AB150(stream);
    if (handle >= 0) {
        cBankMonitorInstance* instance = (*Unknown118)->BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
        if (!instance) {
            return 0;
        }
        if ((int)instance->mPtr == value) {
            func_002B11B0(speech, 0);
            return 1;
        }
        return 0;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A10C0__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::func_002A10C0(int value)
{
    int stream = GetSpeechSys()->func_002B1220(0);
    int handle = reinterpret_cast<cStreamSys*>(Unknown118)->func_002AB150(stream);
    if (handle < 0) {
        return 0;
    }
    cBankMonitorInstance* instance = (*Unknown118)->BANKMONITOR_GetHandle(handle, static_cast<eMonitorType>(3));
    if (!instance) {
        return 0;
    }
    return (int)instance->mPtr == value;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A1138__9cSSXAudioii);

INCLUDE_ASM("sound/ssxSpeech", func_002A1280__9cSSXAudioii);

INCLUDE_ASM("sound/ssxSpeech", func_002A1388);

INCLUDE_ASM("sound/ssxSpeech", func_002A1400__9cSSXAudioP6cRider);

INCLUDE_ASM("sound/ssxSpeech", func_002A1560);

INCLUDE_ASM("sound/ssxSpeech", func_002A16B0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A16B0(int identity)
{
    if (func_0029F0A0()) {
        tUnknownSpeechSys* speech = GetSpeechSys();
        if (speech->func_002B0E28(0)) {
            cBE::getBE()->getInterface(kInt_Newrace);
            if (cBENewRaceInterface::newRace.cGamePath != 0) {
                if (speech->func_002B1458(0, 0x20BC, 0, identity, 0.0f, 0, true)) {
                    int rider = func_0029F2B0(identity, 0);
                    D_004A482C(func_003D8008(1, 0, 0x20BC), 1, rider);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A1778__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A1778(int identity)
{
    if (func_0029F0A0()) {
        tUnknownSpeechSys* speech = GetSpeechSys();
        if (speech->func_002B0E28(0)) {
            if (speech->func_002B1458(0, 0x20BD, 0, identity, 0.0f, 0, true)) {
                int rider = func_0029F2B0(identity, 0);
                D_004A482C(func_003D8008(1, 0, 0x20BD), 1, rider);
            }
        }
    }
}
#endif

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

INCLUDE_ASM("sound/ssxSpeech", func_002A1BD8__9cSSXAudioii);

INCLUDE_ASM("sound/ssxSpeech", func_002A1D48__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1D48(cRider* rider)
{
    int identity = rider->getIdentity();
    return func_002A1DA0(identity, rider->getCheatIdentity());
}
#endif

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

INCLUDE_ASM("sound/ssxSpeech", func_002A1FA0__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
int cSSXAudio::func_002A1FA0(cRider* rider)
{
    if (rider->getCheatIdentity() == 0) {
        switch (rider->getIdentity()) {
        case 1:
        case 2:
        case 4:
        case 6:
            return 2;
        case 0:
        case 3:
        case 5:
        case 7:
        case 8:
        case 9:
            return 1;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2018__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2018()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20C8, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x20C8), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A20D0__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A20D0()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20C9, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x20C9), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2188__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2188()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20CA, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int rider = func_002A1D48(cAudioInterface::getAI()->getRider(0));
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x20CA), 3, speaker, rider, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2260__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2260()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20E7, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x20E7), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2318__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2318()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20E8, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x20E8), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A23D0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A23D0(int location)
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20E9, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int place = location == -1 ? func_002A1E20(static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID)
                                       : func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x20E9), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A24B0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A24B0(int value)
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20CC, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int place = func_002A1BD8(value, -1);
            D_004A482C(func_003D8008(1, 0, 0x20CC), 3, speaker, place, 3);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2568__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2568(int value)
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20CC, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1BD8(location, value);
            D_004A482C(func_003D8008(1, 0, 0x20CC), 3, speaker, place, 3);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2638__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2638()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20BA, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x20BA), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A26F0__9cSSXAudioii);
#ifdef SKIP_ASM
void cSSXAudio::func_002A26F0(int arg1, int arg2)
{
    if (func_0029F0D8()) {
        func_002B11B0(GetSpeechSys(), 0);
        if (GetSpeechSys()->func_002B1458(0, 0x20E5, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int first = arg1 ? 1 : 2;
            if (Unknown5794) {
                Unknown5794 = 0;
            }
            int second = arg2 ? 2 : 1;
            D_004A482C(func_003D8008(1, 0, 0x20E5), 3, speaker, first, second);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A27D8__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A27D8()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20E6, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            D_004A482C(func_003D8008(1, 0, 0x20E6), 1, speaker);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2860__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2860(int index)
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20CF, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int lowBit = 0;
            int highBit = 0;
            if (index >= 0 && index != 999) {
                if (index < 100) {
                    lowBit = 1 << index;
                } else {
                    index -= 100;
                    highBit = 1 << index;
                }
            }
            D_004A482C(func_003D8008(1, 0, 0x20CF), 4, speaker, 3, lowBit, highBit);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2938__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2938()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x2102, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int rider = func_002A1D48(cAudioInterface::getAI()->getRider(0));
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x2102), 3, speaker, rider, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2A10__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2A10()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x210B, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int rival = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getRival();
            int rider = func_002A1DA0(rival, 0);
            D_004A482C(func_003D8008(1, 0, 0x210B), 2, speaker, rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2AD0__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2AD0()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x212B, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1E20(location);
            D_004A482C(func_003D8008(1, 0, 0x212B), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2B88__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2B88()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x212C, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int previous = Unknown5780;
            D_004A482C(func_003D8008(1, 0, 0x212C), 2, speaker, previous);
        }
        Unknown5780 = 1;
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2C30__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2C30()
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x212D, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1BD8(location, -1);
            D_004A482C(func_003D8008(1, 0, 0x212D), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2CF0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2CF0(int value)
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x212E, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int place = func_002A1BD8(value, -1);
            D_004A482C(func_003D8008(1, 0, 0x212E), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2DA0__9cSSXAudioi);
#ifdef SKIP_ASM
void cSSXAudio::func_002A2DA0(int value)
{
    if (func_0029F0D8()) {
        if (GetSpeechSys()->func_002B1458(0, 0x212F, 0, 10, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int place = func_002A1BD8(value, -1);
            D_004A482C(func_003D8008(1, 0, 0x212F), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A2E50);

INCLUDE_ASM("sound/ssxSpeech", func_002A3170);

INCLUDE_ASM("sound/ssxSpeech", func_002A31C0__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A31C0()
{
    if (func_0029F128()) {
        if (!func_002A4040()) {
            cBE::getBE()->getInterface(kInt_Newrace);
            if (cBENewRaceInterface::newRace.cGamePath == 0) {
                if (SSXApp->GameModeMan->iHeatNum < 2 && !func_00295028(0, 0)) {
                    if (GetSpeechSys()->func_002B1458(0, 0x20C0, 0, 11, 0.0f, 0, false)) {
                        int speaker = func_0029F198();
                        D_004A482C(func_003D8008(1, 0, 0x20C0), 2, speaker, 1);
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A32B0__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A32B0()
{
    if (func_0029F128()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20C1, 0, 11, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int rider = func_002A1D48(cAudioInterface::getAI()->getRider(0));
            D_004A482C(func_003D8008(1, 0, 0x20C1), 2, speaker, rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3358__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A3358()
{
    if (func_0029F128()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20C2, 0, 11, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int rider = func_002A1D48(cAudioInterface::getAI()->getRider(0));
            D_004A482C(func_003D8008(1, 0, 0x20C2), 2, speaker, rider);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3400__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A3400()
{
    if (func_0029F128() && !ReplayMode()) {
        if (GetSpeechSys()->func_002B1458(0, 0x20C3, 0, 11, 0.0f, 0, false)) {
            int speaker = func_0029F198();
            int location = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
            int place = func_002A1BD8(location, -1);
            D_004A482C(func_003D8008(1, 0, 0x20C3), 2, speaker, place);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A34D0__9cSSXAudioP6cRiderbi);

INCLUDE_ASM("sound/ssxSpeech", func_002A3708);

INCLUDE_ASM("sound/ssxSpeech", func_002A3860);

INCLUDE_ASM("sound/ssxSpeech", func_002A39E0__9cSSXAudio);

INCLUDE_ASM("sound/ssxSpeech", func_002A3AA0);

INCLUDE_ASM("sound/ssxSpeech", func_002A3B18__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::func_002A3B18(cRider* rider, int value)
{
    if (func_0029F160()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished && rider == GetFocusRider(-1) && !ReplayMode()) {
                if (GetSpeechSys()->func_002B1458(0, 0x20A7, 0, 12, 0.0f, 0, false)) {
                    D_004A482C(func_003D8008(1, 0, 0x20A7), 1, value);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3C00__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::func_002A3C00(cRider* rider, int value)
{
    if (func_0029F160()) {
        if (rider) {
            if (value != 2) {
                bool finished = rider->PostFinishSec >= 0.0f;
                if (finished) {
                    return;
                }
            }
            if (rider == GetFocusRider(-1) && !ReplayMode()) {
                if (GetSpeechSys()->func_002B1458(0, 0x20A8, 0, 12, 0.0f, 0, false)) {
                    D_004A482C(func_003D8008(1, 0, 0x20A8), 1, value);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3CE8__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::func_002A3CE8(cRider* rider, int value)
{
    if (func_0029F160()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished) {
                if (value == 1 || rider == GetFocusRider(-1)) {
                    if (!ReplayMode() && value != 0) {
                        if (GetSpeechSys()->func_002B1458(0, 0x20A9, 0, 12, 0.0f, 0, false)) {
                            D_004A482C(func_003D8008(1, 0, 0x20A9), 1, value);
                        }
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3DE0__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::func_002A3DE0(cRider* rider, int value)
{
    if (func_0029F160()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished && !ReplayMode()) {
                if (GetSpeechSys()->func_002B1458(0, 0x2133, 0, 12, 0.0f, 0, false)) {
                    D_004A482C(func_003D8008(1, 0, 0x2133), 1, value);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A3EB8__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
void cSSXAudio::func_002A3EB8(cRider* rider, int value)
{
    if (func_0029F160()) {
        if (rider) {
            bool finished = rider->PostFinishSec >= 0.0f;
            if (!finished && !ReplayMode()) {
                if (GetSpeechSys()->func_002B1458(0, 0x2145, 0, 12, 0.0f, 0, false)) {
                    D_004A482C(func_003D8008(1, 0, 0x2145), 1, value);
                }
            }
        }
    }
}
#endif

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

INCLUDE_ASM("sound/ssxSpeech", func_002A45C0__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::func_002A45C0()
{
    if (SSXApp->GameModeMan->iHeatNum == 1) {
        func_002A4590(0);
    }
    int value = D_00536730[0];
    cRider* rider = cAudioInterface::getAI()->getRider(0);
    int frags = func_002A4078() ? rider->RiderMetrix->getTotals().NumFrags : 0;
    int ubers = rider->RiderMetrix->getTotals().NumUberTricks;
    func_002A4660(value, frags, ubers, !rider->DidNotFinish);
}
#endif

INCLUDE_ASM("sound/ssxSpeech", func_002A4660__9cSSXAudioiiib);
#ifdef SKIP_ASM
void cSSXAudio::func_002A4660(int value, int frags, int ubers, bool unknown)
{
    cGameModeMan* gm = SSXApp->GameModeMan;
    if (gm->bIsLastHeat || gm->iNextHeat <= gm->iHeatNum) {
        Unknown57F8 = 1;
        if (unknown && gm->iHeatNum == 3) {
            Unknown57FC = 1;
        }
        Unknown5800 = value;
        Unknown5810 = static_cast<cBENewRaceInterface*>(cAudioInterface::getBE()->getInterface(kInt_Newrace))->getLocation()->locationID;
    }
    Unknown5804 += frags;
    Unknown5808 += ubers;
}
#endif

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

