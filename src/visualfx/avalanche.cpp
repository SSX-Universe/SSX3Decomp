#ifdef SKIP_ASM
#pragma implementation "avalanche.h" // emits the header's vtables here, as before the header got #pragma interface
#endif
#include "common.h"
#include <string.h>
#include "visualfx/avalanche.h"
#include "object/particlenode.h"
#include "visualfx/renderstateman.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "intersect/worldsphere.h"
#include "intersect/bxnash.h"
#include "intersect/intersectinfo.h"
#include "bx/bxutil.h"
#include <stdlib.h>
#include "eamath.h"
#include "bx/memman.h"
#include "object/animobject.h"
#include "ai/ai.h"
#include "ai/dangerman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "camera/camera.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "replay/frameptr.h"
#include "ui/uivector.h"
#include <string.h>
#include "filesys.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include <stdio.h>

#ifdef SKIP_ASM
// The smaller of a and b, evaluating them again (retail recomputes the extents).
#define AVALANCHE_MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

int cAvalanche::m_Enable = 1;
int cAvalanche::m_Recalc = 0;
float cAvalanche::m_Brightness = 1.3f;
int cAvalanche::m_UseLightMapColour = 1;
int cAvalanche::m_UseEndColour = 0;
int cAvalanche::m_SquareLerp = 1;
int cAvalanche::m_Save = 0;
int cAvalanche::m_Load = 0;
float cAvalanche::m_MinImpactVelocity = 36.0f;
int cAvalanche::m_RenderEmitters = 1;
int cAvalanche::m_RenderLines = 0;
int cAvalanche::m_Trigger = 0;
int cAvalanche::m_Update = 1;
float cAvalanche::m_UpdateTimeStep = 0.009f;
float cAvalanche::m_RotationalVelocityScale = 7.0f;
float cAvalanche::m_RandomBounceChance = 0.2f;
float cAvalanche::m_RandomBounceVelocityScaleXY = 15.0f;
float cAvalanche::m_RandomBounceVelocityScaleZ = 85.0f;
float cAvalanche::m_RandomBounceVelocityScale = 1.0f;
int cAvalanche::m_AvalancheId = 0;
float cAvalanche::m_Gravity = 9.0f;
float cAvalanche::m_VelocityDamping = 0.0f;
float cAvalanche::m_NormalVelocityScale = 0.3f;
float cAvalanche::m_ForwardVelocityScale = 1.0f;
float cAvalanche::m_NormalToForwardScale = 1.0f;
float cAvalanche::m_MaxVelocity = 7e+01f;
float cAvalanche::m_Damping = 0.05f;
int cAvalanche::m_NumParticles = 1;
float cAvalanche::m_DefaultSize = 1.8e+02f;
float cAvalanche::m_PatchColourScale = 1.0f;
float cAvalanche::m_PatchColourScale2 = 1.0f;
float cAvalanche::m_Seed = 2.0f;
tAvalanche* cAvalanche::m_avalancheList = 0;
void* cAvalanche::m_filedata = 0;
bool cAvalanche::m_fileDataDeleteable = false;
bool cAvalanche::m_resolved = false;
int cAvalanche::m_numNodes = 0;
bool cAvalanche::m_badCookie = false;
// Sub-steps per frame (2). PSP name: a static of tAvalancheNode::calculate there, computed on first use.
int subIterations = 2;
// Whether static-object hits bounce the node (0). PSP name: a bool static of tAvalancheNode::calculate there.
int bounceOffObjects = 0;
#ifndef SKIP_ASM
char D_004A3AD0[] = "xav";
char D_004A3AD8[] = "sav";
char D_004A3AE0[] = "gav";
char D_004A3AE8[] = "buffer";
char D_004A3AF0[] = "%s.%s";
#endif

tAvalancheNode* cAvalanche::m_nodeList[256];
tActiveAvalanche cAvalanche::m_activeAvalanches[16];

INCLUDE_ASM("visualfx/avalanche", setPositionOffset__25tAvalanchePackedFrameDatafff);
#ifdef SKIP_ASM
void tAvalanchePackedFrameData::setPositionOffset(float x, float y, float z)
{
    m_x = static_cast<int>(x);
    m_y = static_cast<int>(y);
    m_z = static_cast<int>(z);
}
#endif

INCLUDE_ASM("visualfx/avalanche", setColour__25tAvalanchePackedFrameDatafff);
#ifdef SKIP_ASM
void tAvalanchePackedFrameData::setColour(float r, float g, float b)
{
    r *= cAvalanche::m_Brightness;
    g *= cAvalanche::m_Brightness;
    b *= cAvalanche::m_Brightness;
    r = bracket(0.0f, r, 1.0f);
    g = bracket(0.0f, g, 1.0f);
    b = bracket(0.0f, b, 1.0f);
    m_r = static_cast<int>(r * 255.0f);
    m_g = static_cast<int>(g * 255.0f);
    m_b = static_cast<int>(b * 255.0f);
}
#endif

INCLUDE_ASM("visualfx/avalanche", setRotation__25tAvalanchePackedFrameDataffff);
#ifdef SKIP_ASM
void tAvalanchePackedFrameData::setRotation(float x, float y, float z, float s)
{
    m_rx = static_cast<int>(x * 127.0f);
    m_ry = static_cast<int>(y * 127.0f);
    m_rz = static_cast<int>(z * 127.0f);
    m_rs = static_cast<int>(s * 255.0f);
}
#endif

INCLUDE_ASM("visualfx/avalanche", _$_20tActiveAvalancheNode);
#ifdef SKIP_ASM
tActiveAvalancheNode::~tActiveAvalancheNode()
{
    m_emitter.purge(true);
}
#endif

INCLUDE_ASM("visualfx/avalanche", compareAvalancheCollisions__FPCvT0);
#ifdef SKIP_ASM
int compareAvalancheCollisions(const void* larg, const void* rarg)
{
    const tAvalancheCollision* left = static_cast<const tAvalancheCollision*>(larg);
    const tAvalancheCollision* right = static_cast<const tAvalancheCollision*>(rarg);
    if (left->m_time < right->m_time) {
        return -1;
    }
    if (right->m_time < left->m_time) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("visualfx/avalanche", compareAvalancheGroundCollisions__FPCvT0);
#ifdef SKIP_ASM
int compareAvalancheGroundCollisions(const void* larg, const void* rarg)
{
    const tAvalancheGroundCollision* left = static_cast<const tAvalancheGroundCollision*>(larg);
    const tAvalancheGroundCollision* right = static_cast<const tAvalancheGroundCollision*>(rarg);
    if (left->m_time < right->m_time) {
        return -1;
    }
    if (right->m_time < left->m_time) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("visualfx/avalanche", getFrameData__20tActiveAvalancheNodef);
#ifdef SKIP_ASM
// Where the node is at currTime: steps the last key frame along the packed history to the frame before
// currTime (from the start when time went back), then lerps toward the next frame. After a replay restore,
// the emitter is updated at each step on the way.
tAvalancheFrameData tActiveAvalancheNode::getFrameData(float currTime)
{
    calculateScale(currTime);
    tAvalancheNode* node = m_node;
    int keyFrame = static_cast<int>(currTime * 30.0f);
    float t = currTime * 30.0f - keyFrame;
    if (keyFrame >= static_cast<int>(node->m_life) - 1) {
        keyFrame = static_cast<int>(node->m_life) - 2;
        t = 1.0f;
    }
    float s = 1.0f - t;
    // The PSP compares directly; the named test is what gives retail's GCSE table size (docs/gcc_internals.md).
    bool moved = keyFrame != m_lastKeyFrame;
    if (moved) {
        if (keyFrame == 0) {
            m_lastKeyFrame = keyFrame;
            m_lastKeyFramePosition = m_node->m_start;
            m_lastKeyFrameRotation = t4Matrix::Identity;
        } else {
            if (keyFrame < m_lastKeyFrame) {
                m_lastKeyFrame = 0;
                m_lastKeyFramePosition = m_node->m_start;
                m_lastKeyFrameRotation = t4Matrix::Identity;
            }
            float time = 0.0f;
            while (m_lastKeyFrame != keyFrame) {
                if (m_updateEmitters) {
                    while (static_cast<int>(time * 30.0f) == m_lastKeyFrame) {
                        float frameTime = time * 30.0f;
                        int frame = static_cast<int>(frameTime);
                        float ft = frameTime - frame;
                        if (frame >= static_cast<int>(m_node->m_life) - 1) {
                            frame = static_cast<int>(m_node->m_life) - 2;
                            ft = 1.0f;
                        }
                        float fs = 1.0f - ft;
                        float last = m_node->m_life * (1.0f / 30.0f);
                        float nextTime = time + cAvalanche::m_UpdateTimeStep * m_node->m_speed < last
                                             ? time + cAvalanche::m_UpdateTimeStep * m_node->m_speed
                                             : last;
                        time = nextTime;
                        if (!(frameTime < m_node->m_life)) {
                            break;
                        }
                        t4Vector position = t4Vector(m_node->m_history[frame].m_x * ft * 2.0f, m_node->m_history[frame].m_y * ft * 2.0f,
                                                     m_node->m_history[frame].m_z * ft * 2.0f, 0.0f) +
                                            m_lastKeyFramePosition;
                        t4Vector colour =
                            t4Vector((m_node->m_history[frame].m_r * fs + m_node->m_history[frame + 1].m_r * ft) * (1.0f / 128.0f),
                                     (m_node->m_history[frame].m_g * fs + m_node->m_history[frame + 1].m_g * ft) * (1.0f / 128.0f),
                                     (m_node->m_history[frame].m_b * fs + m_node->m_history[frame + 1].m_b * ft) * (1.0f / 128.0f),
                                     m_emitterAlphaScale) *
                            cAvalanche::m_PatchColourScale2;
                        m_emitter.m_emitter.Cr0.Vector.W = m_emitterAlphaScale;
                        m_emitter.update(&position, &t4Vector::Zero, &colour, frameTime < m_node->m_life,
                                         1.0f / 60.0f);
                    }
                }
                m_lastKeyFramePosition +=
                    t4Vector(m_node->m_history[m_lastKeyFrame].m_x * 2.0f, m_node->m_history[m_lastKeyFrame].m_y * 2.0f, m_node->m_history[m_lastKeyFrame].m_z * 2.0f, 0.0f);
                m_lastKeyFrameRotation.preRotate(
                    t4Vector(!t3Vector(m_node->m_history[m_lastKeyFrame].m_rx * (1.0f / 127.0f), m_node->m_history[m_lastKeyFrame].m_ry * (1.0f / 127.0f),
                                       m_node->m_history[m_lastKeyFrame].m_rz * (1.0f / 127.0f)),
                             0.0f),
                    m_node->m_history[m_lastKeyFrame].m_rs * ((2.0f * EA::Math::kPi / 3.0f) * (1.0f / 255.0f)));
                m_lastKeyFrame++;
            }
            m_updateEmitters = 0;
        }
    }
    tAvalancheFrameData data;
    data.position =
        t4Vector(m_node->m_history[keyFrame].m_x * t * 2.0f, m_node->m_history[keyFrame].m_y * t * 2.0f,
                 m_node->m_history[keyFrame].m_z * t * 2.0f, 0.0f) +
        m_lastKeyFramePosition;
    data.colour = t4Vector((m_node->m_history[keyFrame].m_r * s + m_node->m_history[keyFrame + 1].m_r * t) * (1.0f / 128.0f),
                           (m_node->m_history[keyFrame].m_g * s + m_node->m_history[keyFrame + 1].m_g * t) * (1.0f / 128.0f),
                           (m_node->m_history[keyFrame].m_b * s + m_node->m_history[keyFrame + 1].m_b * t) * (1.0f / 128.0f), m_emitterAlphaScale) *
                  cAvalanche::m_PatchColourScale2;
    data.rotation = m_lastKeyFrameRotation;
    data.rotation.preRotate(
        t4Vector(!t3Vector(m_node->m_history[keyFrame].m_rx * (1.0f / 127.0f), m_node->m_history[keyFrame].m_ry * (1.0f / 127.0f),
                           m_node->m_history[keyFrame].m_rz * (1.0f / 127.0f)),
                 0.0f),
        t * (m_node->m_history[keyFrame].m_rs * (2.0f * EA::Math::kPi / 3.0f)) * (1.0f / 255.0f));
    return data;
}
#endif

INCLUDE_ASM("visualfx/avalanche", getColour__10cAvalancheP15tInstanceRecord);
#ifdef SKIP_ASM
t4Vector cAvalanche::getColour(tInstanceRecord* instance)
{
    tAvalancheNode* node = m_nodeList[instance->m_sRenderFlags >> 8];
    tActiveAvalancheNode* activeNode = node->m_activeNode;
    if (activeNode) {
        return t4Vector(activeNode->m_colour.Vector.W, activeNode->m_colour.Vector.X, activeNode->m_colour.Vector.Y,
                        activeNode->m_colour.Vector.Z);
    }
    tAvalanchePackedFrameData* history = node->m_history;
    if (history) {
        return t4Vector(1.0f, history->m_r * 0.0078125f, history->m_g * 0.0078125f, history->m_b * 0.0078125f)
            * m_PatchColourScale2;
    }
    return t4Vector::Origin;
}
#endif

INCLUDE_ASM("visualfx/avalanche", _$_10cAvalanche);
#ifdef SKIP_ASM
cAvalanche::~cAvalanche()
{
    reset();
    for (int i = 0; i < 64; i++) {
        m_activeNodes[i].m_emitter.purge(true);
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", init__10cAvalanche);
#ifdef SKIP_ASM
// The debug line and marker vertices (PSP names).
extern tBxVertex vertlist[2048];
extern tBxVertex collisionvertlist[64];

void cAvalanche::init()
{
    // Every other line vertex is black.
    for (int i = 0; i < 2048; i++) {
        vertlist[i].a = 255;
        int shade = (i & 1) ? 255 : 0;
        vertlist[i].r = shade;
        vertlist[i].g = shade;
        vertlist[i].b = shade;
        vertlist[i].one = 1.0f;
        vertlist[i].pad = 0.0f;
        vertlist[i].u = 0.0f;
        vertlist[i].v = 0.0f;
    }
    for (int j = 0; j < 32; j++) {
        collisionvertlist[j].a = 255;
        collisionvertlist[j].r = 255;
        collisionvertlist[j].g = 255;
        collisionvertlist[j].b = 0;
        collisionvertlist[j].one = 1.0f;
        collisionvertlist[j].pad = 0.0f;
        collisionvertlist[j].u = 0.0f;
        collisionvertlist[j].v = 0.0f;
    }
    m_numNodes = 0;
    memset(m_nodeList, 0, sizeof(m_nodeList));
}
#endif

INCLUDE_ASM("visualfx/avalanche", fixVelocity__14tAvalancheNodeR8t4Vector);
#ifdef SKIP_ASM
// An infinity or a quiet NaN.
// t4vect::x(), y() and z() in the PSP build: element references. As separate inlines they keep the address
// in its own register, as retail does.
static inline float& vecX(t4Vector& v) { return v.Vector.X; }
static inline float& vecY(t4Vector& v) { return v.Vector.Y; }
static inline float& vecZ(t4Vector& v) { return v.Vector.Z; }

static inline bool isBadFloat(const float& f)
{
    unsigned int bits = *reinterpret_cast<const unsigned int*>(&f);
    bool bad = false;
    if (bits == 0x7F800000 || bits == 0x7FC00000 || bits == 0xFF800000 || bits == 0xFFC00000) {
        bad = true;
    }
    return bad;
}

// PSP name.
static inline bool isBadVector(t4Vector& v)
{
    bool bad = false;
    if (isBadFloat(v.Vector.X) || isBadFloat(v.Vector.Y) || isBadFloat(v.Vector.Z) || isBadFloat(v.Vector.W)) {
        bad = true;
    }
    return bad;
}

// Limits the speed, and replaces a velocity that isn't a number.
void tAvalancheNode::fixVelocity(t4Vector& velocity)
{
    if (~velocity > cAvalanche::m_MaxVelocity) {
        velocity = !velocity * cAvalanche::m_MaxVelocity;
    }
    if (isBadVector(velocity)) {
        velocity = t4Vector(10.0f, 10.0f, 10.0f, 0.0f);
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", calculate__14tAvalancheNodeP10tAvalanche);
#ifdef SKIP_ASM

// Works out the node's path for its whole life: each frame of the history gets a position offset, a colour from the
// patch below it and a rotation. Hits on animated instances and on the ground are added to avalanche, and both
// lists are then padded and sorted by time.
void tAvalancheNode::calculate(tAvalanche* avalanche)
{
    cBXNash* nash = SSXApp->getGame()->getNash();
    setStartPosition(m_instance->m_fmTransform.getOffset());
    m_history = new ("AvaNodeHistory", 0, 0) tAvalanchePackedFrameData[static_cast<int>(m_life)];
    m_historyDeleteable = 1;
    memset(m_history, 0, 4);

    t4Vector rotation(0.0f, 0.0f, 0.0f, 1.0f);
    t4Vector axis = t4Vector::XAxis;
    float angle = 0.0f;
    t4Vector velocity = t4Vector::Zero;
    t4Vector position = m_start;
    int lastColourFrame = -1;
    tARGB lastColour;
    float gravity = cAvalanche::m_Gravity;
    t4Vector gravityVector(frand(-gravity * 0.05f, gravity * 0.05f), frand(-gravity * 0.05f, gravity * 0.05f),
                           gravity, 0.0f);

    for (int i = 0; i < m_life; i++) {
        t4Vector forward(0.0f, 0.0f, 0.0f, 0.4f);
        float radius;
        if (i <= m_life - m_fadeout) {
            radius = m_radius;
        } else {
            radius = m_radius * (m_life - i) / m_fadeout;
            if (radius > 0.0f) {
                radius = EA::Math::fSqrt(radius);
            }
        }
        // g++ min/max: retail uses min.s/max.s.
        radius = radius <? 280.0f;
        radius = radius >? 60.0f;
        t4Vector lastPosition = position;
        tARGB colour;
        tARGB lightMapColour;
        tIntersectInfo info;
        float hit = -1.0f;

        for (int j = 0; j < subIterations; j++) {
            velocity -= gravityVector;
            position = position + velocity;
            fixVelocity(velocity);
            rotation = axis;
            rotation.Vector.W = angle;

            const t4Vector& at = position;
            cWorldSphere sphere(at, radius, false);
            int hits = nash->staticObjectIntersect(sphere, info, true);
            if (hits > 0 && info.Inst) {
                if (avalanche->m_numCollisions < 32 && cInstanceNode::hasAnimationChannels(info.Inst)) {
                    int k;
                    for (k = 0; k < avalanche->m_numCollisions; k++) {
                        if (avalanche->m_collisions[k].m_inst == info.Inst) {
                            break;
                        }
                    }
                    if (k == avalanche->m_numCollisions) {
                        avalanche->m_collisions[k].m_time = i * (1.0f / 30.0f);
                        avalanche->m_collisions[avalanche->m_numCollisions].m_inst = info.Inst;
                        avalanche->m_numCollisions++;
                    }
                }
                if (bounceOffObjects) {
                    t4Vector normal = -(info.Inorm * (info.Inorm * velocity));
                    t4Vector along = velocity + normal;
                    t4Vector push = !along * (~normal * cAvalanche::m_NormalToForwardScale);
                    if (isBadVector(push)) {
                        push = t4Vector::Zero;
                    }
                    along += push;
                    velocity = along * cAvalanche::m_ForwardVelocityScale;
                    position = info.Ipos + info.Inorm * radius;
                    fixVelocity(velocity);
                    axis = !(velocity % info.Inorm);
                    axis.Vector.W = 0.0f;
                    if (isBadVector(axis)) {
                        angle = 0.0f;
                        axis = t4Vector::XAxis;
                    } else {
                        angle = cAvalanche::m_RotationalVelocityScale * ~velocity / (radius * (2.0f * EA::Math::kPi));
                    }
                    angle = angle <? 2.0f * EA::Math::kPi / 3.0f;
                }
            }

            cWorldSphere groundSphere(position, radius, false);
            hit = nash->terrainIntersect(groundSphere, info, 0);
            if (hit >= 0.0f && info.Stype != eST_Undefined) {
                if (EA::Math::fAbs(info.Inorm * velocity) > cAvalanche::m_MinImpactVelocity) {
                    avalanche->addGroundCollision(i, this);
                }
                if (getBaseType() == 0 && frand(1.0f) < cAvalanche::m_RandomBounceChance) {
                    t4Vector normal = -(info.Inorm * (info.Inorm * velocity));
                    forward = velocity + normal;
                    forward += !forward * (~normal * cAvalanche::m_NormalToForwardScale);
                    velocity = normal * cAvalanche::m_NormalVelocityScale + forward * cAvalanche::m_ForwardVelocityScale;
                    // Then a random push sideways and up from the ground.
                    t4Vector side = !(info.Inorm % forward);
                    if (isBadVector(side)) {
                        side = t4Vector::Zero;
                    }
                    velocity += side * frand(-cAvalanche::m_RandomBounceVelocityScaleXY,
                                             cAvalanche::m_RandomBounceVelocityScaleXY);
                    velocity += !info.Inorm * frandScaled(cAvalanche::m_RandomBounceVelocityScaleZ);
                    velocity *= cAvalanche::m_RandomBounceVelocityScale;
                } else {
                    t4Vector normal = -(info.Inorm * (info.Inorm * velocity));
                    forward = velocity + normal;
                    t4Vector push = !forward * (~normal * cAvalanche::m_NormalToForwardScale);
                    if (isBadVector(push)) {
                        push = t4Vector::Zero;
                    }
                    forward += push;
                    velocity = forward * cAvalanche::m_ForwardVelocityScale;
                }
                position = info.Ipos + info.Inorm * radius;
                velocity *= 1.0f - cAvalanche::m_VelocityDamping;
                fixVelocity(velocity);
                axis = !(velocity % info.Inorm);
                axis.Vector.W = 0.0f;
                if (isBadVector(axis)) {
                    angle = 0.0f;
                    axis = t4Vector::XAxis;
                } else {
                    angle = cAvalanche::m_RotationalVelocityScale * ~velocity / (radius * (2.0f * EA::Math::kPi));
                }
                angle = angle <? 2.0f * EA::Math::kPi / 3.0f;
            }
            velocity *= 1.0f - cAvalanche::m_VelocityDamping;
            fixVelocity(velocity);
        }

        if (hit >= 0.0f && info.Patch && cWorld::getTheWorld()->isValid(info.Patch)) {
            cRenderStateMan::calculatePatchColour(info.Patch, info.u, info.v, colour, lightMapColour);
            tARGB white(1.0f, 1.0f, 1.0f, 1.0f);
            colour = white - (white - colour) * cAvalanche::m_PatchColourScale;
            if (lastColourFrame == -1) {
                lastColour = colour;
                lastColourFrame = 0;
            }
            // Fill in the frames since the last patch colour by blending towards this one.
            tARGB blend = lastColour;
            for (int k = 0; k < i - lastColourFrame; k++) {
                float t = k / (i - static_cast<float>(lastColourFrame));
                blend = (colour - lastColour) * t + lastColour;
                m_history[lastColourFrame + k].setColour(blend.R, blend.G, blend.B);
            }
            lastColourFrame = i;
            m_history[i].setColour(colour.R, colour.G, colour.B);
            lastColour = colour;
        }

        m_history[i].setRotation(rotation.Vector.X, rotation.Vector.Y, rotation.Vector.Z, rotation.Vector.W * (3.0f / (2.0f * EA::Math::kPi)));
        // The history holds half the movement, limited to 120 units.
        t4Vector offset((vecX(position) - vecX(lastPosition)) / 2.0f, (vecY(position) - vecY(lastPosition)) / 2.0f,
                        (vecZ(position) - vecZ(lastPosition)) / 2.0f, 0.0f);
        if (~offset > 120.0f) {
            offset = !offset * 120.0f;
        }
        m_history[i].setPositionOffset(offset.Vector.X, offset.Vector.Y, offset.Vector.Z);
        // Carry on from the stored (rounded) position.
        position = lastPosition + t4Vector(m_history[i].m_x * 2.0f, m_history[i].m_y * 2.0f, m_history[i].m_z * 2.0f, 0.0f);
    }

    int k;
    for (k = avalanche->m_numCollisions; k < 32; k++) {
        avalanche->m_collisions[k].m_time = 999999.0f;
        avalanche->m_collisions[k].m_inst = 0;
    }
    for (k = avalanche->m_numGroundCollisions; k < 64; k++) {
        avalanche->m_groundCollisions[k].m_time = 0xFFFF;
        avalanche->m_groundCollisions[k].m_nodeId = 0;
    }
    qsort(avalanche->m_collisions, avalanche->m_numCollisions, sizeof(tAvalancheCollision),
          compareAvalancheCollisions);
    qsort(avalanche->m_groundCollisions, avalanche->m_numGroundCollisions, sizeof(tAvalancheGroundCollision),
          compareAvalancheGroundCollisions);
}
#endif

INCLUDE_ASM("visualfx/avalanche", calculateScale__20tActiveAvalancheNodef);
#ifdef SKIP_ASM
// Fades the node in and out over its life (30 frames a second). While fading out, the object shrinks with
// the square root of the fade; base type 2 nodes keep their scales.
void tActiveAvalancheNode::calculateScale(float currTime)
{
    tAvalancheNode* node = m_node;
    float frame = currTime * 30.0f;
    if (frame < node->m_fadein) {
        m_objectScale = 1.0f;
        m_emitterAlphaScale = frame / node->m_fadein;
        return;
    }
    if (frame < node->m_life - node->m_fadeout) {
        m_emitterAlphaScale = 1.0f;
        m_objectScale = 1.0f;
        return;
    }
    if (node->m_baseType != 2) {
        float fade = (node->m_life - frame) / node->m_fadeout;
        m_emitterAlphaScale = fade;
        m_objectScale = fade;
        if (fade > 0.0f) {
            m_objectScale = EA::Math::fSqrt(fade);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", update__20tActiveAvalancheNodef);
#ifdef SKIP_ASM
bool tActiveAvalancheNode::update(float currTime)
{
    if (!m_node) {
        return false;
    }
    currTime *= m_node->m_speed;
    tAvalancheFrameData data = getFrameData(currTime);

    if (currTime * 30.0f < m_node->m_life) {
        // Retail takes the two addresses the emitter needs as it copies.
        t4Vector& position = m_position;
        position = data.position;
        m_rotation = data.rotation;
        t4Vector& colour = m_colour;
        colour = data.colour;
        if (m_node->getBaseType() != 2 && m_node->m_hasEmitter) {
            m_emitter.m_emitter.Cr0.Vector.W = m_emitterAlphaScale;
            m_emitter.update(&position, &t4Vector::Zero, &colour, currTime < m_node->m_life, 1.0f / 60.0f);
        }
    } else if (m_node->getBaseType() != 2) {
        end(false);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("visualfx/avalanche", end__20tActiveAvalancheNodeb);
#ifdef SKIP_ASM
// Detaches from the node, deleting the node of its instance. Nodes of base type 2 only end when forced.
void tActiveAvalancheNode::end(bool forceEnd)
{
    if (m_node && (forceEnd || m_node->getBaseType() != 2)) {
        tInstanceRecord* instance = m_node->m_instance;
        if (instance && instance->m_pActiveNode) {
            delete instance->m_pActiveNode;
        }
        m_node->m_activeNode = 0;
        m_node = 0;
        m_emitter.reset();
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", buildArray__16tActiveAvalanche);
#ifdef SKIP_ASM
// Collects the nodes of the active list into an array.
void tActiveAvalanche::buildArray()
{
    int count = 0;
    tActiveAvalancheNode* node;
    for (node = m_activeNodeList; node; node = node->m_next) {
        count++;
    }
    m_activeNodeArray = new ("ActiveNodeArray", 0, 0) tActiveAvalancheNode*[count];
    count = 0;
    for (node = m_activeNodeList; node; node = node->m_next) {
        m_activeNodeArray[count++] = node;
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", update__16tActiveAvalanche);
#ifdef SKIP_ASM
// Moves every node on one update step, then plays the collisions and ground hits that are now due.
void tActiveAvalanche::update()
{
    if (!isActive()) {
        return;
    }
    m_currTime += cAvalanche::m_UpdateTimeStep;

    bool stillActive = false;
    int i = 0;
    for (tActiveAvalancheNode* node = m_activeNodeList; node != 0; node = node->m_next, i++) {
        bool active = node->update(m_currTime);
        stillActive = active | stillActive;
        if (!active) {
            m_activeNodeArray[i] = 0;
        }
    }

    while (m_nextCollision < m_avalanche->m_numCollisions &&
           m_avalanche->m_collisions[m_nextCollision].m_time <= m_currTime) {
        if (m_avalanche->m_collisions[m_nextCollision].m_inst->m_pActiveNode == 0) {
            static tMakeAnimObjectData data(tResourceID(0xFFFFFFFF), 1, 0, -1.0f, -1.0f, 30.0f, 0.0f, -1.0f, 0, 1,
                                            WScriptNullType());
            new ("AnimObject", 0x20000000, 0) cAnimObjectNode(1, ATYPE_ANIMOBJECT,
                                                               m_avalanche->m_collisions[m_nextCollision].m_inst,
                                                               &data);
        }
        cAudioInterface::bxAudio()->AvalancheGroundHit(
            m_avalanche->m_collisions[m_nextCollision].m_inst->m_fmTransform.getOffset());
        m_nextCollision++;
    }

    for (; m_nextGroundCollision < m_avalanche->m_numGroundCollisions &&
           m_avalanche->m_groundCollisions[m_nextGroundCollision].m_time <= m_currTime * 30.0f;
         m_nextGroundCollision++) {
        tActiveAvalancheNode* node = m_activeNodeArray[m_avalanche->m_groundCollisions[m_nextGroundCollision].m_nodeId];
        if (node != 0) {
            cAudioInterface::bxAudio()->AvalancheGroundHit(node->m_position);
        }
    }

    if (!stillActive) {
        end();
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", end__16tActiveAvalanche);
#ifdef SKIP_ASM
void tActiveAvalanche::end()
{
    if (m_activeNodeArray) {
        delete[] m_activeNodeArray;
        m_activeNodeArray = 0;
    }
    if (m_avalanche) {
        for (tActiveAvalancheNode* node = m_activeNodeList; node; node = node->m_next) {
            node->end(true);
        }
        m_avalanche = 0;
        cAudioInterface::bxAudio()->Avalanche(false);
        SSXApp->getGame()->getAI()->getDangerMan()->RemoveAvalancheElem();
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", SaveData__10cAvalanche);
#ifdef SKIP_ASM
void cAvalanche::SaveData()
{
    SaveData(true, "xav");
    SaveData(true, "sav");
    SaveData(false, "gav");
}
#endif

INCLUDE_ASM("visualfx/avalanche", writeData__10cAvalanchebiiPcii);
#ifdef SKIP_ASM
int cAvalanche::writeData(bool nativeOrder, int handle, int offset, char* data, int size, int count)
{
    if (nativeOrder) {
        FILESYS_writesync(handle, offset, data, size * count, 100);
    } else {
        char* buffer = new ("buffer", 0, 0) char[size * count];
        char* out = buffer;
        for (int i = 0; i < count; i++) {
            for (char* in = data + size; data != in;) {
                *out++ = *--in;
            }
            data += size;
        }
        FILESYS_writesync(handle, offset, buffer, size * count, 100);
        delete[] buffer;
    }
    return size * count;
}
#endif

INCLUDE_ASM("visualfx/avalanche", SaveData__10cAvalanchebPCc);
#ifdef SKIP_ASM
// Writes every avalanche to the current location's file with extension ext, reversing the byte order of each
// value unless nativeOrder is set. The file starts with a cookie and the size of what follows.
void cAvalanche::SaveData(bool nativeOrder, const char* ext)
{
    if (!m_avalancheList) {
        return;
    }
    int offset = 0;
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    char path[256];
    sprintf(path, "%s.%s", newRace->getLocationFile(newRace->getLocationID()), ext);
    int handle;
    if (FILESYS_opensync(path, 0x26, 100, &handle)) {
        tAvalanche* avalanche;
        // The size of everything after the header.
        for (avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
            for (tAvalancheNode* node = avalanche->m_nodeList; node; node = node->m_next) {
                offset += 0x10 + static_cast<int>(node->m_life) * 10;
            }
            offset += 4;
            for (int i = 0; i < avalanche->m_numCollisions; i++) {
                offset += 8;
            }
            for (int i = 0; i < avalanche->m_numGroundCollisions; i++) {
                offset += 4;
            }
        }
        int cookie = 0x2BEEF00;
        writeData(nativeOrder, handle, 0, reinterpret_cast<char*>(&cookie), 4, 1);
        writeData(nativeOrder, handle, 4, reinterpret_cast<char*>(&offset), 4, 1);
        offset = 8;
        for (avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
            unsigned short value;
            for (tAvalancheNode* node = avalanche->m_nodeList; node; node = node->m_next) {
                value = 0xBEEF;
                offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&value), 2, 1);
                // The size of the node's record: the start position and its history.
                value = static_cast<int>(node->m_life) * 10 + 0xC;
                offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&value), 2, 1);
                offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&node->m_start), 4, 3);
                offset += writeData(true, handle, offset, reinterpret_cast<char*>(node->m_history), 10,
                                    static_cast<int>(node->m_life));
            }
            value = avalanche->m_numCollisions;
            offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&value), 2, 1);
            value = avalanche->m_numGroundCollisions;
            offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&value), 2, 1);
            for (int i = 0; i < avalanche->m_numCollisions; i++) {
                offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&avalanche->m_collisions[i].m_time), 4, 1);
                offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&avalanche->m_collisions[i].m_inst->m_RID),
                                    4, 1);
            }
            for (int i = 0; i < avalanche->m_numGroundCollisions; i++) {
                offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&avalanche->m_groundCollisions[i].m_nodeId), 2, 1);
                offset += writeData(nativeOrder, handle, offset, reinterpret_cast<char*>(&avalanche->m_groundCollisions[i].m_time), 2, 1);
            }
        }
        FILESYS_closesync(handle, 100);
    }
    m_Save = 0;
}
#endif

INCLUDE_ASM("visualfx/avalanche", LoadData__10cAvalanche);
#ifdef SKIP_ASM
// Reloads the current location's saved avalanche file, if there is one. The file starts with a cookie and
// its size.
void cAvalanche::LoadData()
{
    cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    char path[256];
    sprintf(path, "%s.%s", newRace->getLocationFile(newRace->getLocationID()), "sav");
    m_resolved = false;
    m_badCookie = true;
    int handle;
    if (FILESYS_opensync(path, 1, 100, &handle)) {
        end();
        if (m_filedata != 0 && m_fileDataDeleteable) {
            delete[] static_cast<char*>(m_filedata);
        }
        int* header = reinterpret_cast<int*>(new (path, 0, 0) char[8]);
        FILESYS_readsync(handle, 0, header, 8, 100);
        if (header[0] != 0x2BEEF00) {
            delete[] header;
            m_filedata = 0;
            m_fileDataDeleteable = false;
        } else {
            int size = header[1];
            delete[] header;
            m_filedata = new (path, 0, 0) char[size];
            m_fileDataDeleteable = true;
            FILESYS_readsync(handle, 0, m_filedata, size + 8, 100);
            FILESYS_closesync(handle, 100);
            m_badCookie = false;
        }
    }
    m_Load = 0;
    resolveDataPointers();
}
#endif

INCLUDE_ASM("visualfx/avalanche", update__10cAvalanche);
#ifdef SKIP_ASM
// Runs the debug requests (recalculate, trigger), then advances the playing avalanches. A negative trigger
// or update setting acts once.
void cAvalanche::update()
{
    if (m_Enable) {
        if (m_Recalc) {
            calculate();
            m_Recalc = 0;
            m_badCookie = false;
        }
        resolveDataPointers();
        if (m_Trigger) {
            triggerAvalanche(m_AvalancheId);
            if (m_Trigger < 0) {
                m_Trigger = 0;
            }
        }
        if (m_Enable && m_resolved && m_Update) {
            for (int i = 0; i < 16; i++) {
                m_activeAvalanches[i].update();
            }
            if (m_Update < 0) {
                m_Update = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", renderLines__20tActiveAvalancheNode);
#ifdef SKIP_ASM
// Draws the node's path so far as a line strip, coloured by its history.
void tActiveAvalancheNode::renderLines()
{
    if (!isActive()) {
        return;
    }
    t4Matrix matrix = t4Matrix::Identity;
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxONE__DSTxZERO);
    if (cAvalanche::RenderLines()) {
        int i = 0;
        t4Vector position = m_node->m_start;
        for (; i < static_cast<int>(m_node->m_life); i++) {
            position += t4Vector(m_node->m_history[i].m_x * 2.0f, m_node->m_history[i].m_y * 2.0f,
                                 m_node->m_history[i].m_z * 2.0f, 0.0f);
            matrix.preRotate(t4Vector(!t3Vector(m_node->m_history[i].m_rx * (1.0f / 127.0f),
                                                  m_node->m_history[i].m_ry * (1.0f / 127.0f),
                                                  m_node->m_history[i].m_rz * (1.0f / 127.0f)),
                                        0.0f),
                               m_node->m_history[i].m_rs * ((2.0f * EA::Math::kPi / 3.0f) * (1.0f / 255.0f)));
            matrix.setOffset(position);
            vertlist[i].r = m_node->m_history[i].m_r;
            vertlist[i].g = m_node->m_history[i].m_g;
            vertlist[i].b = m_node->m_history[i].m_b;
            vertlist[i].p = position;
        }
        cGraphicsMan::TheGraphicsMan->RenderLineStrip(static_cast<int>(m_node->m_life),
                                                      reinterpret_cast<const tBxVertex*>(vertlist), 0);
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("visualfx/avalanche", render__16tActiveAvalanche);
#ifdef SKIP_ASM
// Draws the nodes debug lines and emitters, then a line from each collision to the first rider.
void tActiveAvalanche::render()
{
    cGraphicsMan* graphics = GrMan;
    if (!isActive()) {
        return;
    }

    int i = 0;
    for (tActiveAvalancheNode* node = m_activeNodeList; node != 0; node = node->m_next, i++) {
        if (node->isActive()) {
            if (i < cAvalanche::m_RenderLines) {
                node->renderLines();
            }
            if (cAvalanche::m_RenderEmitters && node->m_node->m_hasEmitter) {
                node->m_emitter.render(GM_DRAWLAYER_TRACK_MODELS);
            }
        }
    }

    if (!cAvalanche::m_RenderLines) {
        return;
    }
    for (int c = 0; c < m_avalanche->m_numCollisions; c++) {
        collisionvertlist[c * 2].p = m_avalanche->m_collisions[c].m_inst->m_fmTransform.getOffset();
        collisionvertlist[c * 2].r = m_avalanche->m_collisions[c].m_time < m_currTime ? 255 : 0;
        collisionvertlist[c * 2].g = m_currTime <= m_avalanche->m_collisions[c].m_time ? 255 : 0;
        collisionvertlist[c * 2 + 1].p = SSXApp->getGame()->getAI()->getRider(0)->getPosition();
        collisionvertlist[c * 2 + 1].r = m_avalanche->m_collisions[c].m_time < m_currTime ? 255 : 0;
        collisionvertlist[c * 2 + 1].g = m_currTime <= m_avalanche->m_collisions[c].m_time ? 255 : 0;
    }
    int depthTest = graphics->CurrentDrawState()->depthTestMode();
    graphics->CurrentDrawState()->depthTestMode(GM_DEPTH_ALWAYS);
    graphics->RenderLineStrip(m_avalanche->m_numCollisions,
                              reinterpret_cast<const tBxVertex*>(collisionvertlist), 0);
    graphics->CurrentDrawState()->depthTestMode(depthTest);
}
#endif

INCLUDE_ASM("visualfx/avalanche", render__10cAvalanche);
#ifdef SKIP_ASM
// Draws the playing avalanches through the current view's camera.
void cAvalanche::render()
{
    if ((m_Enable && m_resolved) || cPathArrow::m_Enable) {
        cGraphicsMan* graphics = GrMan;
        cCamera* camera = SSXApp->getGame()->ViewMan->getCurrentView();
        graphics->PushDrawState();
        graphics->SetDefaultDrawState();
        graphics->SetDrawLayer(7);
        // SetTexture written through a plain short pointer: retail keeps the view manager loads below the store.
        short* texid = &graphics->CurrentDrawState()->m_textureState.m_texid[0];
        *texid = -1;
        cGameViewMan* viewMan = SSXApp->getGame()->ViewMan;
        graphics->SetViewportWindow(viewMan->m_ViewRect[viewMan->getCurrentViewNum()], true);
        graphics->SetViewportPerspective(camera->View, camera->Near, camera->Far);
        graphics->SetView(camera->CamMat);
        if (m_Enable) {
            for (int i = 0; i < 16; i++) {
                m_activeAvalanches[i].render();
            }
        }
        graphics->PopDrawState();
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", addAvalancheNode__10cAvalancheiP15tInstanceRecordffffi);
#ifdef SKIP_ASM
void cAvalanche::addAvalancheNode(int id, tInstanceRecord* instance, float life, float fadein,
                                  float fadeout, float speed, int type)
{
    tAvalanche* avalanche = m_avalancheList;
    while (avalanche && avalanche->m_id != id) {
        avalanche = avalanche->m_next;
    }
    if (!avalanche) {
        avalanche = new ("Avalanche", 0, 0) tAvalanche;
        avalanche->init(id);
        avalanche->m_next = m_avalancheList;
        m_avalancheList = avalanche;
    }

    tAvalancheNode* node = new ("AvalancheNode", 0, 0) tAvalancheNode;
    node->m_next = avalanche->m_nodeList;
    avalanche->m_nodeList = node;
    node->m_speed = speed;
    node->m_life = life * 30.0f;
    node->m_fadein = fadein * 30.0f;
    node->m_fadeout = fadeout * 30.0f;
    node->m_instance = instance;
    // A fifth of the instance's smallest extent.
    float& radius = node->m_radius;
    radius = AVALANCHE_MIN(AVALANCHE_MIN(EA::Math::fAbs(instance->m_fvMax.Vector.X - instance->m_fvMin.Vector.X),
                                         EA::Math::fAbs(instance->m_fvMax.Vector.Y - instance->m_fvMin.Vector.Y)),
                           EA::Math::fAbs(instance->m_fvMax.Vector.Z - instance->m_fvMin.Vector.Z)) *
             0.2f;
    node->m_history = 0;
    node->m_historyDeleteable = 0;
    switch (type) {
    case 5:
        node->m_baseType = 2;
        break;
    case 2:
        node->m_baseType = 0;
        break;
    default:
        node->m_baseType = 1;
        break;
    }
    node->m_hasEmitter = 0;
    node->m_activeNode = 0;
    int index = m_numNodes;
    m_nodeList[index] = node;
    // The high byte of the instance's flags indexes m_nodeList.
    node->m_instance->m_sRenderFlags = static_cast<unsigned char>(node->m_instance->m_sRenderFlags);
    node->m_instance->m_sRenderFlags |= (index << 8) | 2;
    m_numNodes = index + 1;
    m_resolved = false;
}
#endif

INCLUDE_ASM("visualfx/avalanche", setAvalancheNodeEmitterData__10cAvalancheP15tInstanceRecordP13tParticleData);
#ifdef SKIP_ASM
void cAvalanche::setAvalancheNodeEmitterData(tInstanceRecord* instance, tParticleData* data)
{
    for (tAvalanche* avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
        for (tAvalancheNode* node = avalanche->m_nodeList; node; node = node->m_next) {
            if (node->m_instance == instance) {
                if (node->m_baseType != 2) {
                    node->m_hasEmitter = 1;
                    node->m_data = *data;
                }
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", calculate__10tAvalanche);
#ifdef SKIP_ASM
void tAvalanche::calculate()
{
    for (tAvalancheNode* node = m_nodeList; node != 0; node = node->m_next) {
        node->calculate(this);
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", getNode__10tAvalancheP15tInstanceRecord);
#ifdef SKIP_ASM
tAvalancheNode* tAvalanche::getNode(tInstanceRecord* instance)
{
    for (tAvalancheNode* node = m_nodeList; node; node = node->m_next) {
        if (node->m_instance == instance) {
            return node;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("visualfx/avalanche", calculate__10cAvalanche);
#ifdef SKIP_ASM
// Recalculates every avalanche, then saves and reloads the data file.
void cAvalanche::calculate()
{
    end();
    for (tAvalanche* avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
        avalanche->calculate();
    }
    SaveData();
    LoadData();
}
#endif

INCLUDE_ASM("visualfx/avalanche", addGroundCollision__10tAvalancheiP14tAvalancheNode);
#ifdef SKIP_ASM
void tAvalanche::addGroundCollision(int time, tAvalancheNode* collidenode)
{
    if (m_numGroundCollisions < 64) {
        int nodeId = 0;
        for (tAvalancheNode* current = m_nodeList; current != 0; current = current->m_next) {
            if (current == collidenode) {
                break;
            }
            nodeId++;
        }
        m_groundCollisions[m_numGroundCollisions].m_time = time;
        m_groundCollisions[m_numGroundCollisions].m_nodeId = nodeId;
        m_numGroundCollisions++;
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", triggerAvalanche__10cAvalanchei);
#ifdef SKIP_ASM
inline void tActiveAvalancheNode::init(tAvalancheNode* node, tActiveAvalanche* avalanche)
{
    m_node = node;
    node->m_activeNode = this;
    m_next = avalanche->m_activeNodeList;
    avalanche->m_activeNodeList = this;
    m_lastKeyFrame = 0;
    m_lastKeyFramePosition = node->m_start;
    m_lastKeyFrameRotation = t4Matrix::Identity;
    m_updateEmitters = 0;
    m_position = node->m_instance->m_fmTransform.getOffset();
    m_rotation = t4Matrix::Identity;
    m_colour = t4Vector(1.0f, 1.0f, 1.0f, 1.0f);
    calculateScale(0.0f);
    if (node->m_hasEmitter) {
        m_emitter.reset();
        m_emitter.setupEmitter(&node->m_data, 2.0f);
        m_emitter.m_IsAvalanche = true;
        m_emitter.m_emitter.C0 = t4Vector(cRenderStateMan::SnowFlakeColourR(eRSPlayer0),
                                          cRenderStateMan::SnowFlakeColourG(eRSPlayer0),
                                          cRenderStateMan::SnowFlakeColourB(eRSPlayer0),
                                          0.0f);
    }
}

// Starts playing avalanche id; returns its slot, or 0x80000000 when it is already playing or can't start.
int cAvalanche::triggerAvalanche(int id)
{
    resolveDataPointers();
    for (tAvalanche* avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
        if (avalanche->m_id != id) {
            continue;
        }
        for (int i = 0; i < 16; i++) {
            if (m_activeAvalanches[i].m_avalanche == avalanche) {
                return 0x80000000;
            }
        }
        tActiveAvalanche* active = m_activeAvalanches;
        for (int slot = 0; slot < 16; slot++, active++) {
            if (active->isActive()) {
                continue;
            }
            active->init(avalanche);
            tActiveAvalancheNode* current = m_activeNodes;
            int j = 0;
            for (tAvalancheNode* node = avalanche->m_nodeList; node; node = node->m_next) {
                while (j < 64) {
                    if (!current->isActive()) {
                        current->init(node, active);
                        break;
                    }
                    j++;
                    current++;
                }
                if (j == 64) {
                    active->m_avalanche = 0;
                    for (current = active->m_activeNodeList; current; current = current->m_next) {
                        if (current->m_node) {
                            current->m_node->m_activeNode = 0;
                        }
                        current->m_node = 0;
                    }
                    return 0x80000000;
                }
            }
            active->buildArray();
            cAudioInterface::bxAudio()->Avalanche(true);
            SSXApp->getGame()->getAI()->getDangerMan()->AddAvalancheElem();
            return active - m_activeAvalanches;
        }
    }
    return 0x80000000;
}
#endif

INCLUDE_ASM("visualfx/avalanche", end__10cAvalanche);
#ifdef SKIP_ASM
// Ends every playing avalanche and frees the node histories that came with a deleteable data file.
void cAvalanche::end()
{
    for (int i = 0; i < 16; i++) {
        if (m_activeAvalanches[i].isActive()) {
            m_activeAvalanches[i].end();
        }
    }
    if (m_fileDataDeleteable) {
        for (tAvalanche* avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
            for (tAvalancheNode* node = avalanche->m_nodeList; node; node = node->m_next) {
                if (node->m_historyDeleteable && node->m_history) {
                    operator delete[](node->m_history);
                }
                node->m_historyDeleteable = 0;
                node->m_history = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", reset__10cAvalanche);
#ifdef SKIP_ASM
// Frees every avalanche and its nodes, and the file data if it is owned.
void cAvalanche::reset()
{
    end();
    tAvalanche* avalanche = m_avalancheList;
    while (avalanche) {
        tAvalanche* done = avalanche;
        tAvalancheNode* node = avalanche->m_nodeList;
        while (node) {
            tAvalancheNode* current = node;
            node = node->m_next;
            delete current;
        }
        avalanche = avalanche->m_next;
        delete done;
    }
    m_avalancheList = 0;
    m_numNodes = 0;
    memset(m_nodeList, 0, sizeof(m_nodeList));
    if (m_filedata && m_fileDataDeleteable) {
        delete[] static_cast<char*>(m_filedata);
        m_filedata = 0;
        m_fileDataDeleteable = false;
    }
    m_resolved = false;
}
#endif

INCLUDE_ASM("visualfx/avalanche", getTransform__10cAvalancheP15tInstanceRecordR8t4Matrix);
#ifdef SKIP_ASM
// The transform of the playing avalanche node that moves instance.
void cAvalanche::getTransform(tInstanceRecord* instance, t4Matrix& matrix)
{
    for (int i = 0; i < 64; i++) {
        tActiveAvalancheNode* node = &m_activeNodes[i];
        if (node->m_node && node->m_node->m_instance == instance) {
            matrix = node->m_rotation;
            matrix *= node->m_objectScale;
            matrix.setOffset(node->m_position);
            return;
        }
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", writeToReplayFrame__10cAvalancheP15cReplayFramePtr);
#ifdef SKIP_ASM
void cAvalanche::writeToReplayFrame(cReplayFramePtr* frame)
{
    // each playing avalanche's id (-1 when idle) and time
    struct {
        int id[16];
        float currTime[16];
    } state;
    for (int i = 0; i < 16; i++) {
        state.id[i] = m_activeAvalanches[i].isActive() ? m_activeAvalanches[i].m_avalanche->m_id : -1;
        state.currTime[i] = m_activeAvalanches[i].isActive() ? m_activeAvalanches[i].m_currTime : 0.0f;
    }
    frame->write(reinterpret_cast<const char*>(&state), sizeof(state));
}
#endif

INCLUDE_ASM("visualfx/avalanche", readFromReplayFrame__10cAvalancheP15cReplayFramePtr);
#ifdef SKIP_ASM
// Restarts the saved avalanches and brings each one up to its saved time.
void cAvalanche::readFromReplayFrame(cReplayFramePtr* frame)
{
    for (int i = 0; i < 16; i++) {
        if (m_activeAvalanches[i].isActive()) {
            m_activeAvalanches[i].end();
        }
    }

    struct {
        int id[16];
        float currTime[16];
    } state;
    frame->read(reinterpret_cast<char*>(&state), sizeof(state));

    for (int i = 0; i < 16; i++) {
        if (state.id[i] >= 0) {
            int index = triggerAvalanche(state.id[i]);
            if (index >= 0) {
                tActiveAvalanche& active = m_activeAvalanches[index];
                active.m_currTime = state.currTime[i];
                if (state.currTime[i] != 0.0f) {
                    for (tActiveAvalancheNode* node = active.m_activeNodeList; node; node = node->m_next) {
                        if (node->m_node->m_hasEmitter) {
                            node->m_updateEmitters = 1;
                        }
                        node->calculateScale(state.currTime[i]);
                        node->getFrameData(active.m_currTime);
                    }
                    while (active.m_nextCollision < active.m_avalanche->m_numCollisions &&
                           active.m_avalanche->m_collisions[active.m_nextCollision].m_time <= active.m_currTime) {
                        active.m_nextCollision++;
                    }
                    while (active.m_nextGroundCollision < active.m_avalanche->m_numGroundCollisions &&
                           active.m_avalanche->m_groundCollisions[active.m_nextGroundCollision].m_time <=
                               active.m_currTime) {
                        active.m_nextGroundCollision++;
                    }
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", resolve__10cAvalanchePv);
#ifdef SKIP_ASM
// Takes over a loaded data file, if it starts with the right cookie.
void cAvalanche::resolve(void* data)
{
    reset();
    if (m_filedata != 0 && m_fileDataDeleteable) {
        operator delete[](m_filedata);
    }
    m_filedata = data;
    m_fileDataDeleteable = false;
    // The file starts with a cookie word. (Reading it through a struct member loads it too early.)
    const int* cookie = (const int*)data;
    if (*cookie != 0x2BEEF00) {
        m_filedata = 0;
        m_badCookie = true;
    } else {
        m_badCookie = false;
        resolveDataPointers();
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", resolveDataPointers__10cAvalanche);
#ifdef SKIP_ASM
// Points the nodes at their records in the loaded data file, once per load.
void cAvalanche::resolveDataPointers()
{
    if (m_avalancheList && m_filedata && !m_resolved) {
        char* data = static_cast<char*>(m_filedata) + 8;
        for (tAvalanche* avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
            for (tAvalancheNode* node = avalanche->m_nodeList; node; node = node->m_next) {
                data += 4;
                const float* start = reinterpret_cast<const float*>(data);
                node->m_start = t4Vector(start[0], start[1], start[2], 1.0f);
                data += 12;
                if (node->m_historyDeleteable && node->m_history) {
                    delete[] node->m_history;
                }
                node->m_history = reinterpret_cast<tAvalanchePackedFrameData*>(data);
                node->m_historyDeleteable = 0;
                data += static_cast<int>(node->m_life) * sizeof(tAvalanchePackedFrameData);
            }
            avalanche->m_numCollisions = *reinterpret_cast<unsigned short*>(data);
            data += 2;
            avalanche->m_numGroundCollisions = *reinterpret_cast<unsigned short*>(data);
            data += 2;
            for (int i = 0; i < avalanche->m_numCollisions; i++) {
                avalanche->m_collisions[i].m_time = *reinterpret_cast<float*>(data);
                avalanche->m_collisions[i].m_inst = 0;
                data += 8;
            }
            for (int j = 0; j < avalanche->m_numGroundCollisions; j++) {
                avalanche->m_groundCollisions[j].m_nodeId = *reinterpret_cast<unsigned short*>(data);
                data += 2;
                avalanche->m_groundCollisions[j].m_time = *reinterpret_cast<unsigned short*>(data);
                data += 2;
            }
            avalanche->m_numCollisions = 0; // the loaded collisions are not used
        }
        m_resolved = true;
    }
}
#endif

INCLUDE_RODATA("visualfx/avalanche", D_00487538);

INCLUDE_RODATA("visualfx/avalanche", D_00487548);

INCLUDE_RODATA("visualfx/avalanche", D_00487558);

INCLUDE_RODATA("visualfx/avalanche", D_00487568);

INCLUDE_RODATA("visualfx/avalanche", D_00487578);

INCLUDE_ASM("visualfx/avalanche", getAvalancheDataByPosition__10cAvalancheG8t3Vector);
#ifdef SKIP_ASM
// Averages the playing nodes within range of pos. The range is compared with the distance itself, though
// 225000000 is 15000 squared.
tAvalanchePositionalData cAvalanche::getAvalancheDataByPosition(t3Vector pos)
{
    tAvalanchePositionalData data;
    int i;

    data.m_averagePosition = t4Vector::Zero;
    data.m_distance = 999999.0f;
    data.m_numNodes = 0;
    data.m_averageScale = 0.0f;
    data.m_isRockAvalanche = 0;
    for (i = 0; i < 16; i++) {
        tActiveAvalanche* avalanche = &m_activeAvalanches[i];
        if (avalanche->isActive()) {
            tActiveAvalancheNode* node = avalanche->m_activeNodeList;
            while (node) {
                if (node->isActive()) {
                    float dist = ~(t4Vector(pos, 1.0f) - node->m_position);
                    if (dist < 225000000.0f) {
                        data.m_averagePosition += node->m_position;
                        data.m_averageScale += node->m_objectScale;
                        data.m_distance = data.m_distance <? dist;
                        // Set once a node in range has base type 2. Written with the |1 first and before the count
                        // to match: retail's movn and its load order (|| or |= give 84%).
                        int rock = data.m_isRockAvalanche | 1;
                        if (node->m_node->getBaseType() != 2) {
                            rock = data.m_isRockAvalanche;
                        }
                        data.m_isRockAvalanche = rock != 0;
                        data.m_numNodes++;
                    }
                }
                node = node->m_next;
            }
        }
    }
    data.m_averagePosition /= (float)data.m_numNodes;
    data.m_averageScale /= (float)data.m_numNodes;
    return data;
}
#endif

