#ifndef CAMERA_TRIGGER_CAMERATRIGGERMAN_H
#define CAMERA_TRIGGER_CAMERATRIGGERMAN_H

#include "common.h"
#include "wscript/wscriptman.h"

// The camera trigger manager. Only the members used by decompiled code are declared.
class cCameraTriggerMan {
public:
    void streamIn(char* fileBuffer);
    void setTriggers(int type);
    void setInGameTriggers();
    void resolve(tResourceID resourceId, char* fileBuffer);
};

#endif /* CAMERA_TRIGGER_CAMERATRIGGERMAN_H */
