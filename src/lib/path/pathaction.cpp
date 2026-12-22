// EA PathFinder: pathaction. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
// No lastwhile/lastendif statics in this version: it has PATHI_skiptoendwhile/PATHI_conditiondone instead of
// NFL Street 2's PATHI_restoretolastwhile.
#include "common.h"
#include "lib/path/pathi.h"

// EA PathFinder: running the actions of an event.


INCLUDE_RODATA("lib/path/pathaction", D_004959D0);

INCLUDE_ASM("lib/path/pathaction", PATHI_serviceaction__FP9PATHEVENTP10PATHACTION);
#ifdef SKIP_ASM
// 99.91%: same behaviour, see docs/problematic_functions.md.
// Runs one action of an event on each track it names. Returns nonzero once the action is done.
int PATHI_serviceaction(PATHEVENT* event, PATHACTION* action)
{
    unsigned int data = action->Operand;
    int saved = pfstate->NumEvents;
    int result = 0;
    int x;
    PATHFINDNODE* node;
    int i;
    PATHTRACK save;
    PATHBEATINFO info;

    for (i = 0; i < 24; i++) {
        PATHTRACK* track;

        // The bit is set and shifted in place, so the 1 and the shift share a register as in retail.
        unsigned int bit = 1;
        bit <<= i;
        if (!(action->TrackMask & bit)) {
            continue;
        }
        track = PATHI_gettrackptr((action->TrackMask & (0xFF000000 & pfstate->Handle)) | bit);
        if (!track) {
            continue;
        }
        switch ((unsigned int)action->ControlBytes.Operation) {
        case 2: // wait for a time
            if (milliseconds - event->ActionStartedAt >= data) {
                action->Control |= 0x4000000;
            }
            break;
        case 3: { // wait for a point in the track
            unsigned int mode;
            pathxSND_invalidate(track->Sound);
            if (PATHI_beatinfo(track, &info) < 0) {
                break;
            }
            action->ControlBytes.Operation = 2;
            mode = (action->Operand >> 4) & 0xF;
            switch (mode) {
            case 0:
                action->Operand = info.BeatRemaining;
                break;
            case 1:
                action->Operand = info.BarRemaining;
                break;
            case 2:
                action->Operand = info.Remaining;
                break;
            case 3: {
                node = (PATHFINDNODE*)((char*)pfstate->Map + pfstate->NodeOffsets[track->Node] * 4);
                if (!(action->Operand & 0xF)) {
                    action->Operand = (action->Operand & 0xFF000FFF) | ((node->LinkAndSync >> 20) << 12);
                    action->Operand = ((int)action->Operand & ~0xF) | 1;
                }
                if (((action->Operand >> 12) & 0xFFF) != node->LinkAndSync >> 20) {
                    action->ControlBytes.Operation = 2;
                    action->Operand = info.Remaining;
                    event->ActionStartedAt = milliseconds;
                } else {
                    action->ControlBytes.Operation = mode;
                }
                break;
            }
            }
            break;
        }
        case 4: { // branch to a node
            int target;
            int part;
            int current;
            save = *track;
            target = (short)data;
            part = (int)(data << 8) >> 24;

            if ((unsigned int)(target + 0x1F) < 0x10) {
                target = pfstate->Variables[-target & 0xF];
            }
            if (part < -0xF && target >= -0x1F) {
                part = pfstate->Variables[-part & 0xF];
            }
            if (target < 0 || pfstate->Map->NumNodes < target) {
                if (debugchannels & 0x20) {
                    PATHI_printf("PATHACTION_BRANCHTO got a bad node ID. A part was probably removed from an event... ID = %d, \n", target);
                }
                target = -1;
            } else if (target == -0x21) {
                target = track->Node;
            } else if (part == -0x20) {
                part = pfstate->MasterPart;
            }
            if (part >= 0) {
                unsigned int n;
                for (n = 0; n < pfstate->Map->NumNodes; n++) {
                    node = (PATHFINDNODE*)((char*)pfstate->Map + pfstate->NodeOffsets[n] * 4);
                    if (((node->Word0 >> 21) & 0x3F) == part && node->Sample == 0 && --target == 0) {
                        target = n;
                        break;
                    }
                }
                if (n >= pfstate->Map->NumNodes) {
                    target = -1;
                }
            }
            current = track->Node;
            if (data & 0x1000000) {
                pathxSND_stop(track->Sound);
            } else if (track->StartTime && !track->Streamed) {
                PATHI_trackstatus(track);
                if (track->State != 2 && track->State != 5) {
                    result = -9999;
                }
            }
            if (result != -9999) {
                track->Node = PATHI_enternode(current, target, track->Controller);
                result = PATHI_queuenode(track);
            }
            if (result >= 0) {
                action->Control |= 0x4000000;
            } else if (result != -9999) {
                pfstate->NumEvents = saved;
                *track = save;
            }
            break;
        }
        case 5:
            pathxSND_pause(track->Sound, data & 1);
            track->Paused = data & 1;
            action->Control |= 0x4000000;
            break;
        case 6:
            pfstate->Fades[0].Type = (int)(data << 17) >> 25;
            pfstate->Fades[0].Time = data >> 16;
            PATHI_customvolumefade(track, (signed char)data, (int)(data << 17) >> 25);
            action->Control |= 0x4000000;
            break;
        case 11:
            pfstate->Fades[1].Type = (int)(data << 17) >> 25;
            pfstate->Fades[1].Time = data >> 16;
            PATHI_customsfxfade(track, (signed char)data, (int)(data << 17) >> 25);
            action->Control |= 0x4000000;
            break;
        case 16:
            pfstate->Fades[2].Type = (int)(data << 17) >> 25;
            pfstate->Fades[2].Time = data >> 16;
            PATHI_customdrylevelfade(track, (signed char)data, (int)(data << 17) >> 25);
            action->Control |= 0x4000000;
            break;
        case 7:
            pathxSND_setfxlevel(track->Sound, (signed char)data, (signed char)(data >> 8));
            action->Control |= 0x4000000;
            break;
        case 8:
            pathxSND_setdrylevel(track->Sound, (signed char)data);
            action->Control |= 0x4000000;
            break;
        case 12: {
            PATHEVENT* next =
                PATHI_copyevent((PATHEVENT*)((char*)pfstate->Map + pfstate->EventOffsets[(signed char)data] * 4));
            PATHI_addevent(pfstate->Handle, next);
            action->Control |= 0x4000000;
            break;
        }
        case 13:
        case 14:
        case 15:
            if ((signed char)data == -1) {
                PATHI_clearalleventfilters();
            } else {
                PATHI_seteventfilter((PATHEVENT*)((char*)pfstate->Map + pfstate->EventOffsets[(signed char)data] * 4),
                                     (signed char)(data >> 8));
            }
            action->Control |= 0x4000000;
            break;
        case 9:
            track->Level = data;
            PATHI_volume(track, track->Volume);
            action->Control |= 0x4000000;
            break;
        case 10: // set a variable
            if ((data << 8) >> 24 < 0x10) {
                if ((short)data == -0x21) {
                    data &= 0xFFFF0000;
                    data |= (unsigned short)track->Node;
                } else if ((short)data == -0x20) {
                    data &= 0xFFFF0000;
                    data |= (unsigned short)pfstate->MasterPart;
                }
                pfstate->Variables[(int)(data << 8) >> 24] = data;
            }
            action->Control |= 0x4000000;
            break;
        case 1: // test, and skip the block when false
            switch ((action->Control >> 16) & 0xF) {
            case 0:
                action->Control |= 0x4000000;
                break;
            case 1: {
                int state = PATHI_trackstatus(track);
                if (data == 5) {
                    if (state == 2) {
                        action->Control |= 0x4000000;
                    }
                } else if (data == 6) {
                    action->ControlBits.Test = 2;
                    action->ControlBits.Negate = 1;
                    action->ControlBits.Done = 1;
                    // The node read into an int (lh, sign-extended) and stored as the low half.
                    int current = track->Node;
                    action->OperandHalves.Low = current;
                    action->OperandHalves.High = 0;
                    break;
                }
                if (data == state) {
                    action->Control |= 0x4000000;
                }
                break;
            }
            case 2: {
                node = (PATHFINDNODE*)((char*)pfstate->Map + pfstate->NodeOffsets[(short)data] * 4);
                switch ((action->Control >> 23) & 7) {
                case 0:
                    action->Control |= 0x4000000;
                    break;
                case 1:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->Node == (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (node && node->Sample == 0 && track->NextNode &&
                            (node->LinkAndSync & 0xFFF00000) == (track->NextNode->LinkAndSync & 0xFFF00000)) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->NextNode && ((track->NextNode->Word0 >> 21) & 0x3F) == (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 2:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->Node != (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (track->NextNode && node && node->Sample == 0 &&
                            (node->LinkAndSync & 0xFFF00000) != (track->NextNode->LinkAndSync & 0xFFF00000)) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->NextNode && ((track->NextNode->Word0 >> 21) & 0x3F) != (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 3:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->Node > (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (track->NextNode && node && node->Sample == 0 &&
                            (node->LinkAndSync >> 20) < (track->NextNode->LinkAndSync >> 20)) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->NextNode && ((track->NextNode->Word0 >> 21) & 0x3F) > (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 4:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->Node < (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (track->NextNode && node && node->Sample == 0 &&
                            (node->LinkAndSync >> 20) > (track->NextNode->LinkAndSync >> 20)) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->NextNode && ((track->NextNode->Word0 >> 21) & 0x3F) < (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 5:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->Node >= (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (node && node->Sample == 0 && track->NextNode &&
                            (node->LinkAndSync >> 20) <= (track->NextNode->LinkAndSync >> 20)) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->NextNode && ((track->NextNode->Word0 >> 21) & 0x3F) >= (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    }
                    break;
                case 6:
                    switch ((int)data >> 16) {
                    case 0:
                        if (track->Node <= (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 1:
                        if (node && node->Sample == 0 && track->NextNode &&
                            (node->LinkAndSync >> 20) >= (track->NextNode->LinkAndSync >> 20)) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    case 2:
                        if (track->NextNode && ((track->NextNode->Word0 >> 21) & 0x3F) <= (short)data) {
                            action->Control |= 0x4000000;
                        }
                        break;
                    }
                    break;
                }
                break;
            }
            case 3: {
                x = track->Level;
                switch ((action->Control >> 23) & 7) {
                case 1:
                    if ((int)data == x) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 2:
                    if ((int)data != x) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 3:
                    if (x > (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 4:
                    if (x < (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 5:
                    if (x >= (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 6:
                    if (x <= (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 0:
                    action->Control |= 0x4000000;
                    break;
                }
                break;
            }
            case 5: {
                x = pathxSND_getdrylevel(track->Sound);
                switch ((action->Control >> 23) & 7) {
                case 1:
                    if ((int)data == x) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 2:
                    if ((int)data != x) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 3:
                    if (x > (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 4:
                    if (x < (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 5:
                    if (x >= (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 6:
                    if (x <= (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 0:
                    action->Control |= 0x4000000;
                    break;
                }
                break;
            }
            case 4: {
                x = pathxSND_getfxlevel(track->Sound);
                switch ((action->Control >> 23) & 7) {
                case 1:
                    if ((int)data == x) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 2:
                    if ((int)data != x) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 3:
                    if (x > (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 4:
                    if (x < (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 5:
                    if (x >= (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 6:
                    if (x <= (int)data) {
                        action->Control |= 0x4000000;
                    }
                    break;
                case 0:
                    action->Control |= 0x4000000;
                    break;
                }
                break;
            }
            }
            if (!(action->Control & 0x4000000)) {
                PATHI_skiptoendwhile(action, (PATHACTION*)((char*)event + event->Flags.Bits.NumActions * 0x10));
            }
            if (action->Control & 0x400000) {
                action->Control = (action->Control & ~0x4000000) | (((((int)action->Control >> 26) ^ 1) & 1) << 26);
            }
            if ((action->Control & 0x300000) == 0x100000 || (action->Control & 0x300000) == 0x200000) {
                if (action->Control & 0x4000000) {
                    PATHI_conditiondone(action, (action->Control >> 26) & 1,
                                        (PATHACTION*)((char*)event + event->Flags.Bits.NumActions * 0x10));
                }
                action->Control |= 0x4000000;
            }
            break;
        default:
            action->Control |= 0x4000000;
            break;
        }
    }
    return (action->Control >> 26) & 1;
}
#endif

INCLUDE_ASM("lib/path/pathaction", PATHI_addaction__FP9PATHEVENTP10PATHACTION);
#ifdef SKIP_ASM
// Appends an action to the event and counts it.
void PATHI_addaction(PATHEVENT* event, PATHACTION* action)
{
    PATHACTION* actions = event->Actions;
    unsigned int index = event->Flags.Bits.NumActions;
    event->Flags.Bits.NumActions = index + 1;
    actions[index] = *action;
}
#endif

INCLUDE_ASM("lib/path/pathaction", PATHI_conditiondone__FP10PATHACTIONiT0);
#ifdef SKIP_ASM
// Marks the actions after a test as done (skipped) up to the end of its block. Walks the actions after `action` up to
// `end`: a test (operation 1) whose block bits are 0x100000 opens a nested block, 0x200000 or 0x300000 closes one, and
// a close at depth 0 counts `count` down. Every action reached while `count` is below 1 is marked; it stops once
// `count` is below 0.
void PATHI_conditiondone(PATHACTION* action, int count, PATHACTION* end)
{
    int depth = 0;
    PATHACTION* next = action + 1;
    while (next <= end && count >= 0) {
        if (next->ControlBytes.Operation == 1) {
            unsigned int block = next->Control & 0x300000;
            if (block == 0x100000) {
                depth++;
            } else if (block == 0x300000) {
                if (depth-- < 1) {
                    count--;
                }
            } else if (block == 0x200000) {
                if (depth-- < 1) {
                    count--;
                }
            }
        }
        if (count < 1) {
            next->Control |= 0x4000000;
        }
        next++;
    }
}
#endif

INCLUDE_ASM("lib/path/pathaction", PATHI_skiptoendwhile__FP10PATHACTIONT0);
#ifdef SKIP_ASM
// Marks the actions after `action` up to `end` (inclusive) as done, stopping at the next test (operation 1).
void PATHI_skiptoendwhile(PATHACTION* action, PATHACTION* end)
{
    action++;
    while (action <= end && action->ControlBytes.Operation != 1) {
        action->Control |= 0x4000000;
        action++;
    }
}
#endif

INCLUDE_ASM("lib/path/pathaction", PATHI_skipnextaction__FP10PATHACTIONT0);
#ifdef SKIP_ASM
// Marks the action after `action` as done, unless that is past `end`.
void PATHI_skipnextaction(PATHACTION* action, PATHACTION* end)
{
    action++;
    if (end >= action) {
        action->Control |= 0x4000000;
    }
}
#endif

INCLUDE_ASM("lib/path/pathaction", PATH_trackstatus__FUi);
#ifdef SKIP_ASM
int PATH_trackstatus(unsigned int trackhandle)
{
    return PATHI_trackstatus(PATHI_gettrackptr(trackhandle));
}
#endif

INCLUDE_ASM("lib/path/pathaction", PATHI_trackstatus__FP9PATHTRACK);
#ifdef SKIP_ASM
// Works out and stores a track's play state (+0x100): 2 idle, 3 waiting, 4 due, 7 playing, 5 near the end. Returns
// it, or 1 for a null track.
int PATHI_trackstatus(PATHTRACK* track)
{
    PATHBEATINFO info;
    unsigned int start;
    int state;
    if (track == 0) {
        return 1;
    }
    {
        start = track->StartTime;
        track->State = 2;
        if (start != 0) {
            if (milliseconds >= start) {
                track->State = 4;
            } else {
                track->State = 3;
            }
        } else if (track->Node >= 0) {
            track->State = 7;
            if (PATHI_beatinfo(track, &info) >= 0 &&
                (unsigned int)(track->Latency + pfstate->ServiceStep) >= (unsigned int)info.Remaining) {
                track->State = 5;
            }
        }
        state = track->State;
    }
    return state;
}
#endif
