#include "common.h"
#include "bx/replayframe.h"
#include "object/counternode.h"
#include "wscript/wscriptargs.h"

INCLUDE_ASM("object/counternode", __12cCounterNodeiP15tInstanceRecordP16tMakeCounterData);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int id, tInstanceRecord* instance, tMakeCounterData* data)
    : cInstanceNode(id, ATYPE_COUNTER, instance)
{
    // Retail reads only the low half of the start count.
    Count = static_cast<short>(data->StartCount);
    Counted = 0;
}
#endif

INCLUDE_ASM("object/counternode", __12cCounterNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cCounterNode::cCounterNode(const int id, cBxReplayFrame* data) : cInstanceNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cCounterNodeState*>(this)), sizeof(cCounterNodeState));
}
#endif

INCLUDE_ASM("object/counternode", update__12cCounterNode);
#ifdef SKIP_ASM
// When the count runs out the node expires once (Count becomes -1).
void cCounterNode::update()
{
    if (Count == 0) {
        Count = -1;
        expire(true);
    }
}
#endif

INCLUDE_ASM("object/counternode", signal__12cCounterNodeif);
#ifdef SKIP_ASM
// Signals 500-502 count the instance down. Values 1-10 pick a bit: 500 counts each bit once, 501 also needs the
// bit before it (except bit 1), and 502 always counts.
void cCounterNode::signal(int signal, float value)
{
    int bit = 0;
    bool count = false;
    if (value == 1.0f) {
        bit = 0x1;
    } else if (value == 2.0f) {
        bit = 0x2;
    } else if (value == 3.0f) {
        bit = 0x4;
    } else if (value == 4.0f) {
        bit = 0x8;
    } else if (value == 5.0f) {
        bit = 0x10;
    } else if (value == 6.0f) {
        bit = 0x20;
    } else if (value == 7.0f) {
        bit = 0x40;
    } else if (value == 8.0f) {
        bit = 0x80;
    } else if (value == 9.0f) {
        bit = 0x100;
    } else if (value == 10.0f) {
        bit = 0x200;
    }
    if (signal == 500) {
        if (!(Counted & bit)) {
            Counted |= bit;
            count = true;
        }
    } else if (signal == 501) {
        if (!(Counted & bit)) {
            if (value == 1.0f) {
                Counted |= 1;
                count = true;
            } else if (Counted & (bit >> 1)) {
                Counted |= bit;
                count = true;
            }
        }
    } else {
        count = signal == 502;
    }
    if (count && Count > 0) {
        Count--;
    }
}
#endif

INCLUDE_ASM("object/counternode", writeToReplayFrame__12cCounterNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cCounterNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cInstanceNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cCounterNodeState*>(this)), sizeof(cCounterNodeState));
}
#endif

