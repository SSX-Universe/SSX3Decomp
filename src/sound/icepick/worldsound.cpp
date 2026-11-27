#include "common.h"
#include "sound/icepick/worldsound.h"
#include "object/instancenode.h"

INCLUDE_ASM("sound/icepick/worldsound", __11cWorldSoundb);
#ifdef SKIP_ASM
cWorldSound::cWorldSound(bool dynamicMode)
{
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", func_002B6AE0);

INCLUDE_ASM("sound/icepick/worldsound", func_002B6B08);

INCLUDE_ASM("sound/icepick/worldsound", func_002B6B30);

INCLUDE_ASM("sound/icepick/worldsound", func_002B6B50);

INCLUDE_ASM("sound/icepick/worldsound", func_002B6C20);

INCLUDE_ASM("sound/icepick/worldsound", func_002B6C90);

INCLUDE_ASM("sound/icepick/worldsound", func_002B6CF8);

INCLUDE_ASM("sound/icepick/worldsound", func_002B6F40);

INCLUDE_ASM("sound/icepick/worldsound", func_002B7318);

INCLUDE_ASM("sound/icepick/worldsound", func_002B7410);

INCLUDE_ASM("sound/icepick/worldsound", func_002B75D0);

INCLUDE_ASM("sound/icepick/worldsound", func_002B77C0);

INCLUDE_ASM("sound/icepick/worldsound", func_002B7848);

INCLUDE_ASM("sound/icepick/worldsound", func_002B7908);

INCLUDE_ASM("sound/icepick/worldsound", GetAudioVolumeTriggers__11cWorldSoundP15tInstanceRecordRiN32);
#ifdef SKIP_ASM
// Returns the numbers of an instance's (up to four) audio volumes, 0 for those it doesn't have.
void cWorldSound::GetAudioVolumeTriggers(tInstanceRecord* instance, int& trigger0, int& trigger1,
    int& trigger2, int& trigger3)
{
    tUnknownAudioVolumeData* data = instance->m_pInstanceAudio->Unknown10;
    int numVolumes = data->NumVolumes;
    int numUnknown00 = data->NumUnknown00;
    char* cursor = data->Unknown08;
    cursor += numUnknown00 * 4;
    tUnknownAudioVolume* volumes[4];

    for (int i = 0; i < numVolumes; i++) {
        volumes[i] = reinterpret_cast<tUnknownAudioVolume*>(cursor);
        switch (volumes[i]->Type) {
        case 0:
            cursor += 0x1C;
            break;
        case 1:
            cursor += 0x30;
            break;
        case 2:
            cursor += 0x30;
            break;
        case 3:
            cursor += 0x18;
            break;
        }
    }

    trigger0 = 0;
    trigger1 = 0;
    trigger2 = 0;
    trigger3 = 0;

    for (int j = 0; j < numVolumes; j++) {
        int trigger;
        // Retail tests the first volume's type here; every case reads the same word.
        switch (volumes[0]->Type) {
        case 0:
            trigger = volumes[j]->Unknown04;
            break;
        case 1:
            trigger = volumes[j]->Unknown04;
            break;
        case 2:
            trigger = volumes[j]->Unknown04;
            break;
        case 3:
            trigger = volumes[j]->Unknown04;
            break;
        default:
            trigger = volumes[j]->Unknown04;
            break;
        }
        switch (j) {
        case 0:
            trigger0 = trigger;
            break;
        case 1:
            trigger1 = trigger;
            break;
        case 2:
            trigger2 = trigger;
            break;
        case 3:
            trigger3 = trigger;
            break;
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", func_002B82B8);

