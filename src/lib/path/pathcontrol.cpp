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
            if (pfstates[i].Map == 0) {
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
    action.ControlBytes.Operation = 4;
    action.TrackMask = tracks;
    action.ControlBytes.Unknown08 = -1;
    action.Branch.Part = -1;
    action.Branch.Node = node;
    PATHI_addaction(&event, &action);
    for (i = 0; i < 4; i++) {
        unsigned int handle;
        if (pfstates[i].Map == 0)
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
        if (pfstates[i].Map == 0)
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
    PATHFINDNODE* node;
    unsigned int i;
    unsigned int total;
    unsigned int perBeat;
    int off;
    int len;

    ret = -8;
    if (inited == 0 || pflock != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    psps->playingnode = -1;
    psps->Unknown04 = -1;
    psps->playingpart = -1;
    psps->nodeduration = 0;
    psps->barduration = 0;
    psps->beatduration = 0;
    psps->timeleftinnode = 0;
    psps->timeleftinbeat = 0;
    psps->timeleftinbar = 0;
    psps->Unknown24 = -1;
    psps->Unknown28 = -1;
    track = PATHI_gettrackptr(trackhandle);
    if (track != 0 && PATHI_switchvoice(trackhandle & 0xFF000000) != 0) {
        ret = pathxSND_status(track->Sound, &off, &len, 0);
        if (ret >= 0) {
            psps->timeleftinnode = len;
            psps->nodeduration = off + len;
            psps->Unknown24 = track->Node;
            for (i = 0; i < track->NumRequests; i++) {
                if (track->Requests[i].Request == ret) {
                    project = pfstate;
                    psps->playingnode = track->Requests[i].Node;
                    total = psps->nodeduration;
                    psps->playingpart = track->Requests[i].Part;
                    node = (PATHFINDNODE*)((char*)project->Map + project->NodeOffsets[psps->playingnode] * 4);
                    perBeat = total;
                    if (node->TimingAndBranches & 0xF00000) {
                        psps->barduration = total / ((node->TimingAndBranches >> 20) & 0xF);
                        perBeat = total / ((node->TimingAndBranches >> 20) & 0xF);
                        if (node->TimingAndBranches & 0xF000000) {
                            psps->beatduration = total / (((node->TimingAndBranches >> 24) & 0xF) *
                                                       ((node->TimingAndBranches >> 20) & 0xF));
                            total = total / (((node->TimingAndBranches >> 24) & 0xF) *
                                             ((node->TimingAndBranches >> 20) & 0xF));
                        }
                    }
                    if (perBeat != 0) {
                        psps->timeleftinbar = psps->timeleftinnode % perBeat;
                    } else {
                        psps->timeleftinbar = 0;
                    }
                    if (total != 0) {
                        psps->timeleftinbeat = psps->timeleftinnode % total;
                    } else {
                        psps->timeleftinbeat = 0;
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
        if (pfstates[i].Map == 0)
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

