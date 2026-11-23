#ifndef SOUND_ICEPICK_WORLDTRIGGERMANAGER_H
#define SOUND_ICEPICK_WORLDTRIGGERMANAGER_H

#include "common.h"

// Tracks which world sound triggers the camera is in. Same layout as the PSP build up to
// mLastHitObjectResult. Only the members used by decompiled code are declared.
class cWorldTriggerManager {
public:
    void Reset();
    void StopAllTriggers();
    void ResetStates();

    /* 0x000 */ char Unknown000[0x324]; // m_aWorldTriggerInstances, mHitObjects[200]
    /* 0x324 */ int mNumHitObjects;
    /* 0x328 */ int mLastHitObject;
    /* 0x32C */ int mLastHitObjectChecked;
    /* 0x330 */ bool mLastHitObjectResult;
};

#endif /* SOUND_ICEPICK_WORLDTRIGGERMANAGER_H */
