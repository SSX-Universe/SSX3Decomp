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

// A path data (map) file's header; only the field this file uses. Descriptive (NFL Street 2: PathMapHeader_t).
struct PathMapHeader {
    /* 0x00 */ char Unknown00[0xF];
    /* 0x0F */ unsigned char numevents; // descriptive
};

// One action of an event (16 bytes). Field names after NFL Street 2's PathAction_t, whose layout differs.
struct PATHACTION {
    /* 0x00 */ unsigned int trackmask; // the tracks it applies to
    /* 0x04 */ unsigned int time;      // when it is due; 0 when it has none
    /* 0x08 */ union {
        unsigned int word; // bit 26: done (skipped once its time has passed)
        struct {
            unsigned char Unknown08;
            unsigned char operation; // what to do
            unsigned short Unknown0A;
        } b;
    } control;
    /* 0x0C */ unsigned int Unknown0C;
};

// An event: a 16-byte header and its actions. The map file holds the events, and a posted copy goes to the project's
// event pool. Field names after NFL Street 2's PathEvent_t, whose layout differs.
struct PATHEVENT {
    /* 0x00 */ unsigned int createdat;
    /* 0x04 */ unsigned int lifetime;        // 0: no limit
    /* 0x08 */ unsigned int actionstartedat; // the time of the last action passed
    /* 0x0C */ union {
        unsigned int word; // bit 29: filtered (PATH_event skips it)
        struct {
            unsigned char id;          // the event's number
            unsigned char Unknown0D;
            unsigned short actioncount; // the low 6 bits
        } b;
        struct {
            unsigned int Unknown0 : 16;
            unsigned int actioncount : 6;
            unsigned int actionindex : 6; // the next action to run
            unsigned int Unknown28 : 4;
        } bits;
    } Unknown0C;
    /* 0x10 */ PATHACTION actions[0]; // as many as actioncount
};

// descriptive (NFL Street 2: PathProject_t)
// One project's state, 0x928 bytes; only the fields this file uses.
struct PATHPROJECT {
    /* 0x000 */ char Unknown000[0x30];
    /* 0x030 */ unsigned int handle;   // descriptive: the class (bits 28-31) and group (bits 24-27) bits
    /* 0x034 */ PathMapHeader* map;    // 0 while the slot is free
    /* 0x038 */ char Unknown038[8];
    /* 0x040 */ short* eventoffsets;   // descriptive: each event's offset in the map, in words
    /* 0x044 */ char Unknown044[0xDC - 0x44];
    // The posted events; the 17th slot is the start of the event pool (NFL Street 2 has the same overlap).
    /* 0x0DC */ PATHEVENT* events[17];
    /* 0x120 */ char eventpool[0x91C - 0x120];
    /* 0x91C */ int numevents;
    /* 0x920 */ char Unknown920[8];
};

extern PATHPROJECT pfstates[];
extern char D_00495B48[]; // "Can't add new event" message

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
        if (pfstates[k].map == 0)
            continue;
        if ((pfstates[k].handle & top) != top)
            continue;
        n = pfstates[k].numevents;
        if (n >= 16) {
            return -13;
        }
        err = 0;
        event->createdat = event->actionstartedat = PATH_milliseconds();
        pfstates[k].events[n] = event;
        n++;
        pfstates[k].numevents = n;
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
        if (pfstates[i].map == 0)
            continue;
        handle = pfstates[i].handle;
        if (UnkHas(handle, bit) == 0)
            continue;
        if (UnkHas(handle & 0x0F000000, tracks) == 0)
            continue;
        if (UnkHas(handle & 0xF0000000, tracks) == 0)
            continue;
        if (PATHI_switchproject(i & 0xFF) == 0)
            continue;
        map = pfstate->map;
        if (prog >= map->numevents) {
            result = -13;
            break;
        }
        event = (PATHEVENT*)((char*)map + pfstate->eventoffsets[prog] * 4);
        if (event->Unknown0C.word & 0x20000000)
            continue;
        event = PATHI_copyevent(event);
        top = pfstates[i].handle;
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
                    if (pfstates[i].map != 0) {
                        fl = pfstates[i].handle;
                        classBits = fl & 0xF0000000;
                        if ((classBits & projects) != 0 && (groupBits = fl & 0x0F000000, (groupBits & projects) != 0)) {
                            if (PATHI_switchproject(i & 0xFF) != 0) {
                                for (j = 0; j < 0x10; j++) {
                                    if (pfstate->events[j] != 0) {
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
        if (pfstates[i].map && (pfstates[i].handle & trackhandle)) {
            if (PATHI_switchproject((unsigned char)i)) {
                for (j = 0; j < 0x10; j++) {
                    if (pfstate->events[j]) {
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
    PATHEVENT* event = pfstate->events[index];
    int size = (event->Unknown0C.b.actioncount & 0x3F) * 16 + 16;
    PATHEVENT save;
    char* end;
    PATHPROJECT* project;
    unsigned int i;
    PATHEVENT** slots;
    save = *event; // dead copy, kept: retail copies the header to the stack
    end = (char*)&pfstate->numevents;
    if ((char*)event >= (char*)&pfstate->events[16] && (char*)event < end) {
        memcpy(event, (char*)event + size, end - (char*)event);
        slots = pfstate->events;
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
    project->events[index] = 0;
    for (index++; index < 16; index++)
        project->events[index - 1] = project->events[index];
    pfstate->numevents--;
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_serviceevent__Fi);
#ifdef SKIP_ASM
// Runs the due actions of posted event index of the selected project and returns how many it got through. An action
// time earlier than the event's creation is made absolute by adding the time, and an action whose time has passed is
// flagged done; the others are run by PATHI_serviceaction, and the first that isn't finished stops the walk.
int PATHI_serviceevent(int index)
{
    PATHEVENT* event = pfstate->events[index];
    unsigned int i = event->Unknown0C.bits.actionindex;
    int count = 0;
    PATHACTION* action;
    if (i < event->Unknown0C.bits.actioncount) {
        do {
            action = &event->actions[i];
            if (action->time != 0) {
                if (action->time < event->createdat) {
                    action->time += milliseconds;
                }
                if (action->time < milliseconds) {
                    action->control.word |= 0x4000000;
                }
            }
            if (!(action->control.word & 0x4000000)) {
                if (!PATHI_serviceaction(event, action)) {
                    break;
                }
            }
            count++;
            i++;
            event->actionstartedat = milliseconds;
            event->Unknown0C.bits.actionindex++;
        } while (i < event->Unknown0C.bits.actioncount);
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
        if (i >= pfstate->numevents) {
            pfstate->events[i] = 0;
            continue;
        }
        event = pfstate->events[i];
        if (!event) {
            break;
        }
        status = event->Unknown0C.bits.actionindex < event->Unknown0C.bits.actioncount ? PATHEVENT_PENDING
                                                                                                   : PATHEVENT_FINISHED;
        lifetime = event->lifetime;
        if (lifetime && event->createdat + lifetime < milliseconds) {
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
        if (pfstates[i].map && (pfstates[i].handle & group) == group) {
            int count = pfstates[i].numevents;
            int time;
            if (count >= 0x10) {
                return -0xD;
            }
            result = 0;
            time = PATH_milliseconds();
            event->actionstartedat = time;
            event->createdat = time;
            pfstates[i].events[count++] = event;
            pfstates[i].numevents = count;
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
    char* end = (char*)&project->numevents;
    char* top = (char*)&project->events[16];
    int size = ((event->Unknown0C.b.actioncount & 0x3F) << 4) + 0x10;
    unsigned int i;
    for (i = 0; i < 0x10; i++) {
        PATHEVENT* used = project->events[i];
        if ((char*)used >= top && (char*)used < end) {
            top += ((used->Unknown0C.b.actioncount & 0x3F) << 4) + 0x10;
        }
    }
    if (top + size < end) {
        memcpy(top, event, size);
        return (PATHEVENT*)top;
    }
    if (debugchannels & 0x120) {
        PATHI_printf(D_00495B48, size, end - top);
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
        PATHEVENT* queued = project->events[i];
        if (queued && queued->Unknown0C.b.id == event->Unknown0C.b.id) {
            unsigned int j;
            for (j = 0; j < (queued->Unknown0C.b.actioncount & 0x3F); j++) {
                PATHACTION* action = &queued->actions[j];
                if (action->control.b.operation == key) {
                    return (action->control.word >> 26) & 1;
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
    PATHEVENT* entry = (PATHEVENT*)((char*)project->map + project->eventoffsets[event->Unknown0C.b.id] * 4);
    if (entry) {
        entry->Unknown0C.word = (entry->Unknown0C.word & ~0x20000000) | ((on & 1) << 29);
    }
}
#endif

INCLUDE_ASM("lib/path/pathevent", PATHI_clearalleventfilters__Fv);
#ifdef SKIP_ASM
// Clears the filter bit of every event in the selected project's map.
void PATHI_clearalleventfilters(void)
{
    int i;
    for (i = 0; i < pfstate->map->numevents; i++) {
        PATHEVENT* entry = (PATHEVENT*)((char*)pfstate->map + pfstate->eventoffsets[i] * 4);
        if (entry) {
            entry->Unknown0C.word &= ~0x20000000;
        }
    }
}
#endif

INCLUDE_RODATA("lib/path/pathevent", D_00495B48);

