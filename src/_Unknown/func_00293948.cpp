#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00293948", RailGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// As HardGlideProgram, with this surface's curves.
void cSSXAudio::RailGlideProgram(cRider* rider, int& vol, int& pitch)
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
        { 0.0185f, 0.1f, 0.5f, 0.6f, 0.95f },
        { 2.0f, 15.0f, 30.0f, 50.0f, 80.0f },
    };
    AudioTable pitchTable = {
        { 0.05f, 0.2f, 0.5f, 0.8f, 0.95f },
        { 1.0f, 0.9f, 0.75f, 0.65f, 0.5f },
    };
    vol = (int)TABLE_Scale(&volTable, pressure);
    pitch = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif
