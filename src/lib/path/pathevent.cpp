// EA PathFinder: pathevent. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
#include "common.h"
#include "string.h"
#include "lib/path/pathi.h"


// The inline keeps PATH_event's mask tests from being hoisted out of its loop.
static __inline__ unsigned int UnkHas(unsigned int a, unsigned int b) { return a & b; }

INCLUDE_ASM("lib/path/pathevent", PATH_event__FiUi);
#ifdef SKIP_ASM
// Queues a copied event on every loaded project whose class and group bits include top. Returns -13 at the first full
// queue (the projects before it keep the event), -8 when no project matched, else 0.
static inline int PATHI_queueevent(PATHEVENT* event, unsigned int top)
{
    int err = -8;
    for (int k = 0; k < 4; k++) {
        int n;
        if (pfstates[k].Map == 0)
            continue;
        if ((pfstates[k].Handle & top) != top)
            continue;
        n = pfstates[k].NumEvents;
        if (n >= 16) {
            return -13;
        }
        err = 0;
        event->CreatedAt = event->ActionStartedAt = PATH_milliseconds();
        pfstates[k].Events[n] = event;
        n++;
        pfstates[k].NumEvents = n;
    }
    return err;
}

// Posts event eventID (bits 8-11: the group; low byte: the event) to the projects tracks selects: the event is copied
// into the pool of the first matching project and queued on every project of the same class and group. Returns 0, -8
// when nothing was queued, -13 for a bad event or a full queue, -18 when the library is not ready.
int PATH_event(int tracks, unsigned int eventID)
{
    short prog = eventID;
    int result = 0;
    unsigned int bit;
    unsigned int i;
    if (inited == 0 || pflock != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    bit = 0x1000000 << ((prog & 0xF00) >> 8);
    prog &= 0xFF;
    for (i = 0; i < 4; i++) {
        unsigned int handle;
        PathMapHeader* map;
        PATHEVENT* event;
        unsigned int top;
        if (pfstates[i].Map == 0)
            continue;
        handle = pfstates[i].Handle;
        if (UnkHas(handle, bit) == 0)
            continue;
        if (UnkHas(handle & 0x0F000000, tracks) == 0)
            continue;
        if (UnkHas(handle & 0xF0000000, tracks) == 0)
            continue;
        if (PATHI_switchproject(i & 0xFF) == 0)
            continue;
        map = pfstate->Map;
        if (prog >= map->NumEvents) {
            result = -13;
            break;
        }
        event = (PATHEVENT*)((char*)map + pfstate->EventOffsets[prog] * 4);
        if (event->Flags.Word & 0x20000000)
            continue;
        event = PATHI_copyevent(event);
        top = pfstates[i].Handle;
        top &= 0xFF000000;
        result = PATHI_queueevent(event, top);
    }
    pflock = 0;
    pfstate = 0;
    return result;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATH_clearallevents__Fi);
#ifdef SKIP_ASM
// Purges the posted events of the projects a mask selects (by class and group bits). Does nothing unless the
// library is up and idle.
void PATH_clearallevents(int projects)
{
    int i, j;
    unsigned int fl, classBits, groupBits;
    if (inited != 0) {
        if (pflock == 0) {
            if (PATHI_switchproject(-1) != 0) {
                for (i = 0; i < 4; i++) {
                    if (pfstates[i].Map != 0) {
                        fl = pfstates[i].Handle;
                        classBits = fl & 0xF0000000;
                        if ((classBits & projects) != 0 && (groupBits = fl & 0x0F000000, (groupBits & projects) != 0)) {
                            if (PATHI_switchproject(i & 0xFF) != 0) {
                                for (j = 0; j < 0x10; j++) {
                                    if (pfstate->Events[j] != 0) {
                                        PATHI_releaseevent(j, PATHEVENT_PURGED);
                                    }
                                }
                            }
                        }
                    }
                }
                pfstate = 0;
                pflock = 0;
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATH_numevents__FUi);
#ifdef SKIP_ASM
// The number of events posted to the first project of the group trackhandle names.
int PATH_numevents(unsigned int trackhandle)
{
    int count = 0;
    int i;
    int j;
    if (!inited || pflock || !PATHI_switchproject(-1)) {
        return -0x12;
    }
    trackhandle &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map && (pfstates[i].Handle & trackhandle)) {
            if (PATHI_switchproject((unsigned char)i)) {
                for (j = 0; j < 0x10; j++) {
                    if (pfstate->Events[j]) {
                        count++;
                    }
                }
                break;
            }
        }
    }
    pflock = 0;
    pfstate = 0;
    return count;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_releaseevent__Fi15PATHEVENTRESULT);
#ifdef SKIP_ASM
// Removes posted event index from the selected project: an event in the project's own pool is removed by moving the
// rest of the pool down over it and adjusting the slots above it; any other event goes to the eventrelease callback
// (if set) with the result. The slot list is then shifted down and the count decremented.
void PATHI_releaseevent(int index, PATHEVENTRESULT result)
{
    PATHEVENT* event = pfstate->Events[index];
    int size = (event->Flags.Bytes.ActionCount & 0x3F) * 16 + 16;
    PATHEVENT save;
    char* end;
    PATHPROJECT* project;
    unsigned int i;
    PATHEVENT** slots;
    save = *event; // dead copy, kept: retail copies the header to the stack
    end = (char*)&pfstate->NumEvents;
    if ((char*)event >= (char*)&pfstate->Events[16] && (char*)event < end) {
        memcpy(event, (char*)event + size, end - (char*)event);
        slots = pfstate->Events;
        for (i = 0; i < 17; i++) {
            PATHEVENT* slotEvent = *slots;
            if (slotEvent > event && (char*)slotEvent < end)
                *slots = (PATHEVENT*)((char*)slotEvent - size);
            slots++;
        }
    } else if (eventrelease) {
        eventrelease((int)event, result);
    }
    project = pfstate;
    project->Events[index] = 0;
    for (index++; index < 16; index++)
        project->Events[index - 1] = project->Events[index];
    pfstate->NumEvents--;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_serviceevent__Fi);
#ifdef SKIP_ASM
// Runs the due actions of posted event index of the selected project and returns how many it got through. An action
// time earlier than the event's creation is made absolute by adding the time, and an action whose time has passed is
// flagged done; the others are run by PATHI_serviceaction, and the first that isn't finished stops the walk.
int PATHI_serviceevent(int index)
{
    PATHEVENT* event = pfstate->Events[index];
    unsigned int i = event->Flags.Bits.ActionIndex;
    int count = 0;
    PATHACTION* action;
    if (i < event->Flags.Bits.NumActions) {
        do {
            action = &event->Actions[i];
            if (action->Time != 0) {
                if (action->Time < event->CreatedAt) {
                    action->Time += milliseconds;
                }
                if (action->Time < milliseconds) {
                    action->Control |= 0x4000000;
                }
            }
            if (!(action->Control & 0x4000000)) {
                if (!PATHI_serviceaction(event, action)) {
                    break;
                }
            }
            count++;
            i++;
            event->ActionStartedAt = milliseconds;
            event->Flags.Bits.ActionIndex++;
        } while (i < event->Flags.Bits.NumActions);
    }
    return count;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_serviceeventqueue__Fv);
#ifdef SKIP_ASM
// Services the selected project's posted events: releases the finished and expired ones and runs the rest. Returns
// the number of actions run.
int PATHI_serviceeventqueue(void)
{
    int i;
    int total = 0;
    for (i = 0; i < 16; i++) {
        PATHEVENT* event;
        int status;
        unsigned int lifetime;
        if (i >= pfstate->NumEvents) {
            pfstate->Events[i] = 0;
            continue;
        }
        event = pfstate->Events[i];
        if (!event) {
            break;
        }
        status = event->Flags.Bits.ActionIndex < event->Flags.Bits.NumActions ? PATHEVENT_PENDING
                                                                                                   : PATHEVENT_FINISHED;
        lifetime = event->Lifetime;
        if (lifetime && event->CreatedAt + lifetime < milliseconds) {
            status = PATHEVENT_EXPIRED;
        }
        if (status) {
            PATHI_releaseevent(i, (PATHEVENTRESULT)status);
            i--;
        } else {
            total += PATHI_serviceevent(i);
        }
    }
    return total;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_addevent__FUiP9PATHEVENT);
#ifdef SKIP_ASM
// Queues event on every project whose class and group bits include those of tracks. Returns 0, -8 when none
// matched, -13 when a queue is full.
int PATHI_addevent(unsigned int tracks, PATHEVENT* event)
{
    unsigned int group = tracks & 0xFF000000;
    int result = -8;
    int i;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map && (pfstates[i].Handle & group) == group) {
            int count = pfstates[i].NumEvents;
            int time;
            if (count >= 0x10) {
                return -0xD;
            }
            result = 0;
            time = PATH_milliseconds();
            event->ActionStartedAt = time;
            event->CreatedAt = time;
            pfstates[i].Events[count++] = event;
            pfstates[i].NumEvents = count;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_copyevent__FP9PATHEVENT);
#ifdef SKIP_ASM
// Copies event into the selected project's event pool, after the events already there. Returns the copy, or 0 when
// the pool is full.
PATHEVENT* PATHI_copyevent(PATHEVENT* event)
{
    PATHPROJECT* project = pfstate;
    char* end = (char*)&project->NumEvents;
    char* top = (char*)&project->Events[16];
    int size = ((event->Flags.Bytes.ActionCount & 0x3F) << 4) + 0x10;
    unsigned int i;
    for (i = 0; i < 0x10; i++) {
        PATHEVENT* used = project->Events[i];
        if ((char*)used >= top && (char*)used < end) {
            top += ((used->Flags.Bytes.ActionCount & 0x3F) << 4) + 0x10;
        }
    }
    if (top + size < end) {
        memcpy(top, event, size);
        return (PATHEVENT*)top;
    }
    if (debugchannels & 0x120) {
        PATHI_printf("PATHI_copyevent : can't add new event, size %d bytes (%d bytes free).\n", size, end - top);
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_eventqueuedaction__FP9PATHEVENTi);
#ifdef SKIP_ASM
// Whether a posted event with the same number as event has an action of the given operation that is done.
int PATHI_eventqueuedaction(PATHEVENT* event, int key)
{
    PATHPROJECT* project = pfstate;
    int i;
    for (i = 0; i < 16; i++) {
        PATHEVENT* queued = project->Events[i];
        if (queued && queued->Flags.Bytes.Id == event->Flags.Bytes.Id) {
            unsigned int j;
            for (j = 0; j < (queued->Flags.Bytes.ActionCount & 0x3F); j++) {
                PATHACTION* action = &queued->Actions[j];
                if (action->ControlBytes.Operation == key) {
                    return (action->Control >> 26) & 1;
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_seteventfilter__FP9PATHEVENTi);
#ifdef SKIP_ASM
// Sets or clears the filter bit (bit 29) of the selected project's map copy of event.
void PATHI_seteventfilter(PATHEVENT* event, int on)
{
    PATHPROJECT* project = pfstate;
    PATHEVENT* entry = (PATHEVENT*)((char*)project->Map + project->EventOffsets[event->Flags.Bytes.Id] * 4);
    if (entry) {
        entry->Flags.Word = (entry->Flags.Word & ~0x20000000) | ((on & 1) << 29);
    }
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_clearalleventfilters__Fv);
#ifdef SKIP_ASM
// Clears the filter bit of every event in the selected project's map.
void PATHI_clearalleventfilters(void)
{
    int i;
    for (i = 0; i < pfstate->Map->NumEvents; i++) {
        PATHEVENT* entry = (PATHEVENT*)((char*)pfstate->Map + pfstate->EventOffsets[i] * 4);
        if (entry) {
            entry->Flags.Word &= ~0x20000000;
        }
    }
}
#endif

INCLUDE_RODATA("lib/path/pathevent", D_00495B48);

