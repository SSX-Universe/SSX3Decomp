#ifndef CAMERA_TRIGGER_CAMERATRIGGERMAN_H
#define CAMERA_TRIGGER_CAMERATRIGGERMAN_H

#include "common.h"
#include "wscript/wscriptman.h"

// The camera trigger manager. Only the members used by decompiled code are declared.
// The camera triggers a rider is inside, newest on top. Only the members used by decompiled code are declared.
class cCameraTriggerStack {
public:
    void init();

    /* 0x0 */ unsigned int NumTriggers;
    /* 0x4 */ unsigned int LastEnterPlayed;
};

class cCameraTriggerMan {
public:
    void streamIn(char* fileBuffer);
    void setTriggers(int type);
    void setInGameTriggers();
    void resolve(tResourceID resourceId, char* fileBuffer);
};

#endif /* CAMERA_TRIGGER_CAMERATRIGGERMAN_H */
