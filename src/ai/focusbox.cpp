#include "common.h"
#include "ai/focusbox.h"
#include "replay/frameptr.h"
#include "intersect/nash.h"
#include "wscript/wscriptman.h"
#include "ai/ai.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "intersect/bxnash.h"
#include "util/mergesort.h"
#include "realmem.h"

INCLUDE_ASM("ai/focusbox", addcell__10FocusQueryPCQ24nash4Cellb);
#ifdef SKIP_ASM
void FocusQuery::addcell(const nash::Cell* cell, bool isleaf)
{
    for (nash::Node* node = cell->nodesinside[0].head; node; node = node->next) {
        tInstanceRecord* instance = reinterpret_cast<tInstanceRecord*>(node);
        if (cWScriptMan::TheWScriptMan->isFocusInstance(instance)) {
            instances[numinstances++] = instance;
        }
    }
    if (!isleaf) {
        return;
    }
    if (cell->children[0][0][0]) {
        addcell(cell->children[0][0][0], true);
    }
    if (cell->children[0][0][1]) {
        addcell(cell->children[0][0][1], true);
    }
    if (cell->children[0][1][0]) {
        addcell(cell->children[0][1][0], true);
    }
    if (cell->children[0][1][1]) {
        addcell(cell->children[0][1][1], true);
    }
    if (cell->children[1][0][0]) {
        addcell(cell->children[1][0][0], true);
    }
    if (cell->children[1][0][1]) {
        addcell(cell->children[1][0][1], true);
    }
    if (cell->children[1][1][0]) {
        addcell(cell->children[1][1][0], true);
    }
    if (cell->children[1][1][1]) {
        addcell(cell->children[1][1][1], true);
    }
}
#endif

// FocusCallback::operator() as cFocusMan::update inlines it (no PSP counterpart; the PSP calls it out of line). The
// walk below the cell goes to the out-of-line copy.
static inline void focusVisitCell(const FocusCallback& callback, const nash::Cell& cell, const nash::CellKey& key)
{
    const tBoundBox* boxes = callback.boxes;
    int i = 0;
    for (;;) {
        if (i == callback.numboxes) {
            return;
        }
        float size = ipow2f(key.level);
        bool near = false;
        if ((key.x - 0.2f) * size <= boxes[i].MaxPoint.Vector.X && (key.y - 0.2f) * size <= boxes[i].MaxPoint.Vector.Y
            && (key.z - 0.2f) * size <= boxes[i].MaxPoint.Vector.Z && boxes[i].MinPoint.Vector.X <= (key.x + 1 + 0.2f) * size
            && boxes[i].MinPoint.Vector.Y <= (key.y + 1 + 0.2f) * size && boxes[i].MinPoint.Vector.Z <= (key.z + 1 + 0.2f) * size) {
            near = true;
        }
        if (near) {
            goto found;
        }
        i++;
    }
found:
    {
        bool recurse = key.level < 14;
        callback.query.addcell(&cell, recurse);
        if (recurse) {
            return;
        }
        cell.traverse(callback, key);
    }
}

// Nash::traverse with the focus callback inlined (no PSP counterpart).
static inline void focusVisitOctant(const FocusCallback& callback, const nash::Octant& octant)
{
    if (octant.rootcell) {
        focusVisitCell(callback, *octant.rootcell, octant.rootkey);
    }
}

INCLUDE_ASM("ai/focusbox", update__9cFocusMan);
#ifdef SKIP_ASM
// Updates which world instances are in focus around the focus boxes, then runs their focus scripts. Nothing
// happens unless a box moved 2000 or more, 20 AI ticks passed or there was no update yet. Instances newly in
// focus get flag 0x100, and flag 0x200 follows the update parity (IsEven); those of the last update that weren't
// seen again lose 0x100. The instances that left focus get their down-focus scripts, in resource ID order, then
// those that entered get their up-focus scripts.
void cFocusMan::update()
{
    FocusQuery query;
    query.numinstances = 0;
    bool moved = false;
    tBoundBox boxes[6];
    for (int i = 0; i < NumBoxes; i++) {
        t4Vector position = Boxes[i].Box->getPosition();
        boxes[i].MinPoint = position - kRiderBoxOffset;
        boxes[i].MaxPoint = position + kRiderBoxOffset;
        if (~(Boxes[i].Position - position) >= 2000.0f) {
            moved = true;
        }
    }
    if (!moved && LastUpdateTick >= 0 && AITick() - LastUpdateTick < 20) {
        return;
    }
    if (NumBoxes != 0) {
        nash::Nash* nash = SSXApp->getGame()->getNash();
        FocusCallback callback(query, boxes, NumBoxes);
        focusVisitOctant(callback, nash->octant[0][0][0]);
        focusVisitOctant(callback, nash->octant[0][0][1]);
        focusVisitOctant(callback, nash->octant[0][1][0]);
        focusVisitOctant(callback, nash->octant[0][1][1]);
        focusVisitOctant(callback, nash->octant[1][0][0]);
        focusVisitOctant(callback, nash->octant[1][0][1]);
        focusVisitOctant(callback, nash->octant[1][1][0]);
        focusVisitOctant(callback, nash->octant[1][1][1]);
    }
    LastUpdateTick = AITick();
    for (int i = 0; i < NumBoxes; i++) {
        t4Vector position = Boxes[i].Box->getPosition();
        Boxes[i].Position = position;
    }

    tInstanceRecord* focusinstances[256];
    tInstanceRecord* unfocusinstances[256];
    int numfocusinstances = 0;
    int numunfocusinstances = 0;
    IsEven = !IsEven;
    for (int i = 0; i < query.numinstances; i++) {
        tInstanceRecord* instance = query.instances[i];
        if (!(instance->m_iFlags & 0x100)) {
            focusinstances[numfocusinstances++] = instance;
            instance->m_iFlags |= 0x100;
        }
        if (IsEven) {
            instance->m_iFlags &= ~0x200U;
        } else {
            instance->m_iFlags |= 0x200;
        }
    }
    for (int i = 0; i < NumFocusInstances; i++) {
        tInstanceRecord* instance = FocusInstances[i];
        if (((instance->m_iFlags & 0x200) == 0) != IsEven) {
            unfocusinstances[numunfocusinstances++] = instance;
            instance->m_iFlags &= ~0x100U;
        }
    }
    NumFocusInstances = query.numinstances;
    MEM_copy(FocusInstances, query.instances, query.numinstances * sizeof(tInstanceRecord*));
    tInstanceRecord* sorted[256];
    if (numunfocusinstances) {
        mergesort(unfocusinstances, unfocusinstances + numunfocusinstances, sorted, InstanceCompare());
        for (int i = 0; i < numunfocusinstances; i++) {
            cWScriptMan::TheWScriptMan->downFocusScript(sorted[i]);
        }
    }
    if (numfocusinstances) {
        mergesort(focusinstances, focusinstances + numfocusinstances, sorted, InstanceCompare());
        for (int i = 0; i < numfocusinstances; i++) {
            cWScriptMan::TheWScriptMan->upFocusScript(sorted[i]);
        }
    }
}
#endif

INCLUDE_ASM("ai/focusbox", addfocusinstance__9cFocusManP15tInstanceRecord);
#ifdef SKIP_ASM
// Marks the instance as a focus instance (0x100); 0x200 is cleared on even updates and set otherwise.
void cFocusMan::addfocusinstance(tInstanceRecord* inst)
{
    inst->m_iFlags |= 0x100;
    if (IsEven) {
        inst->m_iFlags &= ~0x200u;
    } else {
        inst->m_iFlags |= 0x200;
    }
    FocusInstances[NumFocusInstances++] = inst;
}
#endif

INCLUDE_ASM("ai/focusbox", purgesection__9cFocusManUi);
#ifdef SKIP_ASM
// Drops the focus instances that belong to a section being unloaded, compacting the list in place.
void cFocusMan::purgesection(unsigned int sectionid)
{
    int kept = 0;
    for (int i = 0; i < NumFocusInstances; i++) {
        tInstanceRecord* instance = FocusInstances[i];
        if (instance->m_RID.m_bfRID.m_uiSectionID != sectionid) {
            FocusInstances[kept] = instance;
            kept++;
        }
    }
    NumFocusInstances = kept;
}
#endif

INCLUDE_ASM("ai/focusbox", reset__9cFocusMan);
#ifdef SKIP_ASM
// Empties the focus list, clearing the focus mark (0x100) that adding an instance set in its flags.
void cFocusMan::reset()
{
    for (int i = 0; i < NumFocusInstances; i++) {
        FocusInstances[i]->m_iFlags &= 0xFFFFFEFF;
    }
    NumFocusInstances = 0;
    LastUpdateTick = -1;
}
#endif

INCLUDE_ASM("ai/focusbox", addbox__9cFocusManP9cFocusBox);
#ifdef SKIP_ASM
void cFocusMan::addbox(cFocusBox* fb)
{
    forceupdate();
    Boxes[NumBoxes].Box = fb;
    Boxes[NumBoxes].Position = fb->getPosition();
    NumBoxes++;
}
#endif

INCLUDE_ASM("ai/focusbox", removebox__9cFocusManP9cFocusBox);
#ifdef SKIP_ASM
// Removes the box's record and moves the later records down.
void cFocusMan::removebox(cFocusBox* fb)
{
    forceupdate();
    for (int i = 0; i < NumBoxes; i++) {
        if (Boxes[i].Box == fb) {
            for (i++; i < NumBoxes; i++) {
                Boxes[i - 1] = Boxes[i];
            }
            NumBoxes--;
            return;
        }
    }
}
#endif

INCLUDE_ASM("ai/focusbox", writeToReplayFrame__9cFocusManP15cReplayFramePtr);
#ifdef SKIP_ASM
// The box count isn't saved, only each box's position.
void cFocusMan::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(&LastUpdateTick), sizeof(LastUpdateTick));
    for (int i = 0; i < NumBoxes; i++) {
        data->write(reinterpret_cast<const char*>(&Boxes[i].Position), sizeof(Boxes[i].Position));
    }
    data->write(reinterpret_cast<const char*>(&NumFocusInstances), sizeof(NumFocusInstances));
    for (int j = 0; j < NumFocusInstances; j++) {
        data->writeReplayInstance(FocusInstances[j]);
    }
}
#endif

INCLUDE_ASM("ai/focusbox", readFromReplayFrame__9cFocusManP15cReplayFramePtr);
#ifdef SKIP_ASM
// Restores what writeToReplayFrame saved and marks the focus instances again (as reset, 0x100; 0x200 is
// cleared).
void cFocusMan::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&LastUpdateTick), sizeof(LastUpdateTick));
    for (int i = 0; i < NumBoxes; i++) {
        data->read(reinterpret_cast<char*>(&Boxes[i].Position), sizeof(Boxes[i].Position));
    }
    IsEven = true;
    data->read(reinterpret_cast<char*>(&NumFocusInstances), sizeof(NumFocusInstances));
    for (int j = 0; j < NumFocusInstances; j++) {
        tInstanceRecord* instance = data->readReplayInstance();
        instance->m_iFlags = (instance->m_iFlags | 0x100) & 0xFFFFFDFF;
        FocusInstances[j] = instance;
    }
}
#endif

