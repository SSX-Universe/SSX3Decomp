#include "common.h"
#include "replay/frame.h"

INCLUDE_ASM("replay/frame", func_0026D988);

INCLUDE_ASM("replay/frame", func_0026DA88);

INCLUDE_ASM("replay/frame", func_0026DB88);

INCLUDE_ASM("replay/frame", restoreFrame__7cReplayP12cReplayFrame);

INCLUDE_ASM("replay/frame", cReplay_restoreFrame);

INCLUDE_ASM("replay/frame", cReplay_restoreBucket);

INCLUDE_ASM("replay/frame", applyBucket__7cReplayi);

INCLUDE_ASM("replay/frame", cReplay_restoreObject);

INCLUDE_ASM("replay/frame", cReplay_restoreDeadBucket);

INCLUDE_ASM("replay/frame", func_0026E448);

INCLUDE_ASM("replay/frame", func_0026E468);

INCLUDE_ASM("replay/frame", func_0026E490);

INCLUDE_ASM("replay/frame", func_0026E4B8);

INCLUDE_ASM("replay/frame", func_0026E528);

INCLUDE_ASM("replay/frame", func_0026E568);

INCLUDE_ASM("replay/frame", __16cReplayFrameList);
#ifdef SKIP_ASM
cReplayFrameList::cReplayFrameList()
{
    Head = 0;
    Tail = 0;
    NumFrames = 0;
}
#endif

INCLUDE_ASM("replay/frame", reset__16cReplayFrameList);
#ifdef SKIP_ASM
void cReplayFrameList::reset()
{
    Head = 0;
    Tail = 0;
    NumFrames = 0;
}
#endif

INCLUDE_ASM("replay/frame", addFrame__16cReplayFrameListP12cReplayFrame);
#ifdef SKIP_ASM
// Appends a frame at the head (newest end). Debug builds also assert that the frame
// is not already in the list.
void cReplayFrameList::addFrame(cReplayFrame* frame)
{
    frame->Prev = Head;
    frame->Next = 0;

    if (Head) {
        Head->Next = frame;
    }
    Head = frame;

    if (!Tail) {
        Tail = frame;
    }

    NumFrames++;
}
#endif

INCLUDE_ASM("replay/frame", remFrame__16cReplayFrameListP12cReplayFrame);
#ifdef SKIP_ASM
// Unlinks a frame from anywhere in the list.
void cReplayFrameList::remFrame(cReplayFrame* frame)
{
    if (frame == Tail) {
        Tail = frame->Next;
    }
    if (frame == Head) {
        Head = frame->Prev;
    }

    if (frame->Next) {
        frame->Next->Prev = frame->Prev;
    }
    if (frame->Prev) {
        frame->Prev->Next = frame->Next;
    }

    frame->Next = 0;
    frame->Prev = 0;
    NumFrames--;
}
#endif

INCLUDE_ASM("replay/frame", remTail__16cReplayFrameList);
#ifdef SKIP_ASM
// Removes and returns the oldest frame.
cReplayFrame* cReplayFrameList::remTail()
{
    cReplayFrame* frame = Tail;
    remFrame(frame);
    return frame;
}
#endif

INCLUDE_ASM("replay/frame", func_0026E6A0);

