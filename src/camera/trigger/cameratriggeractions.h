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

    // Slot 6 (PSP name): pulls point onto or inside the bound (0x16F068 in the box's vtable).
    virtual void limitPoint(t4Vector& point);

    /* 0x28 */ eCTBoundObjType Type;
};

class cCTBoundObjEllipse : public cCTBoundObj {
public:
    cCTBoundObjEllipse();
    virtual void limitPoint(t4Vector& point);
};

class cCTBoundObjBox : public cCTBoundObj {
public:
    cCTBoundObjBox();
    virtual void limitPoint(t4Vector& point);
};

// A line segment bound (PSP layout).
class cCTBoundObjLine : public cCTBoundObj {
public:
    cCTBoundObjLine();
    t3Vector& point1();
    t3Vector& point2();
    t4Vector worldPoint1(); // PSP names
    t4Vector worldPoint2();
    virtual void limitPoint(t4Vector& point);

    /* 0x2C */ t3Vector Point[2];
};

class cCTBoundObjPoint : public cCTBoundObj {
public:
    // In slot 6 of the retail vtable 0x0045C1E8.
    virtual void limitPoint(t4Vector& point);
};
int get_cCTBoundObjEllipse(char** buffer, cCTBoundObjEllipse& boundObj);

// Reads a point bounding object from a trigger file buffer and returns the bytes read.
int get_cCTBoundObjPoint(char** buffer, cCTBoundObjPoint& boundObj);
int get_cCTBoundObjLine(char** buffer, cCTBoundObjLine& boundObj);

// Reads a box bounding shape from a trigger file buffer and returns the bytes read.
int get_cCTBoundObjBox(char** buffer, cCTBoundObjBox& bound);

#endif /* CAMERA_TRIGGER_CAMERATRIGGERACTIONS_H */
