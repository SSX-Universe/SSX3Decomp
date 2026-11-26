#ifndef CAMERA_CAMERAALGOLIST_H
#define CAMERA_CAMERAALGOLIST_H

#include "common.h"

class cCameraAlgorithm;

// One algorithm in a camera algorithm list. Only the members used by decompiled code are declared.
class cCameraAlgoListNode {
public:
    cCameraAlgorithm* getAlgorithm() const { return Algorithm; }
    cCameraAlgoListNode* getNext() const { return Next; }

    /* 0x00 */ cCameraAlgorithm* Algorithm;
    /* 0x04 */ char Unknown04[0x10];
    /* 0x14 */ cCameraAlgoListNode* Next;
};

// A linked list of camera algorithms. Size 0x8.
class cCameraAlgoList {
public:
    cCameraAlgoList();
    cCameraAlgoListNode* begin() const { return Head; }
    int length() const { return Length; }
    void remove(cCameraAlgoListNode* node);
    void insert(cCameraAlgorithm* algorithm, float blendTime, bool replace);
    void removeAll();

    /* 0x0 */ cCameraAlgoListNode* Head;
    /* 0x4 */ int Length;
};

#endif /* CAMERA_CAMERAALGOLIST_H */
