#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00293740", SoftGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// As HardGlideProgram, with this surface's curves.
void cSSXAudio::SoftGlideProgram(cRider* rider, int& vol, int& pitch)
{
    float pressure = rider->AudioPressure;
    pressure *= 1.0f - (rider->AudioEdging + rider->AudioBraking);
    float speed = rider->AudioSpeed;
    if (speed < 0.1f) {
        pressure = pressure * speed * 10.0f;
    }
    int index = rider->getAIIndex();
    float last = mGlidePressure[index];
    float delta = last - pressure;
    if (fabsf(delta) > 0.1f) {
        if (pressure < last) {
            pressure = last - delta * 0.25f;
        } else if (last < pressure) {
            pressure = last + (pressure - last) * 0.25f;
        }
    }
    mGlidePressure[index] = pressure;
    AudioTable volTable = {
        { 0.0185f, 0.1f, 0.5f, 0.70002532f, 0.95100772f },
        { 2.0f, 15.0f, 32.0f, 97.0f, 127.0f },
    };
    AudioTable pitchTable = {
        { 0.15556425f, 1.0f, 0.5f, 0.8f, 0.95f },
        { 0.99996835f, 0.93587768f, 0.75f, 0.64963967f, 0.5f },
    };
    vol = (int)TABLE_Scale(&volTable, pressure);
    pitch = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif
