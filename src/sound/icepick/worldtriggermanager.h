#ifndef SOUND_ICEPICK_WORLDTRIGGERMANAGER_H
#define SOUND_ICEPICK_WORLDTRIGGERMANAGER_H

#include "common.h"

// One world sound trigger. Size 0x70. Only the members used by decompiled code are declared.
class cWorldTriggerInstance {
public:
    bool InUse() const { return m_bInUse; }
    void SetInUse(bool inUse) { m_bInUse = inUse; }
    void Stop();

    /* 0x00 */ bool m_bInUse;
    /* 0x04 */ char Unknown04[0x6C];
};

// Tracks which world sound triggers the camera is in. Same layout as the PSP build up to
// mLastHitObjectResult. Only the members used by decompiled code are declared.
class cWorldTriggerManager {
public:
    void Reset();
    void StopAllTriggers();
    void ResetStates();

    /* 0x000 */ cWorldTriggerInstance* m_aWorldTriggerInstances;
    /* 0x004 */ char Unknown004[0x320]; // mHitObjects[200]
    /* 0x324 */ int mNumHitObjects;
    /* 0x328 */ int mLastHitObject;
    /* 0x32C */ int mLastHitObjectChecked;
    /* 0x330 */ bool mLastHitObjectResult;
};

#endif /* SOUND_ICEPICK_WORLDTRIGGERMANAGER_H */
