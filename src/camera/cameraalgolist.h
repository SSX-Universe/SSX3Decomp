#ifndef CAMERA_CAMERAALGOLIST_H
#define CAMERA_CAMERAALGOLIST_H

#include "common.h"

class cCameraAlgoListNode;

// A linked list of camera algorithms. Size 0x8.
class cCameraAlgoList {
public:
    cCameraAlgoList();

    /* 0x0 */ cCameraAlgoListNode* Head;
    /* 0x4 */ int Length;
};

#endif /* CAMERA_CAMERAALGOLIST_H */
