#include "common.h"
#include "sound/ssxaudio.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00293FC8", RailCarveProgram__9cSSXAudioP6cRiderRiT2);
#ifdef SKIP_ASM
// On a rail the carve sound plays at full volume (cut below a tenth of full speed); the carve amount is still
// eased and stored, and the pitch follows the pressure.
void cSSXAudio::RailCarveProgram(cRider* rider, int& vol, int& pitch)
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
    vol = 127;
    AudioTable pitchTable = {
        { 0.05f, 0.15444331f, 0.5f, 0.8f, 0.95f },
        { 1.0f, 0.5f, 0.5f, 1.0003544f, 0.5f },
    };
    pitch = (int)(TABLE_Scale(&pitchTable, pressure) * 4096.0f);
    float speed = rider->AudioSpeed;
    if (speed < 0.1f) {
        vol = (int)((float)vol * speed * 10.0f);
    }
}
#endif
