#ifndef CAMERA_TRIGGER_CAMERATRIGGERACTIONS_H
#define CAMERA_TRIGGER_CAMERATRIGGERACTIONS_H

#pragma interface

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

    // Slot 6 (PSP name): pulls point onto or inside the bound (0x16F068 in the box's vtable). Pure: retail's
    // cCTBoundObj vtable (0x0045C3A0, cCTObject's slots then __pure_virtual) has no body for it.
    virtual void limitPoint(t4Vector& point) = 0;

    /* 0x28 */ eCTBoundObjType Type;
};

class cCTBoundObjEllipse : public cCTBoundObj {
public:
    cCTBoundObjEllipse() { Type = eCTBoundObjEllipse; }
    virtual void limitPoint(t4Vector& pt);
};

class cCTBoundObjBox : public cCTBoundObj {
public:
    cCTBoundObjBox() { Type = eCTBoundObjBox; }
    virtual void limitPoint(t4Vector& pt);
};

// A line segment bound (PSP layout).
class cCTBoundObjLine : public cCTBoundObj {
public:
    cCTBoundObjLine()
    {
        Type = eCTBoundObjLine;
        Point[0] = t3Vector::Zero;
        Point[1] = t3Vector::Zero;
    }
    t3Vector& point1();
    t3Vector& point2();
    t4Vector worldPoint1(); // PSP names
    t4Vector worldPoint2();
    virtual void limitPoint(t4Vector& pt);

    /* 0x2C */ t3Vector Point[2];
};

class cCTBoundObjPoint : public cCTBoundObj {
public:
    cCTBoundObjPoint() { Type = eCTBoundObjPoint; }
    virtual void limitPoint(t4Vector& worldP); // slot 6
};
int get_cCTBoundObjEllipse(char** src, cCTBoundObjEllipse& ellipse);

// Reads a point bounding object from a trigger file buffer and returns the bytes read.
int get_cCTBoundObjPoint(char** src, cCTBoundObjPoint& point);
int get_cCTBoundObjLine(char** src, cCTBoundObjLine& line);

// Reads a box bounding shape from a trigger file buffer and returns the bytes read.
int get_cCTBoundObjBox(char** src, cCTBoundObjBox& box);

#endif /* CAMERA_TRIGGER_CAMERATRIGGERACTIONS_H */
