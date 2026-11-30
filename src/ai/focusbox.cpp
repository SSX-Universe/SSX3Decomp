#include "common.h"
#include "ai/focusbox.h"
#include "replay/frameptr.h"

INCLUDE_ASM("ai/focusbox", addcell__10FocusQueryPCQ24nash4Cellb);

INCLUDE_ASM("ai/focusbox", update__9cFocusMan);

INCLUDE_ASM("ai/focusbox", addfocusinstance__9cFocusManP15tInstanceRecord);
#ifdef SKIP_ASM
// Marks the instance as a focus instance (0x100); 0x200 is cleared on even updates and set otherwise.
void cFocusMan::addfocusinstance(tInstanceRecord* instance)
{
    instance->m_iFlags |= 0x100;
    if (IsEven) {
        instance->m_iFlags &= ~0x200u;
    } else {
        instance->m_iFlags |= 0x200;
    }
    FocusInstances[NumFocusInstances++] = instance;
}
#endif

INCLUDE_ASM("ai/focusbox", purgesection__9cFocusManUi);
#ifdef SKIP_ASM
// Drops the focus instances that belong to a section being unloaded, compacting the list in place.
void cFocusMan::purgesection(unsigned int section)
{
    int kept = 0;
    for (int i = 0; i < NumFocusInstances; i++) {
        tInstanceRecord* instance = FocusInstances[i];
        if (instance->m_RID.m_Section != section) {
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
void cFocusMan::addbox(cFocusBox* box)
{
    forceupdate();
    Boxes[NumBoxes].Box = box;
    Boxes[NumBoxes].Position = box->getPosition();
    NumBoxes++;
}
#endif

INCLUDE_ASM("ai/focusbox", removebox__9cFocusManP9cFocusBox);
#ifdef SKIP_ASM
// Removes the box's record and moves the later records down.
void cFocusMan::removebox(cFocusBox* box)
{
    forceupdate();
    for (int i = 0; i < NumBoxes; i++) {
        if (Boxes[i].Box == box) {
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
void cFocusMan::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(&LastUpdateTick), sizeof(LastUpdateTick));
    for (int i = 0; i < NumBoxes; i++) {
        frame->write(reinterpret_cast<const char*>(&Boxes[i].Position), sizeof(Boxes[i].Position));
    }
    frame->write(reinterpret_cast<const char*>(&NumFocusInstances), sizeof(NumFocusInstances));
    for (int j = 0; j < NumFocusInstances; j++) {
        frame->writeReplayInstance(FocusInstances[j]);
    }
}
#endif

INCLUDE_ASM("ai/focusbox", readFromReplayFrame__9cFocusManP15cReplayFramePtr);
#ifdef SKIP_ASM
// Restores what writeToReplayFrame saved and marks the focus instances again (as reset, 0x100; 0x200 is
// cleared).
void cFocusMan::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(&LastUpdateTick), sizeof(LastUpdateTick));
    for (int i = 0; i < NumBoxes; i++) {
        frame->read(reinterpret_cast<char*>(&Boxes[i].Position), sizeof(Boxes[i].Position));
    }
    IsEven = true;
    frame->read(reinterpret_cast<char*>(&NumFocusInstances), sizeof(NumFocusInstances));
    for (int j = 0; j < NumFocusInstances; j++) {
        tInstanceRecord* instance = frame->readReplayInstance();
        instance->m_iFlags = (instance->m_iFlags | 0x100) & 0xFFFFFDFF;
        FocusInstances[j] = instance;
    }
}
#endif

