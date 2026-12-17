#include "common.h"
#include "replay/frameptr.h"
#include "bx/memman.h"
#include "realmem.h"
#include "object/particlenode.h"
#include "object/modifierblock.h"
#include "render/particle.h"
#include "wscript/wscriptman.h"
#include "util/objectinterface.h"
#include "world/worldcache.h"

cMultiParticleMan* cMultiParticleMan::TheMultiParticleMan = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A4030[] = "InstIds";
char D_004A4038[] = "Emitter";
#endif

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

INCLUDE_ASM("object/particlenode", __13cParticleNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cParticleNode::cParticleNode(const int id, cBxReplayFrame* data) : cMoveNode(id, data)
{
}
#endif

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
#ifdef SKIP_ASM
cMultiParticleMan::~cMultiParticleMan()
{
    for (int i = 0; i < 4; i++) {
        delete Particles[i];
    }
    TheMultiParticleMan = 0;
}
#endif

INCLUDE_ASM("object/particlenode", addParticle__17cMultiParticleManiP13tParticleDatai);
#ifdef SKIP_ASM
void cMultiParticleMan::addParticle(int index, tParticleData* data, int maxInst)
{
    if (Particles[index] == 0) {
        Particles[index] = new ("MultiParticle", 0x20000000, 0) cMultiParticle(data, maxInst);
    }
}
#endif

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
#ifdef SKIP_ASM
void cMultiParticleMan::unloadSection(unsigned int sectionId)
{
    for (int i = 0; i < 4; i++) {
        if (Particles[i] != 0) {
            Particles[i]->unloadSection(sectionId);
        }
    }
}
#endif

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
#ifdef SKIP_ASM
void cMultiParticleMan::writeToReplayFrame(cBxReplayFrame* data)
{
    for (int i = 0; i < 4; i++) {
        int present = Particles[i] != 0;
        data->write(reinterpret_cast<const char*>(&present), 4);
        if (present) {
            Particles[i]->writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("object/particlenode", readFromReplayFrame__17cMultiParticleManP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMultiParticleMan::readFromReplayFrame(cBxReplayFrame* data)
{
    reset();
    for (int i = 0; i < 4; i++) {
        int present;
        data->read(reinterpret_cast<char*>(&present), 4);
        if (present) {
            Particles[i] = new ("MultiParticle", 0x20000000, 0) cMultiParticle(data);
        } else {
            Particles[i] = 0;
        }
    }
}
#endif

INCLUDE_ASM("object/particlenode", __14cMultiParticleP13tParticleDatai);
#ifdef SKIP_ASM
cMultiParticle::cMultiParticle(tParticleData* data, int maxInst)
{
    MaxInst = maxInst;
    NumInst = 0;
    Particle = new ("Particle", 0x20000000, 0) tParticleData;
    MEM_copy(Particle, data, sizeof(tParticleData));
    setupMultiParticle();
    BoundBox = Emitter->BoundBox;
    Offset = t4Vector(Emitter->Emitter.Position.x, Emitter->Emitter.Position.y, Emitter->Emitter.Position.z, 0.0f);
}
#endif

INCLUDE_ASM("object/particlenode", __14cMultiParticleP14cBxReplayFrame);
#ifdef SKIP_ASM
cMultiParticle::cMultiParticle(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(&MaxInst), 4);
    data->read(reinterpret_cast<char*>(&NumInst), 4);
    Particle = new ("Particle", 0x20000000, 0) tParticleData;
    data->read(reinterpret_cast<char*>(Particle), sizeof(tParticleData));
    setupMultiParticle();
    Emitter->readFromReplayFrame(data);
    data->read(reinterpret_cast<char*>(&Offset), sizeof(Offset));
    data->read(reinterpret_cast<char*>(&BoundBox), sizeof(BoundBox));
    if (NumInst > 0) {
        data->read(reinterpret_cast<char*>(InstIds), NumInst * 4);
    }
}
#endif

INCLUDE_ASM("object/particlenode", _$_14cMultiParticle);
#ifdef SKIP_ASM
cMultiParticle::~cMultiParticle()
{
    delete Particle;
    delete[] InstIds;
    delete Emitter;
}
#endif

INCLUDE_ASM("object/particlenode", setupMultiParticle__14cMultiParticle);
#ifdef SKIP_ASM
// An instance id that starts out invalid, as the PSP build tResourceID default constructor does. Our tResourceID
// has an empty default constructor: giving it this one changes 14 functions in other units that retail builds
// without the store. Same device as tRailInstId in object/flexrailnode.
struct tParticleInstId {
    tParticleInstId() { Id.m_uiRID = 0xFFFFFFFF; }

    tResourceID Id;
};

// Makes the instance list (every slot invalid) and the emitter.
void cMultiParticle::setupMultiParticle()
{
    InstIds = &(new ("InstIds", 0x20000000, 0) tParticleInstId[MaxInst])->Id;
    Emitter = new ("Emitter", 0x20000000, 0) cStaticEmitter;
    for (int i = 0; i < MaxInst; i++) {
        InstIds[i].m_uiRID = 0xFFFFFFFF;
    }
    Emitter->setupEmitter(t4Matrix::Identity, Particle);
}
#endif

INCLUDE_ASM("object/particlenode", update__14cMultiParticle);
#ifdef SKIP_ASM
// Steps the effect's emitter by one frame.
void cMultiParticle::update()
{
    Emitter->update(1.0f / 60.0f);
}
#endif

INCLUDE_ASM("object/particlenode", unloadSection__14cMultiParticleUi);
#ifdef SKIP_ASM
// Drops the instances of a section, filling each gap with the last instance.
void cMultiParticle::unloadSection(unsigned int sectionId)
{
    for (int i = 0; i < NumInst; i++) {
        if (InstIds[i].m_bfRID.m_uiSectionID == sectionId) {
            NumInst--;
            if (i < NumInst) {
                InstIds[i] = InstIds[NumInst];
                i--;
            } else {
                InstIds[i].m_uiRID = 0xFFFFFFFF;
            }
        }
    }
}
#endif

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
#ifdef SKIP_ASM
void cMultiParticle::remInst(tResourceID resourceID)
{
    for (int i = 0; i < NumInst; i++) {
        if (InstIds[i] == resourceID) {
            NumInst--;
            if (i < NumInst) {
                InstIds[i] = InstIds[NumInst];
            } else {
                InstIds[i].m_uiRID = 0xFFFFFFFF;
            }
            return;
        }
    }
}
#endif

INCLUDE_ASM("object/particlenode", render__14cMultiParticle);
#ifdef SKIP_ASM
// Draws the effect's emitter once at each instance, with the bounding box moved to the instance.
// Each translation row is read in place and copied: t4Matrix::getOffset (by value) computes the matrix address
// first, and a reference-returning getOffset breaks other matches.
void cMultiParticle::render()
{
    for (int i = 0; i < NumInst; i++) {
        tInstanceRecord* instance = cObjectInterface::getWorld()->getInstanceResource(InstIds[i]);
        if (instance != 0) {
            tBoundBox box = BoundBox;
            box.MinPoint += t4Vector(static_cast<const t4Vector&>(instance->m_fmTransform.Rows.Offset));
            box.MaxPoint += t4Vector(static_cast<const t4Vector&>(instance->m_fmTransform.Rows.Offset));
            Emitter->render(box, t4Vector(static_cast<const t4Vector&>(instance->m_fmTransform.Rows.Offset)) + Offset);
        }
    }
}
#endif

INCLUDE_ASM("object/particlenode", writeToReplayFrame__14cMultiParticleP14cBxReplayFrame);
#ifdef SKIP_ASM
void cMultiParticle::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(&MaxInst), 4);
    data->write(reinterpret_cast<const char*>(&NumInst), 4);
    data->write(reinterpret_cast<const char*>(Particle), 0xD8);
    Emitter->writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(&Offset), 0x10);
    data->write(reinterpret_cast<const char*>(&BoundBox), 0x20);
    if (NumInst > 0) {
        data->write(reinterpret_cast<const char*>(InstIds), NumInst * 4);
    }
}
#endif

INCLUDE_RODATA("object/particlenode", D_0048EA00);

INCLUDE_RODATA("object/particlenode", D_0048EA10);

