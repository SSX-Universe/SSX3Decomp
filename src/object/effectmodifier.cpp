#include "common.h"
#include "object/particlenode.h"
#include "object/effectmodifier.h"
#include "replay/frameptr.h"
#include "object/instancenode.h"
#include "util/objectinterface.h"

int cEffectModifier::EffectCount = 0;
int cParticleModifier::ParticleCount = 0;
int cDynamicParticleModifier::DynamicParticleCount = 0;
int cHaloModifier::HaloCount = 0;

INCLUDE_ASM("object/effectmodifier", add__11cEffectLinkP11cEffectLink);
#ifdef SKIP_ASM
// Inserts link right after this one.
void cEffectLink::add(cEffectLink* effect)
{
    if (Next) {
        Next->Prev = effect;
    }
    effect->Prev = this;
    effect->Next = Next;
    Next = effect;
}
#endif

INCLUDE_ASM("object/effectmodifier", append__11cEffectLinkP11cEffectLink);
#ifdef SKIP_ASM
// Adds the link at the end of the list.
void cEffectLink::append(cEffectLink* effect)
{
    cEffectLink* link = this;
    while (link->Next) {
        link = link->Next;
    }
    effect->Next = 0;
    effect->Prev = link;
    link->Next = effect;
}
#endif

INCLUDE_ASM("object/effectmodifier", unlink__11cEffectLink);
#ifdef SKIP_ASM
void cEffectLink::unlink()
{
    if (Next) {
        Next->Prev = Prev;
    }
    if (Prev) {
        Prev->Next = Next;
    }
    Next = 0;
    Prev = 0;
}
#endif

INCLUDE_ASM("object/effectmodifier", __15cEffectModifierP15tInstanceRecord);
#ifdef SKIP_ASM
cEffectModifier::cEffectModifier(tInstanceRecord* inst)
{
    Next = 0;
    Prev = 0;
    Instance = inst;
    EffectCount++;
}
#endif

INCLUDE_ASM("object/effectmodifier", __15cEffectModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cEffectModifier::cEffectModifier(cBxReplayFrame* data)
{
    Next = 0;
    Prev = 0;
    Instance = data->readReplayInstance();
    EffectCount++;
}
#endif

INCLUDE_ASM("object/effectmodifier", _$_15cEffectModifier);
#ifdef SKIP_ASM
cEffectModifier::~cEffectModifier()
{
    EffectCount--;
}
#endif

INCLUDE_ASM("object/effectmodifier", writeToReplayFrame__15cEffectModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cEffectModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    data->writeReplayInstance(Instance);
}
#endif

INCLUDE_ASM("object/effectmodifier", __17cParticleModifierP13tParticleDataP15tInstanceRecord);
#ifdef SKIP_ASM
cParticleModifier::cParticleModifier(tParticleData* pdata, tInstanceRecord* inst) : cEffectModifier(inst)
{
    ParticleData = pdata;
    if (Instance->m_pActiveNode) {
        Transform = *Instance->m_pActiveNode->getRootTransform();
    } else {
        Transform = Instance->m_fmTransform;
    }
    Emitter.setupEmitter(Transform, ParticleData);
    Complete = false;
    ParticleCount++;
}
#endif

INCLUDE_ASM("object/effectmodifier", __17cParticleModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// Restores a particle effect. A finished one saved only that it is complete.
cParticleModifier::cParticleModifier(cBxReplayFrame* data) : cEffectModifier(data)
{
    data->read(reinterpret_cast<char*>(&Complete), sizeof(Complete));
    if (!Complete) {
        ParticleData = new tParticleData;
        data->read(reinterpret_cast<char*>(ParticleData), sizeof(tParticleData));
        data->read(reinterpret_cast<char*>(&Transform), sizeof(Transform));
        Emitter.setupEmitter(Transform, ParticleData);
        Emitter.readFromReplayFrame(data);
    } else {
        Transform = t4Matrix::Identity;
        ParticleData = 0;
    }
    ParticleCount++;
}
#endif

INCLUDE_ASM("object/effectmodifier", _$_17cParticleModifier);
#ifdef SKIP_ASM
cParticleModifier::~cParticleModifier()
{
    if (ParticleData) {
        delete ParticleData;
    }
    ParticleCount--;
}
#endif

INCLUDE_ASM("object/effectmodifier", update__17cParticleModifier);
#ifdef SKIP_ASM
// A negative duration plays forever; otherwise the effect is complete when its time runs out.
void cParticleModifier::update()
{
    if (!Complete) {
        cStaticEmitter* emitter = &Emitter;
        if (Emitter.Duration < 0.0f) {
            emitter->update(1.0f / 60.0f);
        } else {
            emitter->update(1.0f / 60.0f);
            if (Emitter.Duration <= 0.0f) {
                Complete = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/effectmodifier", render__17cParticleModifier);
#ifdef SKIP_ASM
void cParticleModifier::render()
{
    if (!Complete) {
        Emitter.render();
    }
}
#endif

INCLUDE_ASM("object/effectmodifier", writeToReplayFrame__17cParticleModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// A finished effect saves only that it is complete.
void cParticleModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    cEffectModifier::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Complete), sizeof(Complete));
    if (!Complete) {
        data->write(reinterpret_cast<const char*>(ParticleData), sizeof(tParticleData));
        data->write(reinterpret_cast<const char*>(&Transform), sizeof(Transform));
        Emitter.writeToReplayFrame(data);
    }
}
#endif

INCLUDE_ASM("object/effectmodifier", __24cDynamicParticleModifierP13tParticleDataP15tInstanceRecordiRC8t4Vector);
#ifdef SKIP_ASM
cDynamicParticleModifier::cDynamicParticleModifier(tParticleData* data, tInstanceRecord* instance, int mesh,
                                                   const t4Vector& offset)
    : cEffectModifier(instance)
{
    ParticleData = data;
    Mesh = mesh;
    Offset = offset;
    t4Vector velocity(data->VelX, data->VelY, data->VelZ, 0.0f);
    Fade = 0;
    InitVel = velocity;
    data->VelX = 0.0f;
    data->VelY = 0.0f;
    data->VelZ = 0.0f;
    Emitter.setupEmitter(ParticleData, -1.0f);
    updatePosition();
    DynamicParticleCount++;
    Complete = 0;
}
#endif

INCLUDE_ASM("object/effectmodifier", __24cDynamicParticleModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// A finished effect saved only its state.
cDynamicParticleModifier::cDynamicParticleModifier(cBxReplayFrame* data) : cEffectModifier(data)
{
    data->read(reinterpret_cast<char*>(static_cast<cDynamicParticleModifierState*>(this)),
               sizeof(cDynamicParticleModifierState));
    if (!Complete) {
        ParticleData = new tParticleData;
        data->read(reinterpret_cast<char*>(ParticleData), sizeof(tParticleData));
        Emitter.setupEmitter(ParticleData, -1.0f);
        Emitter.readFromReplayFrame(data);
        Emitter.updateBASE(&Pos, &Vel, true, 1.0f / 60.0f);
    } else {
        ParticleData = 0;
    }
    DynamicParticleCount++;
}
#endif

INCLUDE_ASM("object/effectmodifier", _$_24cDynamicParticleModifier);
#ifdef SKIP_ASM
cDynamicParticleModifier::~cDynamicParticleModifier()
{
    if (ParticleData) {
        delete ParticleData;
    }
    DynamicParticleCount--;
}
#endif

INCLUDE_ASM("object/effectmodifier", updatePosition__24cDynamicParticleModifier);
#ifdef SKIP_ASM
// Moves the emitter with its mesh.
void cDynamicParticleModifier::updatePosition()
{
    t4Matrix mat;
    cInstanceNode::buildMeshMat(Instance, Mesh, mat);
    Pos = mat * Offset;
    Vel = mat * InitVel;
}
#endif

INCLUDE_ASM("object/effectmodifier", update__24cDynamicParticleModifier);
#ifdef SKIP_ASM
// A fading effect lives until its last particle is gone; otherwise a negative duration plays forever.
void cDynamicParticleModifier::update()
{
    if (!Complete) {
        updatePosition();
        if (Fade > 0) {
            if (Emitter.getEnabledCount() > 0) {
                Emitter.update(&Pos, &Vel, false, 1.0f / 60.0f);
            } else {
                Complete = 1;
            }
        } else if (Emitter.Duration < 0.0f) {
            Emitter.update(&Pos, &Vel, true, 1.0f / 60.0f);
        } else {
            Emitter.update(&Pos, &Vel, true, 1.0f / 60.0f);
            if (Emitter.Duration <= 0.0f) {
                Complete = 1;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/effectmodifier", fadeEffect__24cDynamicParticleModifier);
#ifdef SKIP_ASM
void cDynamicParticleModifier::fadeEffect()
{
    Fade = 1;
}
#endif

INCLUDE_ASM("object/effectmodifier", render__24cDynamicParticleModifier);
#ifdef SKIP_ASM
void cDynamicParticleModifier::render()
{
    if (!Complete) {
        Emitter.render(GM_DRAWLAYER_TRACK_MODELS);
    }
}
#endif

INCLUDE_ASM("object/effectmodifier", writeToReplayFrame__24cDynamicParticleModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
// A finished effect saves only its state.
void cDynamicParticleModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    cEffectModifier::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cDynamicParticleModifierState*>(this)),
                sizeof(cDynamicParticleModifierState));
    if (!Complete) {
        data->write(reinterpret_cast<const char*>(ParticleData), sizeof(tParticleData));
        Emitter.writeToReplayFrame(data);
    }
}
#endif

INCLUDE_ASM("object/effectmodifier", __13cHaloModifierRC12tAddHaloDataP15tInstanceRecord);
#ifdef SKIP_ASM
cHaloModifier::cHaloModifier(const tAddHaloData& hdata, tInstanceRecord* inst) : cEffectModifier(inst)
{
    Type = hdata.Type;
    Mesh = hdata.Mesh;
    Color = t4Vector(hdata.ColourR, hdata.ColourG, hdata.ColourB, hdata.ColourA);
    Radius = hdata.Radius;
    Speed = hdata.Speed;
    Angle = 0.0f;
    HaloCount++;
}
#endif

INCLUDE_ASM("object/effectmodifier", __13cHaloModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
cHaloModifier::cHaloModifier(cBxReplayFrame* data) : cEffectModifier(data)
{
    data->read(reinterpret_cast<char*>(static_cast<cHaloModifierState*>(this)), sizeof(cHaloModifierState));
    HaloCount++;
}
#endif

INCLUDE_ASM("object/effectmodifier", _$_13cHaloModifier);
#ifdef SKIP_ASM
cHaloModifier::~cHaloModifier()
{
    HaloCount--;
}
#endif

INCLUDE_ASM("object/effectmodifier", update__13cHaloModifier);
#ifdef SKIP_ASM
// Turns the halo by Speed each update, starting again from 0 after a full turn either way.
void cHaloModifier::update()
{
    Angle += Speed;
    if (Angle >= 360.0f || Angle <= -360.0f) {
        Angle = 0.0f;
    }
}
#endif

INCLUDE_ASM("object/effectmodifier", render__13cHaloModifier);
#ifdef SKIP_ASM
void cHaloModifier::render()
{
    t4Matrix transform;
    cInstanceNode::buildMeshMat(Instance, Mesh, transform);
    cObjectInterface::renderSimpleLightHalo(transform.getOffset(), Color, Type, Radius, Angle);
}
#endif

INCLUDE_ASM("object/effectmodifier", writeToReplayFrame__13cHaloModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cHaloModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    cEffectModifier::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cHaloModifierState*>(this)), sizeof(cHaloModifierState));
}
#endif

