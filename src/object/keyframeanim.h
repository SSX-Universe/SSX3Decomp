#ifndef OBJECT_KEYFRAMEANIM_H
#define OBJECT_KEYFRAMEANIM_H
#pragma interface

#include "common.h"
#include "vector.h"

struct tAnimRecord;

// The current values of one keyframed animation (names from the PSP build). Size 0x88; the retail vtable is
// at 0x00490AF0.
class cAnimFrame {
public:
    cAnimFrame() { init(); }
    virtual ~cAnimFrame() {}
    virtual void update(float time); // slot 2 (0x351538 in cAnimFrame's vtable)
    void init();
    void setAnimRecord(const tAnimRecord* record);
    void getDeriv(float time, t4Vector& pos, t4Vector& rot); // PSP name
    // The animated angles are channels 3-5, negated (inline: cAnimNode::updateMeshVelocity inlines it).
    void getAngles(t4Vector& angles) const
    {
        float x = -Vals[3];
        float y = -Vals[4];
        float z = -Vals[5];
        t4Vector result;
        result.x = x;
        result.y = y;
        result.z = z;
        result.w = 0.0f;
        angles = result;
    }
    float getStartTime() const;

    /* 0x00 */ char Unknown00[0x40]; // cAnimFrameState base
    /* 0x40 */ const tAnimRecord* AnimRecord;
    /* 0x44 */ float Vals[16];
    // vtable pointer at 0x84
};

// A keyframed animation that also builds a transform matrix for a mesh.
class cMeshAnimFrame : public cAnimFrame {
public:
    cMeshAnimFrame() { init(); }
    void init();
    virtual ~cMeshAnimFrame();
    void transform(const t4Matrix& matrix); // PSP name

    /* 0x90 */ t4Matrix FrameMatrix;
};

// A keyframed camera animation. Only what decompiled code uses is declared.
class cCamAnimFrame : public cAnimFrame {
public:
    cCamAnimFrame();
    virtual ~cCamAnimFrame();
    void getAngles(t3Vector& angles) const; // channels 3-5
    void getPosition(t4Vector& position) const; // channels 0-2
    void getFocalLength(float& focalLength) const; // channel 11
};

#endif /* OBJECT_KEYFRAMEANIM_H */
