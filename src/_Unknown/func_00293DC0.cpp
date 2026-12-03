#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00293DC0", SoftCarveProgram__9cSSXAudioP6cRiderRiT2);

#ifdef SKIP_ASM
// As HardCarveProgram, but the low-speed cut applies to the carve amount before it is eased.
void cSSXAudio::SoftCarveProgram(cRider* rider, int& vol, int& pitch)
{
    float carve = rider->AudioEdging + rider->AudioBraking;
    float speed = rider->AudioSpeed;
    if (speed < 0.1f) {
        carve = carve * speed * 10.0f;
    }
    float pressure = rider->AudioPressure;
    int index = rider->getAIIndex();
    float last = mCarveAmount[index];
    float delta = last - carve;
    if (fabsf(delta) > 0.1f) {
        if (carve < last) {
            carve = last - delta * 0.5f;
        } else if (last < carve) {
            carve = last + (carve - last) * 0.125f;
        }
    }
    mCarveAmount[index] = carve;
    AudioTable volTable = {
        { 0.01f, 0.250008225f, 0.500005841f, 0.9f, 1.0f },
        { 0.0f, 49.0f, 59.0f, 70.0f, 127.0f },
    };
    AudioTable pitchTable = {
        { 0.05f, 0.2f, 0.5f, 0.8f, 0.95f },
        { 0.601154745f, 0.5f, 0.567287743f, 0.5f, 0.5f },
    };
    vol = (int)TABLE_Scale(&volTable, carve);
    pitch = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif
