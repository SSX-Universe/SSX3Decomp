#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "sound/icepick/worldsound.h"
#include "sound/icepick/worldtriggermanager.h"
#include "object/instancenode.h"
#include "ai/rider.h"
#include "eamath.h"

INCLUDE_ASM("_Unknown/func_00296088", CollisionSound__9cSSXAudioPC6cRiderP15tInstanceRecordi);
#ifdef SKIP_ASM
// 98.9%: same behaviour; two temporaries swap registers (docs/problematic_functions.md).
// A rider hit an instance with sounds: if the camera is within 100 and this mesh hasn't sounded recently, plays
// the mesh's sound (or the first one) at a volume from the rider's speed, and remembers it for 1000 ticks.
void cSSXAudio::CollisionSound(const cRider* rider, tInstanceRecord* inst, int mesh)
{
    if (!inst->m_pInstanceAudio) {
        return;
    }
    cRider* being = const_cast<cRider*>(rider);
    if (CameraInRange(being->getPosition(), 100.0f) < 0) {
        return;
    }
    if (PlayHistoryExists(reinterpret_cast<int>(inst), mesh)) {
        return;
    }
    int vol = (int)TABLE_Scale(0, ~being->getVelocity());
    tUnknownAudioVolumeData* data = inst->m_pInstanceAudio->Unknown10;
    if (vol >= 128) {
        vol = 127;
    }
    if (vol <= -1) {
        vol = 0;
    }
    int* sounds = reinterpret_cast<int*>(data->Unknown08);
    if (mesh >= data->NumUnknown00) {
        mesh = 0;
    }
    int* sound = sounds[mesh] ? &sounds[mesh] : sounds;
    int handle = gWorldTriggerManager->HandleCollision(reinterpret_cast<int>(inst), *sound, rider, vol);
    if (handle < 0) {
        return;
    }
    PlayHistoryAdd(reinterpret_cast<int>(inst), handle, GetStreamSys()->mCounter + 1000, 0, mesh);
}
#endif
