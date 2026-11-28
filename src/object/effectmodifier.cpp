#include "common.h"
#include "object/particlenode.h"
#include "object/effectmodifier.h"
#include "replay/frameptr.h"

INCLUDE_ASM("object/effectmodifier", add__11cEffectLinkP11cEffectLink);
#ifdef SKIP_ASM
// Inserts link right after this one.
void cEffectLink::add(cEffectLink* link)
{
    if (Next) {
        Next->Prev = link;
    }
    link->Prev = this;
    link->Next = Next;
    Next = link;
}
#endif

INCLUDE_ASM("object/effectmodifier", append__11cEffectLinkP11cEffectLink);
#ifdef SKIP_ASM
// Adds the link at the end of the list.
void cEffectLink::append(cEffectLink* link)
{
    cEffectLink* last = this;
    while (last->Next) {
        last = last->Next;
    }
    link->Next = 0;
    link->Prev = last;
    last->Next = link;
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
cEffectModifier::cEffectModifier(tInstanceRecord* instance)
{
    Next = 0;
    Prev = 0;
    Instance = instance;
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

INCLUDE_ASM("object/effectmodifier", func_00345C90);

INCLUDE_ASM("object/effectmodifier", func_00345D80);

INCLUDE_ASM("object/effectmodifier", func_00345E88);

INCLUDE_ASM("object/effectmodifier", func_00345EF8);

INCLUDE_ASM("object/effectmodifier", func_00345F90);

INCLUDE_ASM("object/effectmodifier", func_00346060);

INCLUDE_ASM("object/effectmodifier", func_00346070);

INCLUDE_ASM("object/effectmodifier", func_003460A0);

INCLUDE_ASM("object/effectmodifier", __13cHaloModifierRC12tAddHaloDataP15tInstanceRecord);
#ifdef SKIP_ASM
cHaloModifier::cHaloModifier(const tAddHaloData& data, tInstanceRecord* instance) : cEffectModifier(instance)
{
    Type = data.Type;
    Mesh = data.Mesh;
    Color = t4Vector(data.ColourR, data.ColourG, data.ColourB, data.ColourA);
    Radius = data.Radius;
    Speed = data.Speed;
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

