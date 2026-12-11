#include "common.h"
#include "snd.h"

// A request of a music stream slot (unnamed). Size 0xC.
struct tUnknownSlotRequest {
    /* 0x0 */ int Length;
    /* 0x4 */ int Handle;
    /* 0x8 */ int Position;
};

// One music stream slot (unnamed, see gMusicStreamSlots and func_002AEB40).
struct tUnknownMusicSlot {
    /* 0x00 */ int Handle;
    /* 0x04 */ int Patch;
    char Unknown08[4];
    /* 0x0C */ int Volume;
    char Unknown10[0x38];
    /* 0x48 */ int Elapsed;
    /* 0x4C */ int Remaining;
    /* 0x50 */ int PositionTotal;
    /* 0x54 */ int Buffered;
    /* 0x58 */ int Busy;
    /* 0x5C */ int CurrentRequest;
    /* 0x60 */ int Status;
    char Unknown64Bank;
    /* 0x65 */ char Dirty;
    /* 0x66 */ char NumRequests;
    char Unknown67[5];
    /* 0x6C */ tUnknownSlotRequest* Requests;
};

extern tUnknownMusicSlot* gMusicStreamSlots[];

INCLUDE_ASM("_Unknown/func_002AEFA8", PATHI_serviceplayers__Fi);
#ifdef SKIP_ASM
// Refreshes the status of the 24 music slots (or, with reset, only marks them dirty): elapsed and remaining time,
// buffered amount, volume and the current request (devvy: pathxSND_refreshAll).
void PATHI_serviceplayers(int reset)
{
    SNDSYS_entercritical();
    for (int i = 0; i < 24; i++) {
        tUnknownMusicSlot* slot = gMusicStreamSlots[i];
        if (slot == 0) {
            continue;
        }
        if (reset != 0) {
            slot->Status = 0;
            slot->Dirty = 1;
            continue;
        }
        int status = -8;
        int elapsed = 0;
        int remaining = 0;
        slot->Busy = 1;
        if (slot->Handle >= 0) {
            tUnknownStreamStatus info;
            SNDREQUESTSTATUS st;
            SNDSAMPLEFORMAT format;
            char buffer[0x70];
            tUnknownPatchInfo patch;
            if (slot->Unknown64Bank != 0) {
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
        slot->Dirty = 0;
    }
    SNDSYS_leavecritical();
}
#endif
