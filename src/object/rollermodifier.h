#ifndef OBJECT_ROLLERMODIFIER_H
#define OBJECT_ROLLERMODIFIER_H

#include "common.h"
#include "vector.h"

class cRollerModifier {
public:
    void updateRootTransform();
    bool shouldRebound();
    const tBoundBox* getBoundBox() const;

    // Base class and the members before the bounding box (the PSP build has m_pInstance at 0xD0 and
    // SphTree at 0xE0) aren't declared yet.
    /* 0x000 */ char Unknown000[0x220];
    /* 0x220 */ tBoundBox boundbox;
};

#endif /* OBJECT_ROLLERMODIFIER_H */
