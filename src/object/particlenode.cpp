#include "common.h"
#include "object/particlenode.h"
#include "object/modifierblock.h"
#include "render/particle.h"
#include "wscript/wscriptman.h"

INCLUDE_ASM("object/particlenode", __13cParticleNodeiP15tInstanceRecordP17tMakeParticleDataP13cInstanceNode);
#ifdef SKIP_ASM
// Takes over the instance from the node that drove it before, then starts the particles.
cParticleNode::cParticleNode(const int id, tInstanceRecord* instance, tMakeParticleData* data,
                             cInstanceNode* oldNode)
    : cMoveNode(id, ATYPE_PARTICLE, instance)
{
    transferFromOld(oldNode);
    addParticle(data);
}
#endif

INCLUDE_ASM("object/particlenode", func_00357918);

INCLUDE_ASM("object/particlenode", update__13cParticleNode);
#ifdef SKIP_ASM
// The node goes away once it has no effects left.
void cParticleNode::update()
{
    cMoveNode::update();
    if (ModifierBlock != 0 && ModifierBlock->Effect.getNext() != 0) {
        return;
    }
    delete this;
}
#endif

INCLUDE_ASM("object/particlenode", writeToReplayFrame__13cParticleNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cParticleNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cMoveNode::writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("object/particlenode", __17cMultiParticleMan);
#ifdef SKIP_ASM
cMultiParticleMan::cMultiParticleMan()
{
    TheMultiParticleMan = this;
    for (int i = 0; i < 4; i++) {
        Particles[i] = 0;
    }
}
#endif

INCLUDE_ASM("object/particlenode", _$_17cMultiParticleMan);

INCLUDE_ASM("object/particlenode", addParticle__17cMultiParticleManiP13tParticleDatai);

INCLUDE_ASM("object/particlenode", addInst__17cMultiParticleManiG11tResourceID);
#ifdef SKIP_ASM
void cMultiParticleMan::addInst(int index, tResourceID resourceID)
{
    Particles[index]->addInst(resourceID);
}
#endif

INCLUDE_ASM("object/particlenode", remInst__17cMultiParticleManiG11tResourceID);
#ifdef SKIP_ASM
void cMultiParticleMan::remInst(int index, tResourceID resourceID)
{
    Particles[index]->remInst(resourceID);
}
#endif

INCLUDE_ASM("object/particlenode", reset__17cMultiParticleMan);
#ifdef SKIP_ASM
void cMultiParticleMan::reset()
{
    for (int i = 0; i < 4; i++) {
        delete Particles[i];
        Particles[i] = 0;
    }
}
#endif

INCLUDE_ASM("object/particlenode", unloadSection__17cMultiParticleManUi);

INCLUDE_ASM("object/particlenode", update__17cMultiParticleMan);
#ifdef SKIP_ASM
void cMultiParticleMan::update()
{
    for (int i = 0; i < 4; i++) {
        if (Particles[i] != 0) {
            Particles[i]->update();
        }
    }
}
#endif

INCLUDE_ASM("object/particlenode", render__17cMultiParticleMan);
#ifdef SKIP_ASM
void cMultiParticleMan::render()
{
    for (int i = 0; i < 4; i++) {
        if (Particles[i] != 0) {
            Particles[i]->render();
        }
    }
}
#endif

INCLUDE_ASM("object/particlenode", writeToReplayFrame__17cMultiParticleManP14cBxReplayFrame);

INCLUDE_ASM("object/particlenode", readFromReplayFrame__17cMultiParticleManP14cBxReplayFrame);

INCLUDE_ASM("object/particlenode", __14cMultiParticleP13tParticleDatai);

INCLUDE_ASM("object/particlenode", __14cMultiParticleP14cBxReplayFrame);

INCLUDE_ASM("object/particlenode", _$_14cMultiParticle);

INCLUDE_ASM("object/particlenode", setupMultiParticle__14cMultiParticle);

INCLUDE_ASM("object/particlenode", update__14cMultiParticle);
#ifdef SKIP_ASM
// Steps the effect's emitter by one frame.
void cMultiParticle::update()
{
    Emitter->update(1.0f / 60.0f);
}
#endif

INCLUDE_ASM("object/particlenode", unloadSection__14cMultiParticleUi);

INCLUDE_ASM("object/particlenode", addInst__14cMultiParticleG11tResourceID);
#ifdef SKIP_ASM
void cMultiParticle::addInst(tResourceID resourceID)
{
    if (NumInst < MaxInst) {
        InstIds[NumInst++] = resourceID;
    }
}
#endif

INCLUDE_ASM("object/particlenode", remInst__14cMultiParticleG11tResourceID);

INCLUDE_ASM("object/particlenode", render__14cMultiParticle);

INCLUDE_ASM("object/particlenode", writeToReplayFrame__14cMultiParticleP14cBxReplayFrame);

