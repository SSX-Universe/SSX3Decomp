#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

extern tPathPlayer* gMusicStreamSlots[];

INCLUDE_ASM("_Unknown/func_002AEC58", pathxSND_getposition);
#ifdef SKIP_ASM
// PATHI_serviceplayers for one music slot, returning its elapsed and remaining time through the pointers: -1 for an empty
// slot, -2 for one with no stream, else 0 (devvy: pathxSND_refreshPlayer). As in retail, a playing request's zero
// check tests the pointers rather than the times, and the slot keeps the pointers, not the times.
int pathxSND_getposition(int index, int* elapsed, int* remaining)
{
    tPathPlayer* slot = gMusicStreamSlots[index];
    *elapsed = 0;
    *remaining = 0;
    if (slot == 0) {
        return -1;
    }
    int status = -8;
    slot->Busy = 1;
    if (slot->Handle < 0) {
        return -2;
    }
    slot->Stopped = 1;
    SNDSYS_entercritical();
    SNDSTREAMSTATUS info;
    SNDREQUESTSTATUS st;
    SNDSAMPLEFORMAT format;
    char buffer[0x70];
    SNDPATCHINFO patch;
    if (slot->IsBankPlayer != 0) {
        if (slot->Patch >= 0 && slot->Requests->Handle >= 0) {
            status = SNDBANK_patchinfo(slot->Handle, slot->Patch, &format, buffer, &patch);
            if (status >= 0) {
                *remaining = SNDtimeremaining(slot->Requests->Handle);
                if (*remaining < 0) {
                    *remaining = 0;
                    slot->Requests->Handle = -1;
                    goto done;
                }
                *remaining *= 10;
                *elapsed = (int)((float)(unsigned int)patch.Samples / (float)format.samplerate * 1000.0f) - *remaining;
            }
            slot->Requests->Position = *remaining;
            slot->PositionTotal = slot->Requests->Length;
            slot->Volume = SNDCTRL_getprogvol(slot->Requests->Handle);
            slot->CurrentRequest = slot->Requests->Handle;
        }
    } else {
        status = SNDSTRM_status(slot->Handle, &info);
        slot->PositionTotal = 0;
        if (info.Unknown0 >= slot->NumRequests) {
            slot->Busy = 0;
        }
        for (int j = 0; j < slot->NumRequests; j++) {
            slot->Requests[j].Position = 0;
            if (slot->Requests[j].Handle < 0) {
                continue;
            }
            SNDSTRM_requeststatus(slot->Requests[j].Handle, &st);
            switch (st.state) {
            case 1:
                slot->Requests[j].Position = slot->Requests[j].Length;
                slot->Buffered += slot->Requests[j].Length;
                slot->PositionTotal += st.timebuffered;
                slot->Busy = 0;
                slot->CurrentRequest = slot->Requests[j].Handle;
                break;
            case 0:
            case 2:
                *elapsed = st.currenttime;
                *remaining = st.timetoend;
                        if (elapsed == 0 && remaining == 0) {
                            *elapsed = 0;
                            *remaining = slot->Requests[j].Length;
                        }
                slot->Requests[j].Position = *remaining;
                slot->Buffered += *remaining;
                slot->PositionTotal += st.timebuffered;
                if (st.timebuffered < st.timetoend) {
                    slot->Busy = 0;
                }
                slot->CurrentRequest = slot->Requests[j].Handle;
                break;
            default:
                slot->Requests[j].Handle = -1;
                break;
            }
        }
        slot->Volume = SNDSTRM_getprogvol(slot->Handle);
    }
done:
    slot->Elapsed = reinterpret_cast<int>(elapsed);
    slot->Remaining = reinterpret_cast<int>(remaining);
    slot->Status = status;
    slot->Stopped = 0;
    SNDSYS_leavecritical();
    return 0;
}
#endif
