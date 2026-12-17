#ifndef CAMERA_TRIGGER_CAMERATRIGGERVOLUMES_H
#define CAMERA_TRIGGER_CAMERATRIGGERVOLUMES_H

#pragma interface

#include "common.h"
#include "vector.h"

struct tBoundBox;

// A camera trigger object's placement. Names from the PSP build. Size 0x28.
class cCTObject {
public:
    cCTObject()
    {
        Pos = t3Vector::Zero;
        Heading = 0.0f;
        Pitch = 0.0f;
        Roll = 0.0f;
        t3Vector one;
        one.Vector.X = 1.0f;
        one.Vector.Y = 1.0f;
        one.Vector.Z = 1.0f;
        Scale = one;
    }

    virtual t3Vector& pos() { return Pos; }
    virtual float& heading() { return Heading; }
    virtual float& pitch() { return Pitch; }
    virtual float& roll() { return Roll; }
    virtual t3Vector& scale() { return Scale; }

    /* 0x00 */ t3Vector Pos;
    /* 0x0C */ float Heading;
    /* 0x10 */ float Pitch;
    /* 0x14 */ float Roll;
    /* 0x18 */ t3Vector Scale;
    // vtable pointer at 0x24
};

// A trigger action's spline: a placed object and four control points (PSP names). Size 0x58.
class cCTSpline : public cCTObject {
public:
    cCTSpline()
    {
        Point[0] = t3Vector::Zero;
        Point[1] = t3Vector::Zero;
        Point[2] = t3Vector::Zero;
        Point[3] = t3Vector::Zero;
    }

    t4Vector worldPoint(int i); // PSP name

    /* 0x28 */ t3Vector Point[4];
};

enum eCTVolumeType {
    eCTVolumeEllipse = 0,
    eCTVolumeBox = 1,
    eCTVolumeNum = 2,
};

// A trigger volume. The retail vtable (0x0045C3A0) leaves slots 6 and 7 empty; their signatures aren't
// confirmed.
class cCTVolume : public cCTObject {
public:
    cCTVolume() {}
    virtual tBoundBox boundBox() = 0; // by value: cCameraTriggerMan::purge
    virtual bool containsPoint(const t4Vector& point) = 0;
    virtual t4Vector getBoundaryPointClosestTo(const t4Vector& pos, const float tolerance_cm);

    /* 0x28 */ eCTVolumeType Type;
};

// An ellipse-shaped trigger volume. Size 0x2C.
class cCTVolumeEllipse : public cCTVolume {
public:
    cCTVolumeEllipse()
    {
        Type = eCTVolumeEllipse;
    }
    virtual tBoundBox boundBox();
    virtual bool containsPoint(const t4Vector& pt);
};

// A box-shaped trigger volume. Size 0x2C.
class cCTVolumeBox : public cCTVolume {
public:
    cCTVolumeBox()
    {
        Type = eCTVolumeBox;
    }
    virtual tBoundBox boundBox();
    virtual bool containsPoint(const t4Vector& pt);
};

// The largest of the three components (unnamed; see docs/unnamed_symbols.md).
float GetMaxElement(const t3Vector& vec);

// Reads an ellipse volume from a trigger file buffer and returns the bytes read (unnamed; see
// docs/unnamed_symbols.md).
int get_cCTVolumeEllipse(char** src, cCTVolumeEllipse& ellipse);

// Reads a box volume from a trigger file buffer and returns the bytes read.
int get_cCTVolumeBox(char** src, cCTVolumeBox& box);

// Reads one volume (its type, then its data), allocating it, and returns the bytes read. An unknown type
// puts the buffer back and returns 0.
int get_camvolume(char** src, cCTVolume*& vol);

#endif /* CAMERA_TRIGGER_CAMERATRIGGERVOLUMES_H */
