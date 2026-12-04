#include "common.h"
#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_0035D288", updateImplicit__10cRigidBody);
#ifdef SKIP_ASM
// The velocities from the momenta: V = P / M and W = InvMOI * L.
void cRigidBody::updateImplicit()
{
    V = P * InvM;
    t4Vector w;
    w = t4Vector(InvMOI[0][0] * L.x + InvMOI[1][0] * L.y + InvMOI[2][0] * L.z,
                 InvMOI[0][1] * L.x + InvMOI[1][1] * L.y + InvMOI[2][1] * L.z,
                 InvMOI[0][2] * L.x + InvMOI[1][2] * L.y + InvMOI[2][2] * L.z, L.w);
    W = w;
}
#endif
