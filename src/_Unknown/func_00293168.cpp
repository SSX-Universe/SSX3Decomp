#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/func_00293168", ChatterProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The board chatter's volume and pitch (in 1/4096) from the rider's audio speed.
void cSSXAudio::ChatterProgram(cRider* rider, int& vol, int& pitch)
{
    float speed = rider->AudioSpeed;
    AudioTable volTable = {
        { 0.00024549f, 0.0025536099f, 0.02695501f, 0.1500098f, 0.19995706f },
        { 0.0f, 101.0f, 61.0f, 0.0f, 0.0f },
    };
    AudioTable pitchTable = {
        { 0.05f, 0.1f, 0.15f, 0.2f, 0.25f },
        { 1.0000762f, 1.2f, 1.5f, 2.0f, 2.0f },
    };
    vol = (int)TABLE_Scale(&volTable, speed);
    pitch = (int)(TABLE_Scale(&pitchTable, speed) * 4096.0f);
}
#endif
