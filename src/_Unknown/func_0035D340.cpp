#include "common.h"
#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/func_0035D340", stepMotion__10cRigidBodyfRC8t4VectorT2);
#ifdef SKIP_ASM
void cRigidBody::stepMotion(float dt, const t4Vector& force, const t4Vector& torque)
{
    Pose.P += V * dt;
    {
        t4Vector step = reinterpret_cast<const tquat&>(Pose.Q).deriv(W) * dt;
        t4Vector& q = Pose.Q; // tquat::operator+= in the PSP build
        q.x += step.x;
        q.y += step.y;
        q.z += step.z;
        q.w += step.w;
    }
    reinterpret_cast<tquat&>(Pose.Q).normalize();
    P += force * dt;
    L += torque * dt;
}
#endif
