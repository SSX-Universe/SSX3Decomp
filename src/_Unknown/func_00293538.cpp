#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00293538", HardGlideProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// Volume and pitch from the pressure the rider puts on the board (less while edging or braking, and less below
// a tenth of full speed), eased towards a quarter of each change bigger than 0.1.
void cSSXAudio::HardGlideProgram(cRider* rider, int& vol, int& pitch)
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
        { 0.0185f, 0.094604343f, 0.3431811f, 0.70002645f, 1.0f },
        { 0.0f, 16.0f, 28.0f, 86.0f, 104.0f },
    };
    AudioTable pitchTable = {
        { 0.05f, 0.0f, 0.5f, 0.80544323f, 0.95f },
        { 1.0f, 0.5f, 0.5f, 0.5f, 0.5f },
    };
    vol = (int)TABLE_Scale(&volTable, pressure);
    pitch = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
}
#endif
