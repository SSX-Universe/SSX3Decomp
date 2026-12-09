#include "common.h"
#include "path/pathsys.h"
#include "ai/rider.h"
#include "intersect/riderspheretree.h"
#include "object/instancenode.h"
#include "eamath.h"
#include "animation/animsequencer.h"
#include "ai/riderhandler.h"
#include "bx/bxutil.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "intersect/worldrider.h"
#include "camera/trigger/cameratriggerman.h"
#include "world/chunkresolve.h"
#include "be/berules.h"
#include "ai/airpredictor.h"
#include "intersect/worldinttypes.h"
#include "intersect/intersectorder.h"
#include "intersect/overlaplist.h"
#include "main/ssxapp.h"
#include "_Unknown/cSurfPropCache.h"
extern float kHighSpeedCollideThresh; // high-speed collision speed threshold (unnamed)
#include "main/game.h"
#include "be/beintstat.h"
#include "be/be.h"
#include "ai/rideranim.h"
#include "ai/ridermetrix.h"
#include "ai/ai.h"
#include "ai/control/railslidecontrol.h"
#include "ai/motion/railslidemotion.h"
#include "bx/appman.h"

INCLUDE_ASM("ai/ridercollide", objectIntersect__6cRiderR19cWorldIntersectTypeR14tIntersectInfo);
#ifdef SKIP_ASM
// True when the hit's mesh is solid: a collision flag of 1 and a nonzero mass (PSP name; inlined on the PS2).
static inline bool isSolidMesh(const tIntersectInfo& info)
{
    const tMeshCollideRecord& mesh = info.Inst->m_pCollideRecord->meshCollide(info.Mesh);
    return (mesh.Flags & 1) && mesh.Mass != 0.0f;
}

// True when the hit's normal faces back towards center (PSP name; inlined on the PS2).
static inline bool isRigidMesh(const tIntersectInfo& info, const t4Vector& center)
{
    return (info.Ipos - center) * info.Inorm < 0.0f;
}

float cRider::objectIntersect(cWorldIntersectType& test, tIntersectInfo& info)
{
    int numIDs = 0;
    tIntersectInfo hits[64];
    int count = OverlapList->staticObjectIntersect(test, hits, 64, false);
    if (count == 0) {
        return -1.0f;
    }
    if (hits[0].Inst) {
        *(IntersectRIDList + numIDs++) = hits[0].Inst->m_RID;
    }
    int best = 0;
    float ideal = test.GetIdealParam();
    float bestDist = EA::Math::fAbs(hits[0].Iparam - ideal);
    bool bestSolid = isSolidMesh(hits[0]);
    bool bestRigid = isRigidMesh(hits[0], SphereTree->boundCen);
    for (int i = 1; i < count; i++) {
        if (hits[i].Inst) {
            int j;
            for (j = 0; j < numIDs; j++) {
                if (*(IntersectRIDList + j) == hits[i].Inst->m_RID) {
                    break;
                }
            }
            if (j >= numIDs) {
                (IntersectRIDList + numIDs++)->m_ID = hits[i].Inst->m_RID.m_ID;
            }
        }
        float dist = EA::Math::fAbs(hits[i].Iparam - ideal);
        bool solid = isSolidMesh(hits[i]);
        if (solid && !bestSolid) {
            best = i;
            bestDist = dist;
            bestSolid = true;
            continue;
        } else if (bestSolid && !solid) {
            continue;
        }
        bool rigid = isRigidMesh(hits[i], SphereTree->boundCen);
        if (rigid && !bestRigid) {
            best = i;
            bestDist = dist;
            bestRigid = true;
            continue;
        } else if (bestRigid && !rigid) {
            continue;
        }
        if (dist < bestDist) {
            best = i;
            bestDist = dist;
            continue;
        }
        if (dist == bestDist) {
            if (orderIntersectInfo(*(hits + i), *(hits + best))) {
                best = i;
            }
        }
    }
    info = hits[best];
    if (count >= 2) {
        t4Vector sum = t4Vector::Zero;
        for (int i = 0; i < count; i++) {
            if (isSolidMesh(hits[i])) {
                sum += hits[i].Inorm;
            }
        }
        float length = ~sum;
        if (length > 0.001f) {
            info.Inorm = sum / length;
        }
    }
    (IntersectRIDList + numIDs)->m_ID = 0xFFFFFFFF;
    if (info.Inst && info.Inst->m_pActiveNode) {
        info.Inst->m_pActiveNode->updateIntersectInfo(info);
    }
    return info.Iparam;
}
#endif

INCLUDE_ASM("ai/ridercollide", checkObjectCollisions__6cRiderPC8t4Vector);
#ifdef SKIP_ASM
void cRider::checkObjectCollisions(const t4Vector* oldPos)
{
    tIntersectInfo info;
    tCollideInfo collide;
    if (getControlState() == 9) {
        return;
    }
    checkRailBodyCollisions();
    cWorldRider test(SphereTree, true);
    float depth = objectIntersect(test, info);
    if (depth >= 0.0f) {
        if (isGroundNormalValid()) {
            oldPos = &GroundNormal;
        }
        if (oldPos) {
            // Flatten the contact normal against the ground normal.
            t4Vector flat = info.Inorm - *oldPos * (info.Inorm * *oldPos);
            float length = ~flat;
            if (length < 0.001f) {
                info.Inorm = *oldPos;
            } else {
                info.Inorm = flat / length;
            }
        } else if (getMotionState() == 4) {
            const t4Vector& up = RiderHandler->RailNorm;
            if (info.Inorm * up > 0.0f) {
                info.Inorm = up;
            } else {
                info.Inorm = -up;
            }
        }
        float speed = (-info.Inorm) * (Velocity - info.Ivel) >= 0.0f ? (-info.Inorm) * (Velocity - info.Ivel) : 0.0f;
        collide.Pos = info.Ipos;
        collide.Direct = !Velocity;
        collide.Reflect = info.Inorm;
        collide.Vel = speed;
        if (info.Inst->m_pCollideRecord->meshCollide(info.Mesh).Flags & 2 && !(info.Inst->m_iFlags & 0x2000)) {
            CollideIntersectInfo = info;
            CollideInfo = collide;
        }
        if (info.Inst->m_pCollideRecord->meshCollide(info.Mesh).Flags & 1) {
            doObjectCollision(info.Inst, collide, info, depth);
        }
        if (!(info.Inst->m_iFlags & 0x2000)) {
            gSSXAudio->CollisionSound(this, info.Inst, info.Mesh);
        }
    }
    gCamTriggerMan.checkCollisions(*this);
}
#endif

INCLUDE_ASM("ai/ridercollide", doObjectCollision__6cRiderP15tInstanceRecordRC12tCollideInfoRC14tIntersectInfof);
#ifdef SKIP_ASM
// 90.26%: see docs/problematic_functions.md.
// Reacts to hitting a collision mesh of an instance: pushes the rider out, works out how much of its speed the hit
// absorbs (from the mesh's mass and elasticity) and either bounces off, lands into the air or reports a plain
// collision.
void cRider::doObjectCollision(tInstanceRecord* instance, const tCollideInfo& collide, const tIntersectInfo& info,
                               float depth)
{
    if (getControlState() == CS_Reset) {
        return;
    }
    const tMeshCollideRecord& meshRecord = instance->m_pCollideRecord->meshCollide(info.Mesh);
    float elasticity = 0.0f;
    if (0.0f <= meshRecord.Elasticity) {
        elasticity = EA::Math::fMin(meshRecord.Elasticity, 1.0f);
    }
    float mass = meshRecord.Mass;
    if (mass == 0.0f) {
        doBump(collide, true);
        return;
    }
    float closing = 0.0f;
    if (0.0f <= info.Inorm * (info.Ivel - Velocity)) {
        closing = info.Inorm * (info.Ivel - Velocity);
    }
    float impulse;
    cInstanceNode* node = instance->m_pActiveNode;
    if (!node || node->shouldRebound()) {
        moveFromCollision(info.Inorm * (depth * 1.1f));
        if (closing < 0.0f) {
            closing = 0.0f;
        }
        float bounce = elasticity * closing;
        float extra = (1.0f / 0.018f);
        if ((1.0f / 0.018f) <= bounce) {
            extra = EA::Math::fMin(bounce, 5.3f);
        }
        impulse = closing + extra;
        if (getMotionState() == MS_Ground) {
            turnFromCollision(info);
        }
        updateOrientationImplicit();
    } else {
        float inverse = 1.0f / (100.0f / mass + 1.0f);
        float scaledClosing = closing * inverse;
        float scaledLoss = (1.0f - elasticity) * inverse;
        impulse = EA::Math::fSqrt(EA::Math::fMax(scaledClosing * scaledClosing - scaledLoss, 0.0f)) - scaledClosing;
    }
    float upDot = RiderRoot.getZAxis() * info.Inorm;
    if (getMotionState() == MS_Air || (getMotionState() == MS_Wipeout && *reinterpret_cast<const int*>(reinterpret_cast<const char*>(RiderHandler) + 0x30) == 1)) {
        if (~Velocity < (1.0f / 0.0011999999f)) {
            float add = 2.5f - upDot;
            if (0.2f <= info.Inorm.z) {
                add *= info.Inorm.z;
            } else {
                add *= 0.2f;
            }
            AirBounceyFactor += add;
        }
    }
    int category = RiderAnim->getCurrentAnimCategory(kSEQR_Body);
    if (getMotionState() == MS_Air && (category == kANCAT_IntoAir || category == kANCAT_AirCycle ||
                                       category == kANCAT_OutOfAir || category == kANCAT_AirAdj) &&
        0.3f < upDot) {
        t4Vector away = (Velocity - info.Ivel) + info.Inorm * closing;
        float awaySpeed = ~away;
        float kept = EA::Math::fMax((1.0f / 0.0036f), impulse - closing);
        float scale;
        if (awaySpeed <= 1.3f) {
            scale = (awaySpeed + 1.9f) * 0.5f / 1.3f;
        } else {
            scale = (awaySpeed + 1.9f) * 0.5f / awaySpeed;
        }
        away *= scale;
        Velocity = away + info.Inorm * kept;
        vibrationBump(closing);
        if (RiderAnim->getCurrentAnimID(kSEQR_Body) != static_cast<tAIAnimID>(0x10C) ||
            0.2f < RiderAnim->getCurrentAnimFramePercent(kSEQR_Body)) {
            SurfaceType = static_cast<eSurfaceType>(0);
            flagEventLand(false, static_cast<eRailslideMode>(0), static_cast<ePressMode>(0), info, impulse);
            RiderMetrix->evTakeoff(IsRidingFakie != IsGoofyStance, false);
            setControlState(CS_Void);
            setControlState(CS_Spin);
            RiderAnim->play(static_cast<tAIAnimID>(0x10C), true, -1.0f);
        }
        AirPredictor->startLaunchIntoAir(getPosition(), getVelocity(), TerminalVelocity);
        return;
    }
    Velocity += info.Inorm * impulse;
    reactToCollision(collide, static_cast<eSurfaceType>(info.Stype));
}
#endif

INCLUDE_ASM("ai/ridercollide", reactToCollision__6cRiderRC12tCollideInfo12eSurfaceType);
#ifdef SKIP_ASM
// 94.08%: see docs/problematic_functions.md.
// Picks the wipeout animation for a hit: from which side of the rider the surface is on (the rider's axes against
// the collision normal), how hard it hit and the speed; a hit too soft for any animation bumps instead.
void cRider::reactToCollision(const tCollideInfo& collide, eSurfaceType surface)
{
    if (getControlState() == CS_Reset) {
        return;
    }
    float closing = EA::Math::fMax(collide.Reflect * LastImpactNormal, 0.0f);
    NormalDivergence += 1.0f - closing;
    LastImpactNormal = collide.Reflect;
    if (surface != eST_Undefined && SSXApp->getGame()->getSurfPropCache()->getSurfData(surface)->IsResetSurface) {
        checkForReset(false, eAR_ResetSurface);
        return;
    }
    vibrationBump(collide.Vel);
    if (getMotionState() == MS_Wipeout) {
        if (*reinterpret_cast<int*>(reinterpret_cast<char*>(RiderHandler) + 0x30) == 1) {
            AirPredictor->startLaunchIntoAir(getPosition(), getVelocity(), TerminalVelocity);
        }
        *reinterpret_cast<int*>(reinterpret_cast<char*>(RiderHandler) + 0x314) = 1;
        *reinterpret_cast<t4Vector*>(reinterpret_cast<char*>(RiderHandler) + 0x320) = Velocity;
        return;
    }
    if (getMotionState() == MS_Air) {
        AirPredictor->startLaunchIntoAir(getPosition(), getVelocity(), TerminalVelocity);
    }
    int anim = 0x1B6;
    float side = RiderRoot.getXAxis() * collide.Reflect;
    float front = RiderRoot.getYAxis() * collide.Reflect;
    float up = RiderRoot.getZAxis() * collide.Reflect;
    float height = (collide.Pos - RiderRoot.getOffset()) * RiderRoot.getZAxis();
    int category = RiderAnim->getCurrentAnimCategory(kSEQR_Body);
    if (getControlState() != CS_Handplant) {
        if (getMotionState() == MS_Air && collide.Reflect.z > 0.8f) {
            if (static_cast<unsigned int>(category - 0x14) < 2) {
                anim = 0x169;
            } else if (EA::Math::fAbs(side) < EA::Math::fAbs(front) && EA::Math::fAbs(up) < EA::Math::fAbs(front)) {
                anim = front < 0.0f ? 0x162 : 0x163;
            } else if (EA::Math::fAbs(side) < EA::Math::fAbs(up) && EA::Math::fAbs(front) < EA::Math::fAbs(up)) {
                if (up < 0.0f) {
                    anim = 0x15E;
                } else if (static_cast<unsigned int>(category - 0x12) < 2) {
                    anim = 0x15F;
                }
            } else {
                anim = side < 0.0f ? 0x165 : 0x164;
            }
        } else if (getMotionState() == MS_Air) {
            if (EA::Math::fAbs(side) < EA::Math::fAbs(front) && EA::Math::fAbs(up) < EA::Math::fAbs(front)) {
                if (collide.Vel > 0.12f) {
                    if (front < 0.0f) {
                        float speed = ~Velocity;
                        unsigned int r;
                        if (height < 60.0f) {
                            r = speed > kHighSpeedCollideThresh ? 99 : AIrand() % 3;
                        } else if (speed > kHighSpeedCollideThresh) {
                            r = AIrand() % 6;
                        } else {
                            r = AIrand() % 3;
                        }
                        if (r == 99) {
                            anim = 0x156;
                        } else if (r == 0) {
                            anim = 0x15B;
                        } else if (r == 1) {
                            anim = 0x157;
                        } else if (r == 2) {
                            anim = 0x158;
                        } else if (r == 3) {
                            anim = 0x15A;
                        } else {
                            anim = 0x159;
                        }
                    } else {
                        anim = (AIrand() & 1) ? 0x155 : 0x154;
                    }
                }
            } else if (EA::Math::fAbs(side) < EA::Math::fAbs(up) && EA::Math::fAbs(front) < EA::Math::fAbs(up)) {
                if (up < 0.0f) {
                    anim = 0x15E;
                } else if (static_cast<unsigned int>(category - 0x12) < 4) {
                    anim = 0x15F;
                }
            } else if (collide.Vel > 0.13f) {
                anim = side < 0.0f ? 0x153 : 0x152;
            }
            if (anim != 0x1B6 && static_cast<unsigned int>(category - 0x14) < 2) {
                anim = 0x169;
            }
        } else {
            float scale = bracket(0.2f, getUp().z + 1.0f - EA::Math::fAbs(collide.Reflect.z), 1.4f);
            if (EA::Math::fAbs(side) < EA::Math::fAbs(front) && EA::Math::fAbs(up) < EA::Math::fAbs(front)) {
                if (scale * 1388.8809f < collide.Vel) {
                    if (front < 0.0f) {
                        float speed = ~Velocity;
                        unsigned int r;
                        if (height < 60.0f) {
                            r = speed > kHighSpeedCollideThresh ? 99 : AIrand() % 3;
                        } else if (speed > kHighSpeedCollideThresh) {
                            r = AIrand() % 6;
                        } else {
                            r = AIrand() % 3;
                        }
                        if (r == 99) {
                            anim = 0x14C;
                        } else if (r == 0) {
                            anim = 0x14E;
                        } else if (r == 1) {
                            anim = 0x14F;
                        } else if (r == 2) {
                            anim = 0x151;
                        } else if (r == 3) {
                            anim = 0x14D;
                        } else {
                            anim = 0x150;
                        }
                    } else {
                        anim = (AIrand() & 1) ? 0x14B : 0x14A;
                    }
                }
            } else if (!(EA::Math::fAbs(side) < EA::Math::fAbs(up) && EA::Math::fAbs(front) < EA::Math::fAbs(up))) {
                if (scale * 2083.2273f < collide.Vel) {
                    anim = side < 0.0f ? 0x149 : 0x148;
                }
            }
        }
    }
    if (anim == 0x1B6) {
        doBump(collide, true);
    } else {
        flagEventWipeout(static_cast<tAIAnimID>(anim), false, surface, collide);
    }
}
#endif

INCLUDE_ASM("ai/ridercollide", moveFromCollision__6cRiderRC8t4Vector);
#ifdef SKIP_ASM
void cRider::moveFromCollision(const t4Vector& offset)
{
    Orientation.P += offset;
    ResolveOffset += offset;
    SphereTree->ApplyOffset(offset);
    BoundBox.MinPoint += offset;
    BoundBox.MaxPoint += offset;
}
#endif

INCLUDE_ASM("ai/ridercollide", turnFromCollision__6cRiderRC14tIntersectInfo);
#ifdef SKIP_ASM
void cRider::turnFromCollision(const tIntersectInfo& info)
{
    t4Vector side = !(getUp() % info.Inorm);
    t4Vector forward = getUp() % side;
    float x = getFront() * forward;
    float y = getFront() * side;
    float angle = EA::Math::fATan2(y, x);
    float maxAngle = deg2rad(110.0f);
    float maxTurn = deg2rad(20.0f);
    float turn;
    if (angle > 0.0f) {
        turn = bracket(0.0f, maxAngle - angle, maxTurn);
    } else {
        turn = bracket(-maxTurn, -maxAngle - angle, 0.0f);
    }
    if (turn != 0.0f) {
        static_cast<tquat&>(Orientation.Q).rotate(getUp(), -turn);
    }
}
#endif

INCLUDE_ASM("ai/ridercollide", updateCollideInfo__6cRider);
#ifdef SKIP_ASM
void cRider::updateCollideInfo()
{
    SphereTree->Update();
}
#endif

INCLUDE_ASM("ai/ridercollide", checkRailBoardCollisions__6cRider);
#ifdef SKIP_ASM
// 90.42%: see docs/problematic_functions.md.
// Lands the board on a rail it touches: picks the slide mode from the board's angle to the rail, fires the land
// events and hands over to the railslide motion and control.
bool cRider::checkRailBoardCollisions()
{
    tIntersectInfo info;
    if (!isRailLandSuccess(info)) {
        return false;
    }
    float vel = Velocity * info.Inorm;
    if (vel < 0.0f) {
        vel = -vel;
        info.Inorm *= -1.0f;
    }
    if (!(vel <= 1.01f)) {
        vel = 1.01f;
    }
    float speed = ~Velocity;
    if (!(speed <= vel)) {
        speed = vel;
    }
    t4Vector oldVelocity = Velocity;
    Velocity = info.Inorm * speed;
    Velocity.z *= 0.1f;
    t4Vector delta = Velocity - oldVelocity;
    if (info.Inst && info.Inst->m_pActiveNode) {
        info.Inst->m_pActiveNode->applyForce(info, delta * -1.0f);
    }
    const tPose& board = AnimModel->getSkelPose()[BoardRootSkelIndex];
    t4Vector xAxis = static_cast<const tquat&>(board.Q).getXAxis();
    t4Vector zAxis = static_cast<const tquat&>(board.Q).getZAxis();
    float x = xAxis * info.Inorm;
    float y = zAxis * info.Inorm;
    float angle;
    if (x == 0.0f) {
        if (y == 0.0f) {
            angle = y;
        } else if (0.0f <= y) {
            angle = 1.5707963f;
        } else {
            angle = -1.5707963f;
        }
    } else {
        angle = EA::Math::fATan(y / x);
        if (x < 0.0f) {
            if (0.0f < y) {
                angle += 3.1415927f;
            } else {
                angle -= 3.1415927f;
            }
        }
    }
    int oldMode = RailslideMode;
    if (getControlState() == CS_BoardPress) {
        if (IsRidingFakie) {
            RailslideMode = kRSM_Fakie;
        } else {
            RailslideMode = kRSM_Riding;
        }
    } else if (PressMode != kPM_None) {
        if (EA::Math::fAbs(angle) > deg2rad(90.0f)) {
            RailslideMode = kRSM_Fakie;
        } else {
            RailslideMode = kRSM_Riding;
        }
    } else if (getControlState() == CS_UberGrind) {
        RailslideMode = kRSM_FS;
    } else {
        t4Vector yAxis = static_cast<const tquat&>(board.Q).getYAxis();
        float across = yAxis * info.Inorm;
        if (across < 0.0f) {
            RailslideMode = y < 0.0f ? kRSM_BS : kRSM_FS;
        } else if (EA::Math::fAbs(angle) > deg2rad(150.0f)) {
            RailslideMode = kRSM_Fakie;
        } else if (EA::Math::fAbs(angle) < deg2rad(30.0f)) {
            RailslideMode = kRSM_Riding;
        } else if (angle < deg2rad(-30.0f)) {
            RailslideMode = kRSM_BS;
        } else {
            RailslideMode = kRSM_FS;
        }
    }
    SurfaceType = static_cast<eSurfaceType>(info.Stype);
    if (getMotionState() == MS_Air) {
        flagEventLand(false, static_cast<eRailslideMode>(RailslideMode), PressMode, info, speed);
    } else {
        flagEventBoostPowerUp(RiderMetrix->evLand(IsRidingFakie != IsGoofyStance, false, RailslideMode, PressMode), 1);
    }
    gSSXAudio->SetRailSurface(info.Stype);
    setMotionState(MS_Railslide);
    if (getControlState() == CS_Cruise || getControlState() == CS_NaturalAir || getControlState() == CS_Spin ||
        getControlState() == CS_Handplant) {
        bool fromAir = getControlState() == CS_Spin || getControlState() == CS_NaturalAir;
        setControlState(CS_Void);
        doRailslideModeOrientation();
        if (PressMode != kPM_None) {
            RiderAnim->play(PressMode == kPM_Nose ? static_cast<tAIAnimID>(0x1A) : static_cast<tAIAnimID>(0x22), false,
                            -1.0f);
            setControlState(CS_BoardPress);
        } else {
            RiderHandler->cRailslideControl::playGainFocusAnim(fromAir);
            setControlState(CS_Railslide);
        }
    } else if (oldMode != RailslideMode) {
        if (oldMode == kRSM_FS) {
            rotateOrientation(getUp(), 1.5707963f);
            RiderAnim->changeHeadingOffset(1.5707963f);
            RiderAnim->setHeadingOffset(0.0f);
        } else if (oldMode == kRSM_BS) {
            rotateOrientation(getUp(), -1.5707963f);
            RiderAnim->changeHeadingOffset(-1.5707963f);
            RiderAnim->setHeadingOffset(0.0f);
        }
        doRailslideModeOrientation();
    }
    RiderHandler->cRailslideMotion::setCrookedAngle(info.Inorm);
    return true;
}
#endif

INCLUDE_ASM("ai/ridercollide", checkRailBodyCollisions__6cRider);
#ifdef SKIP_ASM
// Off a rail, a rail within reach of the hips pushes the body away from it, unless the board could land on it.
bool cRider::checkRailBodyCollisions()
{
    if (getMotionState() == MS_Railslide) {
        return false;
    }
    tPose& pose = AnimModel->getSkelPose()[HipSkelIndex];
    t4Vector axis = static_cast<tquat&>(pose.Q).getYAxis();
    tIntersectInfo info;
    if (!OverlapList->splineIntersect(pose.P, &info, 1, 300.0f)) {
        return false;
    }
    float speed = ~Velocity;
    if (speed > 0.001f) {
        if ((info.Ipos - pose.P) * Velocity < speed * -0.2f) {
            return false;
        }
    }
    t4Vector delta = info.Ipos - pose.P;
    float along = bracket(-50.0f, axis * delta, 50.0f);
    if (~(pose.P + along * axis - info.Ipos) > 50.0f) {
        return false;
    }
    tIntersectInfo landInfo;
    if (isRailLandSuccess(landInfo)) {
        return false;
    }

    float vel = Velocity * info.Inorm;
    if (vel < 0.0f) {
        vel = -vel;
        info.Inorm *= -1.0f;
    }
    if (info.Inst && info.Inst->m_pActiveNode) {
        info.Inst->m_pActiveNode->updateIntersectInfo(info);
    }
    tCollideInfo collide;
    collide.Pos = info.Ipos;
    collide.Direct = !Velocity;
    collide.Vel = vel;

    t4Vector push = pose.P - info.Ipos;
    push -= info.Inorm * (push * info.Inorm);
    if (isGroundNormalValid()) {
        push -= GroundNormal * (push * GroundNormal);
    }
    float length = ~push;
    if (length < 0.001f) {
        push = info.Inorm;
    } else {
        push /= length;
    }
    collide.Reflect = push;
    float depth = delta * push;
    if (depth < 50.0f) {
        moveFromCollision(push * (50.0f - depth));
    }

    t4Vector oldVelocity = Velocity;
    Velocity += push * ((push * (info.Ivel - Velocity) >? 0.0f) + kph2cps(2.0f));
    t4Vector force = (oldVelocity - Velocity) * static_cast<float>(SSXApp->getTimerHz());
    if (info.Inst && info.Inst->m_pActiveNode) {
        info.Inst->m_pActiveNode->applyForce(info, force);
    }
    if (getMotionState() == MS_Ground) {
        info.Inorm = push;
        turnFromCollision(info);
        updateOrientationImplicit();
    }
    reactToCollision(collide, static_cast<eSurfaceType>(info.Stype));
    return true;
}
#endif

INCLUDE_ASM("ai/ridercollide", checkHandplantCollisions__6cRiderb);
#ifdef SKIP_ASM
bool cRider::checkHandplantCollisions(bool unknown)
{
    RiderHandler->setCheatInput(2);
    if (getMotionState() == MS_Air) {
        if (Velocity.z < -555.55554f) {
            return false;
        }
        if (RiderRoot.getZAxis().z < 0.0f) {
            return false;
        }
        tAIAnimCategoryID category = RiderAnim->getCurrentAnimCategory(kSEQR_Body);
        if (category >= kANCAT_Grab && category <= kANCAT_Uber) {
            return false;
        }
    }

    float speed = ~Velocity;
    t4Vector direction;
    if (speed > 27.777779f) {
        direction = Velocity / speed;
    } else {
        direction = getFront();
    }

    tIntersectInfo info;
    t4Vector point = Orientation.P + direction * 300.0f;
    if (!OverlapList->splineIntersect(point, &info, 2, 300.0f)) {
        return false;
    }
    if (EA::Math::fAbs(info.Inorm.z) > 0.9f) {
        return false;
    }
    if (~(info.Ipos - point) > 300.0f) {
        return false;
    }
    if ((info.Ipos - Orientation.P) * Velocity < 0.0f) {
        return false;
    }

    float enterSec = bracket(0.5f, 1388.8889f / (speed >? 277.77777f), 1.5f) * 0.5f;
    if (info.Inorm * Velocity < 0.0f) {
        info.Inorm *= -1.0f;
    }
    setControlState(CS_Void);
    RiderHandler->cHandplantMotion::init(enterSec, info);
    RiderHandler->cHandplantControl::init(enterSec, info, RiderHandler->isToeside());
    setControlState(CS_Handplant);
    setMotionState(MS_Handplant);
    return true;
}
#endif

INCLUDE_ASM("ai/ridercollide", checkOpponentCollisions__6cRider);
#ifdef SKIP_ASM
void cRider::checkOpponentCollisions()
{
    bool busy = false;
    float mass = getMass();
    if (RiderAnim->getCurrentAnimCategory(static_cast<tAIAnimSequencerID>(1)) != 13
        || RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(1))->isEventSet(1)
        || !RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(1))->isEventSet(0)) {
        busy = true;
    }
    for (int i = 0; i < 6; i++) {
        if (!Opponents[i].IsValid) {
            continue;
        }
        cRider* other = SSXApp->getGame()->getAI()->getRider(i);
        if (other->Actor) {
            continue;
        }
        tOpponentInfo& mine = other->Opponents[AIIndex];
        if (mine.OverlapTick < AITick()) {
            tOpponentInfo& theirs = Opponents[other->AIIndex];
            theirs.OverlapTick = AITick();
            mine.OverlapTick = AITick();
            t4Vector direction;
            t4Vector position;
            if (SphereTree->IsRiderCollision(*other->SphereTree, direction, position)) {
                float otherMass = other->getMass();
                t4Vector selfPush = direction * -0.55f;
                t4Vector otherPush = direction * 0.55f;
                if (isGroundNormalValid()) {
                    selfPush -= GroundNormal * (selfPush * GroundNormal);
                }
                if (other->isGroundNormalValid()) {
                    otherPush -= other->GroundNormal * (otherPush * other->GroundNormal);
                }
                moveFromCollision(selfPush);
                other->moveFromCollision(otherPush);
                if (theirs.CollideTick < AITick() - 3) {
                    t4Vector normal = !direction;
                    float impulse = ((other->Velocity * normal) - (Velocity * normal)) / (mass + otherMass);
                    doOpponentCollision(other, otherMass * impulse, normal, false);
                    other->doOpponentCollision(this, -mass * impulse, normal, false);
                    theirs.CollideTick = AITick();
                    mine.CollideTick = AITick();
                }
            }
        }
        if (busy) {
            continue;
        }
        if (mine.PunchTick >= AITick() - 3) {
            continue;
        }
        if (other->RiderAnim->getCurrentAnimCategory(static_cast<tAIAnimSequencerID>(1)) == 3
            && other->RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(1))->isEventSet(0)
            && !other->RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(1))->isEventSet(1)) {
            continue;
        }
        t4Vector toOther = other->Orientation.P - Orientation.P;
        float distance = ~toOther;
        if (distance > 150.0f || distance < 0.001f) {
            continue;
        }
        t4Vector direction = toOther / distance;
        if (!(direction * PunchVect > 0.0f)) {
            continue;
        }
        cBEStatInterface* stats = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
        float striking = stats->getStrikingAttrib(AIIndex, mForcedAttribLevel);
        float speed = ~Velocity;
        float strength = (striking * 3.0001144f + 1.0f) * (PunchStrength + 0.5f) * 599.974f;
        if (0.001f < speed) {
            direction = direction * 0.5f + Velocity * (0.5f / speed);
        }
        other->doOpponentCollision(this, strength, direction, true);
        mine.PunchTick = AITick();
    }
}
#endif

INCLUDE_ASM("ai/ridercollide", doOpponentCollision__6cRiderP6cRiderfR8t4Vectorb);
#ifdef SKIP_ASM

void cRider::doOpponentCollision(cRider* opponent, float impulse, t4Vector& direction, bool isPunch)
{
    if (getControlState() == 10) {
        return;
    }
    float absImpulse = EA::Math::fAbs(impulse);
    float clamped = bracket(-kph2cps(20.0f), impulse, kph2cps(20.0f));
    t4Vector push = direction * clamped;
    if (isGroundNormalValid()) {
        t4Vector slide = push - GroundNormal * (push * GroundNormal);
        Velocity += slide;
    } else {
        Velocity += push;
        if (getMotionState() == MS_Air || (getMotionState() == MS_Wipeout && RiderHandler->WipeoutMotionState == cWipeoutMotionState::kWMS_Air)) {
            AirPredictor->startLaunchIntoAir(getPosition(), getVelocity(), TerminalVelocity);
            if (direction * getUp() * clamped > 0.0f) {
                absImpulse = 0.0f;
            }
        }
    }
    if (getMotionState() == 2) {
        return;
    }
    if (getControlState() == 9) {
        return;
    }
    if (absImpulse < 39.99532699584961f) {
        return;
    }
    tCollideInfo collide;
    collide.Pos = Orientation.P + direction * Opponents[opponent->AIIndex].XYDist;
    collide.Direct = !Velocity;
    collide.Reflect = direction;
    collide.Vel = clamped;
    if ((reinterpret_cast<int&>(cBERules::mRules.MyRules) >> 5) & 1) { // NoKnockdowns (bit 5); retail tests the rule word with sra/andi
        absImpulse = 599.9739990234375f;
    }
    if (absImpulse > 599.9739990234375f) {
        float dx = RiderRoot.getXAxis() * direction;
        float dy = RiderRoot.getYAxis() * direction;
        float dz = RiderRoot.getZAxis() * direction;
        tAIAnimID anim;
        if (EA::Math::fAbs(dx) < EA::Math::fAbs(dy) && EA::Math::fAbs(dz) < EA::Math::fAbs(dy)) {
            if (dy < 0.0f) {
                unsigned int pick;
                if (~Velocity > kHighSpeedCollideThresh) {
                    pick = AIrand() % 6;
                } else {
                    pick = AIrand() % 3;
                }
                if (pick == 0) {
                    anim = static_cast<tAIAnimID>(334);
                } else if (pick == 1) {
                    anim = static_cast<tAIAnimID>(335);
                } else if (pick == 2) {
                    anim = static_cast<tAIAnimID>(337);
                } else if (pick == 3) {
                    anim = static_cast<tAIAnimID>(333);
                } else {
                    anim = static_cast<tAIAnimID>(336);
                }
            } else {
                anim = (AIrand() & 1) == 0 ? static_cast<tAIAnimID>(330) : static_cast<tAIAnimID>(331);
            }
        } else if (EA::Math::fAbs(dx) < EA::Math::fAbs(dz) && EA::Math::fAbs(dy) < EA::Math::fAbs(dz)) {
            anim = static_cast<tAIAnimID>(331);
        } else if (dx < 0.0f) {
            anim = static_cast<tAIAnimID>(329);
        } else {
            anim = static_cast<tAIAnimID>(328);
        }
        flagEventWipeout(anim, isPunch, static_cast<eSurfaceType>(0), collide);
        if (isPunch) {
            flagEventPunchKnockdown(opponent);
        } else {
            flagEventBumpKnockdown(opponent);
        }
    } else {
        doBump(collide, false);
        if (isPunch) {
            flagEventPunch(opponent);
        } else {
            flagEventBump(opponent);
        }
    }
}
#endif

INCLUDE_ASM("ai/ridercollide", doBump__6cRiderRC12tCollideInfob);
#ifdef SKIP_ASM
void cRider::doBump(const tCollideInfo& collide, bool playSound)
{
    if (getMotionState() != MS_Ground && getMotionState() != MS_Railslide) {
        return;
    }
    if (getControlState() == CS_BoardPress) {
        RiderHandler->forceExit();
    } else if (getControlState() != CS_Cruise && getControlState() != CS_Prewind &&
               getControlState() != CS_Railslide) {
        return;
    }

    bool spun = false;
    float ahead = getFront() * collide.Reflect;
    if (ahead > 0.70710677f) {
        RiderAnim->play(static_cast<tAIAnimID>(0x37), false, -1.0f);
    } else if (ahead < -0.70710677f) {
        RiderAnim->play(static_cast<tAIAnimID>(0x38), false, -1.0f);
    } else {
        float side = Transform.getXAxis() * collide.Reflect;
        if (IsRidingFakie) {
            side = -side;
        }
        if (collide.Vel < 1111.1111f && ~Velocity > 1388.8889f && getMotionState() != MS_Railslide) {
            if (EA::Math::fAbs(SpinAngVel) < 6.2831855f) {
                if (SpinAngVel < 0.0f) {
                    SpinAngVel += static_cast<int>(AIrand() % 3) * -3.1415927f;
                } else if (SpinAngVel > 0.0f) {
                    SpinAngVel += static_cast<int>(AIrand() % 3) * 3.1415927f;
                } else {
                    SpinAngVel += (static_cast<int>(AIrand() % 5) - 2) * 3.1415927f;
                }
            }
            RiderAnim->play(static_cast<tAIAnimID>(side < 0.0f ? 0x3A : 0x3C), false, -1.0f);
            spun = true;
        } else {
            RiderAnim->play(static_cast<tAIAnimID>(side < 0.0f ? 0x39 : 0x3B), false, -1.0f);
        }
    }

    if (playSound) {
        cAudioInterface::bxAudio()->func_002A0E70(this, spun);
    }
    setControlState(CS_Bump);
}
#endif

INCLUDE_ASM("ai/ridercollide", isRailBoardIntersect__6cRiderRC8t4VectorT1);
#ifdef SKIP_ASM
bool cRider::isRailBoardIntersect(const t4Vector& start, const t4Vector& end)
{
    tPose& pose = AnimModel->getSkelPose()[BoardRootSkelIndex];
    const t4Vector& axis = static_cast<tquat&>(pose.Q).getXAxis();
    t4Vector center = pose.P + ResolveOffset;
    float tolScale = RailBoardTolScale.Value;
    float tolerance = tolScale * 50.0f + (1.0f - tolScale) * 30.0f;
    float reach;
    if (PressMode == kPM_None) {
        reach = tolScale * 170.0f + (1.0f - tolScale) * 100.0f;
    } else {
        reach = tolScale * 170.0f + (1.0f - tolScale) * 50.0f;
    }

    float along = bracket(tolerance - reach, axis * (start - center), reach - tolerance);
    t4Vector delta = center + along * axis - start;
    float distance = ~delta;
    if (distance <= tolerance) {
        return true;
    }

    float dot = end * axis;
    float denom = 1.0f - dot * dot;
    if (denom < 0.001f) {
        return false;
    }

    t4Vector offset = (center - start) / denom;
    along = bracket(tolerance - reach, offset * (end * dot - axis), reach - tolerance);
    t4Vector point = center + along * axis;
    tIntersectInfo hit;
    if (!OverlapList->splineIntersect(point, &hit, 1, 300.0f)) {
        return false;
    }
    delta = point - hit.Ipos;
    distance = ~delta;
    return distance <= tolerance;
}
#endif

INCLUDE_ASM("ai/ridercollide", isRailLandSuccess__6cRiderR14tIntersectInfo);
#ifdef SKIP_ASM
bool cRider::isRailLandSuccess(tIntersectInfo& info)
{
    if (getMotionState() != 0 && getMotionState() != 1) {
        return false;
    }

    tPose& pose = AnimModel->getSkelPose()[BoardRootSkelIndex];
    t4Vector center = pose.P + ResolveOffset;
    if (!OverlapList->splineIntersect(center, &info, 1, 300.0f)) {
        return false;
    }

    float speed = ~Velocity;
    if (speed > 0.001f) {
        t4Vector delta = info.Ipos - center;
        if (delta * Velocity < speed * -0.2f) {
            return false;
        }
    }

    if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Grab) {
        if (!RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(2) &&
            RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(0)) {
            return false;
        }
    } else if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Tweak ||
               RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Uber) {
        if (!RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(2)) {
            return false;
        }
    }
    return isRailBoardIntersect(info.Ipos, info.Inorm);
}
#endif

INCLUDE_ASM("ai/ridercollide", isIntersecting__C6cRiderP15tInstanceRecord);
#ifdef SKIP_ASM
bool cRider::isIntersecting(tInstanceRecord* instance) const
{
    // Retail tests the first entry against Invalid() and the later ones against an unsigned literal.
    int i = 0;
    if (IntersectRIDList[0] != tResourceID::Invalid()) {
        do {
            if (IntersectRIDList[i] == instance->m_RID) {
                return true;
            }
            i++;
        } while (i < 64 && IntersectRIDList[i].m_ID != 0xFFFFFFFF);
    }
    return false;
}
#endif
