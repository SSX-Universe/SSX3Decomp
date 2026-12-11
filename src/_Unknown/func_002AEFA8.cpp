#include "common.h"
#include "_Unknown/pathxsnd.h"
#include "snd.h"

extern tPathPlayer* gMusicStreamSlots[];

INCLUDE_ASM("_Unknown/func_002AEFA8", PATHI_serviceplayers__Fi);
#ifdef SKIP_ASM
// Refreshes the status of the 24 music slots (or, with reset, only marks them dirty): elapsed and remaining time,
// buffered amount, volume and the current request (devvy: pathxSND_refreshAll).
void PATHI_serviceplayers(int reset)
{
    SNDSYS_entercritical();
    for (int i = 0; i < 24; i++) {
        tPathPlayer* slot = gMusicStreamSlots[i];
        if (slot == 0) {
            continue;
        }
        if (reset != 0) {
            slot->Status = 0;
            slot->Stopped = 1;
            continue;
        }
        int status = -8;
        int elapsed = 0;
        int remaining = 0;
        slot->Busy = 1;
        if (slot->Handle >= 0) {
            SNDSTREAMSTATUS info;
            SNDREQUESTSTATUS st;
            SNDSAMPLEFORMAT format;
            char buffer[0x70];
            SNDPATCHINFO patch;
            if (slot->IsBankPlayer != 0) {
                if (slot->Patch >= 0 && slot->Requests->Handle >= 0) {
                    status = SNDBANK_patchinfo(slot->Handle, slot->Patch, &format, buffer, &patch);
                    if (status >= 0) {
                        remaining = SNDtimeremaining(slot->Requests->Handle);
                        if (remaining < 0) {
                            remaining = 0;
                            slot->Requests->Handle = -1;
                            goto done;
                        }
                        remaining *= 10;
                        elapsed = (int)((float)(unsigned int)patch.Samples / (float)format.samplerate * 1000.0f) - remaining;
                    }
                    slot->Requests->Position = remaining;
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
                        elapsed = st.currenttime;
                        remaining = st.timetoend;
                        if (elapsed == 0 && remaining == 0) {
                            elapsed = remaining;
                            remaining = slot->Requests[j].Length;
                        }
                        slot->Requests[j].Position = remaining;
                        slot->Buffered += remaining;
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
        }
    done:
        slot->Elapsed = elapsed;
        slot->Remaining = remaining;
        slot->Status = status;
        slot->Stopped = 0;
    }
    SNDSYS_leavecritical();
}
#endif
