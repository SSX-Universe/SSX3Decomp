#ifndef CAMERA_TRIGGER_CAMERATRIGGERACTIONS_H
#define CAMERA_TRIGGER_CAMERATRIGGERACTIONS_H

#include "common.h"
#include "camera/trigger/cameratriggervolumes.h"

// Names from the PSP build.
enum eCTBoundObjType {
    eCTBoundObjEllipse = 0,
    eCTBoundObjBox = 1,
    eCTBoundObjLine = 2,
    eCTBoundObjPoint = 3,
    eCTBoundObjNum = 4,
};

// A bounding shape of a camera trigger action. Size 0x2C.
class cCTBoundObj : public cCTObject {
public:
    cCTBoundObj() {}

    // Slot 6; unknown (0x16F068 in the box's vtable).
    virtual void unknownSlot6();

    /* 0x28 */ eCTBoundObjType Type;
};

class cCTBoundObjEllipse : public cCTBoundObj {
public:
    cCTBoundObjEllipse();
    virtual void unknownSlot6();
};

class cCTBoundObjBox : public cCTBoundObj {
public:
    cCTBoundObjBox();
    virtual void unknownSlot6();
};

#endif /* CAMERA_TRIGGER_CAMERATRIGGERACTIONS_H */
