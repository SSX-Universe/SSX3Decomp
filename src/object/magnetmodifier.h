#ifndef OBJECT_MAGNETMODIFIER_H
#define OBJECT_MAGNETMODIFIER_H

#include "common.h"
#include "object/transformmodifier.h"

// Only the constructor is declared. Size 0xB0.
class cMagnetModifier : public cTransformModifier {
public:
    cMagnetModifier(tInstanceRecord* instance, const t4Matrix& transform, float radius, float strength);
    virtual ~cMagnetModifier();

    /* 0x04 */ char Unknown04[0xAC];
};

#endif /* OBJECT_MAGNETMODIFIER_H */
