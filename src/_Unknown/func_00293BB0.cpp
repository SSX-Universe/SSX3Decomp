#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00293BB0", HardCarveProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// The volume follows how hard the rider edges and brakes (eased, quicker going down), the pitch the pressure;
// below a tenth of full speed the volume drops with the speed.
void cSSXAudio::HardCarveProgram(cRider* rider, int& vol, int& pitch)
{
    float pressure = rider->AudioPressure;
    float carve = rider->AudioEdging + rider->AudioBraking;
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
        { 0.01004235f, 0.25000069f, 0.49990532f, 0.75877541f, 1.0f },
        { 0.0f, 11.0f, 36.0f, 71.0f, 107.0f },
    };
    AudioTable pitchTable = {
        { 0.0f, 0.0f, 0.49995083f, 0.8f, 1.0f },
        { 1.0f, 0.5f, 0.5f, 0.5f, 0.5f },
    };
    vol = (int)TABLE_Scale(&volTable, carve);
    pitch = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
    float speed = rider->AudioSpeed;
    if (speed < 0.1f) {
        vol = (int)((float)vol * speed * 10.0f);
    }
}
#endif
