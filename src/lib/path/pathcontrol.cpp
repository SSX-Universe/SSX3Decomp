// EA PathFinder: pathcontrol. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
// The control/debug seam (PATH_latency here, PATHI_error in pathdebug) is a judgement call.
#include "common.h"
#include "lib/path/pathi.h"
#include <string.h>

// EA PathFinder: controlling the tracks a game request selects by project and track mask.

// One action of an event (16 bytes).
struct PATHACTION {
    /* 0x00 */ unsigned int TrackMask; // the tracks it applies to (NFL Street 2: mTrackMask)
    /* 0x04 */ unsigned int Unknown04;
    /* 0x08 */ signed char Unknown08;
    /* 0x09 */ unsigned char Operation; // descriptive
    /* 0x0A */ unsigned char Unknown0A[2];
    /* 0x0C */ short Node;              // descriptive: of a branch (operation 4)
    /* 0x0E */ signed char Part;        // descriptive: of a branch, -1 for any
    /* 0x0F */ unsigned char Unknown0F;
};

// An event: a header and its actions. Only the header is used here.
struct PATHEVENT {
    /* 0x00 */ unsigned int Unknown00[4];
};

// A node of the map data (NFL Street 2: PathMapEntry_t).
struct PATHNODE { // descriptive
    /* 0x00 */ unsigned int Unknown00;
    /* 0x04 */ unsigned int Unknown04; // bits 20-23: the beats in a bar; 24-27: the bars
};

// A request a track has queued: a node and part to play.
struct PATHREQUEST { // descriptive
    /* 0x00 */ int Node;
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Part;
    /* 0x0C */ int Request; // what pathxSND_status returns while it plays
};

// One track (voice) of a project, 0x110 bytes.
struct PATHTRACK {
    /* 0x00 */ char Unknown00;
    /* 0x01 */ unsigned char Controller;         // descriptive: set by PATH_control
    /* 0x02 */ unsigned char PreviousController; // descriptive
    /* 0x03 */ unsigned char Paused;             // descriptive
    /* 0x04 */ char Unknown04[0x1C];
    /* 0x20 */ unsigned int Unknown20_0 : 14;
    unsigned int NumRequests : 5; // descriptive
    unsigned int Unknown20_19 : 13;
    /* 0x24 */ int Latency; // descriptive
    /* 0x28 */ char Unknown28[0xE];
    /* 0x36 */ short Node; // descriptive
    /* 0x38 */ char Unknown38[0x1C];
    /* 0x54 */ int Sound; // descriptive
    /* 0x58 */ char Unknown58[0x84];
    /* 0xDC */ char Name[0x20]; // descriptive
    /* 0xFC */ PATHREQUEST* Requests; // descriptive
    /* 0x100 */ char Unknown100[0x10];
};

// One project's state, 0x928 bytes.
struct PATHPROJECT { // descriptive (NFL Street 2: PathProject_t)
    /* 0x000 */ char Unknown000[0x30];
    /* 0x030 */ unsigned int Handle; // descriptive: the project bits 0xF0000000 and group bits 0x0F000000
    /* 0x034 */ char* Data;          // descriptive: the map data, 0 when the slot is unused
    /* 0x038 */ short* NodeOffsets;  // descriptive: into the data, in words
    /* 0x03C */ char Unknown03C[0x1C];
    /* 0x058 */ PATHTRACK* Tracks[24]; // descriptive
    /* 0x0B8 */ char Unknown0B8[0x928 - 0xB8];
};

extern PATHPROJECT pfstates[];
extern char D_00495B10[]; // "( %.8s ) PATH_status - currentrequest %d not found"

static inline unsigned int has(unsigned int a, unsigned int b)
{
    return a & b;
}

INCLUDE_ASM("lib/path/pathcontrol", PATH_control__FiUi);
#ifdef SKIP_ASM
// Sets the controller value of every track of the projects a mask selects, keeping the previous one. Returns -18
// unless the library is up and idle; only values below 0x80 are applied.
int PATH_control(int tracks, unsigned int controller)
{
    int i;
    int j;
    unsigned int handle;
    if (inited == 0 || pflock != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    if (controller < 0x80) {
        for (i = 0; i < 4; i++) {
            if (pfstates[i].Data == 0) {
                continue;
            }
            handle = pfstates[i].Handle;
            if (has(handle & 0xF0000000, tracks) == 0) {
                continue;
            }
            if (has(handle & 0x0F000000, tracks) == 0) {
                continue;
            }
            if (PATHI_switchproject(i & 0xFF) == 0) {
                continue;
            }
            for (j = 0; j < 24; j++) {
                PATHTRACK* track = pfstate->Tracks[j];
                if (track != 0) {
                    unsigned char old = track->Controller;
                    track->Controller = controller;
                    track->PreviousController = old;
                }
            }
        }
    }
    pflock = 0;
    pfstate = 0;
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathcontrol", PATH_branchto__Fii);
#ifdef SKIP_ASM
// Branches the tracks a mask selects to a node: builds a one-action event (operation 4) and adds a copy of it to each
// project whose project and group bits overlap the mask. Returns -18 unless the library is up and idle.
int PATH_branchto(int tracks, int node)
{
    PATHACTION action;
    PATHEVENT event;
    unsigned int i;
    if (inited == 0 || pflock != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    memset(&event, 0, 16);
    memset(&action, 0, 16);
    action.Operation = 4;
    action.TrackMask = tracks;
    action.Unknown08 = -1;
    action.Part = -1;
    action.Node = node;
    PATHI_addaction(&event, &action);
    for (i = 0; i < 4; i++) {
        unsigned int handle;
        if (pfstates[i].Data == 0)
            continue;
        handle = pfstates[i].Handle;
        if (has(handle & 0xF0000000, tracks) == 0)
            continue;
        if (has(handle & 0x0F000000, tracks) == 0)
            continue;
        if (PATHI_switchproject(i & 0xFF) == 0)
            continue;
        PATHI_addevent(tracks, PATHI_copyevent(&event));
    }
    pflock = 0;
    pfstate = 0;
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathcontrol", PATH_pause__FiUc);
#ifdef SKIP_ASM
// Pauses or resumes the tracks a mask selects. Does nothing unless the library is up and idle. A mask of -1 also
// stores the value as the global paused state. For each project whose project and group bits overlap the mask, every
// track whose bit is set in the low 24 bits of the mask is paused or resumed.
void PATH_pause(int tracks, unsigned char pause)
{
    int i, j;
    if (inited == 0)
        return;
    if (pflock != 0)
        return;
    if (PATHI_switchproject(-1) == 0)
        return;
    if ((unsigned int)tracks == 0xFFFFFFFF) // unsigned: retail builds the constant with lui/ori
        paused = pause;
    for (i = 0; i < 4; i++) {
        unsigned int handle;
        if (pfstates[i].Data == 0)
            continue;
        handle = pfstates[i].Handle;
        if (has(handle & 0xF0000000, tracks) == 0)
            continue;
        if (has(handle & 0x0F000000, tracks) == 0)
            continue;
        if (PATHI_switchproject(i & 0xFF) == 0)
            continue;
        for (j = 0; j < 24; j++) {
            PATHTRACK* track = pfstate->Tracks[j];
            if (track != 0 && ((((unsigned int)tracks >> j) ^ 1) & 1) == 0) {
                pathxSND_pause(track->Sound, pause);
                track->Paused = pause;
            }
        }
    }
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathcontrol", PATH_status__FiP10PATHSTATUS);
#ifdef SKIP_ASM
// Fills a status block for the track a handle names: the node, part and position. Returns the current request, -8
// without a track or request, a sound error, or -18 when the library is not ready.
int PATH_status(int trackhandle, PATHSTATUS* psps)
{
    int ret;
    PATHTRACK* track;
    PATHPROJECT* project;
    PATHNODE* node;
    unsigned int i;
    unsigned int total;
    unsigned int perBeat;
    int off;
    int len;

    ret = -8;
    if (inited == 0 || pflock != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    psps->Unknown00 = -1;
    psps->Unknown04 = -1;
    psps->Unknown08 = -1;
    psps->Unknown0C = 0;
    psps->Unknown10 = 0;
    psps->Unknown14 = 0;
    psps->Unknown18 = 0;
    psps->Unknown20 = 0;
    psps->Unknown1C = 0;
    psps->Unknown24 = -1;
    psps->Unknown28 = -1;
    track = PATHI_gettrackptr(trackhandle);
    if (track == 0) {
        goto done;
    }
    if (PATHI_switchvoice(trackhandle & 0xFF000000) != 0) {
        ret = pathxSND_status(track->Sound, &off, &len, 0);
        if (ret >= 0) {
            psps->Unknown18 = len;
            psps->Unknown0C = off + len;
            psps->Unknown24 = track->Node;
            for (i = 0; i < track->NumRequests; i++) {
                if (track->Requests[i].Request == ret) {
                    project = pfstate;
                    psps->Unknown00 = track->Requests[i].Node;
                    total = psps->Unknown0C;
                    psps->Unknown08 = track->Requests[i].Part;
                    node = (PATHNODE*)(project->Data + project->NodeOffsets[psps->Unknown00] * 4);
                    perBeat = total;
                    if (node->Unknown04 & 0xF00000) {
                        psps->Unknown10 = total / ((node->Unknown04 >> 20) & 0xF);
                        perBeat = total / ((node->Unknown04 >> 20) & 0xF);
                        if (node->Unknown04 & 0xF000000) {
                            psps->Unknown14 =
                                total / (((node->Unknown04 >> 24) & 0xF) * ((node->Unknown04 >> 20) & 0xF));
                            total = total / (((node->Unknown04 >> 24) & 0xF) * ((node->Unknown04 >> 20) & 0xF));
                        }
                    }
                    if (perBeat != 0) {
                        psps->Unknown1C = psps->Unknown18 % perBeat;
                    } else {
                        psps->Unknown1C = 0;
                    }
                    if (total != 0) {
                        psps->Unknown20 = psps->Unknown18 % total;
                    } else {
                        psps->Unknown20 = 0;
                    }
                    goto done;
                }
            }
            if (debugchannels & 0x100) {
                PATHI_printf(D_00495B10, track->Name, ret);
            }
        }
    }
done:
    pflock = 0;
    pfstate = 0;
    return ret;
}
#endif

INCLUDE_ASM("lib/path/pathcontrol", PATH_stop__Fi);
#ifdef SKIP_ASM
// Stops every track of the projects a mask selects: stops each track's sound and sets its node to -1. Does nothing
// unless the library is up and idle. Projects are matched by project and group bits only.
void PATH_stop(int tracks)
{
    int i, j;
    if (inited == 0)
        return;
    if (pflock != 0)
        return;
    if (PATHI_switchproject(-1) == 0)
        return;
    for (i = 0; i < 4; i++) {
        unsigned int handle;
        if (pfstates[i].Data == 0)
            continue;
        handle = pfstates[i].Handle;
        if (has(handle & 0xF0000000, tracks) == 0)
            continue;
        if (has(handle & 0x0F000000, tracks) == 0)
            continue;
        if (PATHI_switchproject(i) == 0)
            continue;
        for (j = 0; j < 24; j++) {
            PATHTRACK* track = pfstate->Tracks[j];
            if (track != 0) {
                pathxSND_stop(track->Sound);
                track->Node = -1;
            }
        }
    }
    pfstate = 0;
    pflock = 0;
}
#endif

INCLUDE_ASM("lib/path/pathcontrol", PATH_latency__Fii);
#ifdef SKIP_ASM
// Sets a track's latency. Returns -8 without a track.
int PATH_latency(int tracks, int latency)
{
    PATHTRACK* track = PATHI_gettrackptr(tracks);
    if (!track) {
        return -8;
    }
    track->Latency = latency & 0xFFFF;
    return 0;
}
#endif

INCLUDE_RODATA("lib/path/pathcontrol", D_00495B10);

