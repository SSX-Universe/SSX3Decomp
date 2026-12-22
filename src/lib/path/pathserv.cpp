// EA PathFinder: pathserv. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
// LOW CONFIDENCE: PATHI_gettrackdata and PATHI_getmastertrack (the first two functions) could be the end of pathnode.
#include "common.h"
#include "lib/path/pathi.h"

// descriptive: the body of PATHI_switchproject (below), which retail inlines into PATHI_switchvoice.
static inline unsigned int switchproject(int index)
{
    if (pflock == 0) {
        pflock = -1;
    }
    if ((unsigned int)index < 4 && pfstates[index].Map != 0) {
        unsigned int id = pfstates[index].Handle;
        pflock = id;
        pfstate = &pfstates[index];
        return id;
    }
    if (index != -1) {
        pflock = 0;
    }
    return pflock;
}

// PATHI_gettrackdata and PATHI_getmastertrack are placed at the start of pathserv with LOW confidence (no symbol
// table gives their file).
INCLUDE_ASM("lib/path/pathserv", PATHI_gettrackdata__FUi);
#ifdef SKIP_ASM
// The data of the first track a handle selects: the class and group bits must match a loaded project's id, the low
// 24 bits pick its tracks.
void* PATHI_gettrackdata(unsigned int trackhandle)
{
    unsigned int type = trackhandle & 0xF0000000;
    unsigned int group = trackhandle & 0x0F000000;
    unsigned int bits = trackhandle & 0x00FFFFFF;
    unsigned int i;
    unsigned int j;
    for (i = 0; i < 4; i++) {
        unsigned int flags = pfstates[i].Handle;
        if (pfstates[i].TrackData && pfstates[i].Map && (flags & type) && (flags & group)) {
            for (j = 0; j < 0x18; j++) {
                if ((bits >> j) & 1) {
                    return pfstates[i].TrackData[j];
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_getmastertrack__Fv);
#ifdef SKIP_ASM
// descriptive
static inline int IsValidTrack(PATHTRACK* track)
{
    return track->Node >= 0 && track->NextNode != 0;
}

// Records the selected project's master track: the active track (not paused, with a node and a record) with the
// largest position; its index (-1 for none), position and bits 21-26 of its record's first word.
void PATHI_getmastertrack(void)
{
    int i;
    pfstate->MasterTrack = -1;
    pfstate->MasterPosition = 0;
    pfstate->MasterPart = 0;
    for (i = 0; i < 24; i++) {
        PATHTRACK* track = pfstate->Tracks[i];
        if (track != 0 && track->Paused == 0 && IsValidTrack(track) && pfstate->MasterPosition < track->Latency) {
            pfstate->MasterPosition = track->Latency;
            pfstate->MasterTrack = i;
            pfstate->MasterPart = (track->NextNode->Word0 >> 21) & 0x3F;
        }
    }
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_switchvoice__FUi);
#ifdef SKIP_ASM
// Selects the loaded project whose id equals the handle and returns the selected id, 0 when none matches.
int PATHI_switchvoice(unsigned int trackhandle)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map != 0 && pfstates[i].Handle == trackhandle) {
            return switchproject(i);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_sortprojects__Fv);
#ifdef SKIP_ASM
// Sorts the loaded projects by id, lowest first, by swapping whole records.
void PATHI_sortprojects(void)
{
    PATHPROJECT swap;
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map != 0) {
            for (j = i + 1; j < 4; j++) {
                if (pfstates[j].Map != 0 && pfstates[j].Handle < pfstates[i].Handle) {
                    swap = pfstates[i];
                    pfstates[i] = pfstates[j];
                    pfstates[j] = swap;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_serviceproject__Fv);
#ifdef SKIP_ASM
// Services the selected project's tracks: steps their fades, releases holds and queues the next node of the tracks
// that have run out. The 'B' pass takes the second service period, services only the streamed tracks and skips the
// events.
void PATHI_serviceproject(void)
{
    int isB = servicetype == 'B';
    unsigned int step;
    unsigned int i;
    PATHTRACK* track;
    unsigned int end;
    int ok;
    int queued;
    int skip;

    if (isB) {
        step = pfstate->ServiceStepB;
    } else {
        step = pfstate->ServiceStep;
    }
    if (!isB) {
        PATHI_serviceeventqueue();
    }
    for (i = 0; i < 24; i++) {
        track = pfstate->Tracks[i];
        if (track == 0 || track->Paused != 0) {
            continue;
        }
        ok = 0;
        end = milliseconds + track->Latency;
        if (track->Node >= 0) {
            ok = track->NextNode != 0;
        }
        if (ok) {
            if (track->FadeType >= 0) {
                PATHI_setfadevolume(track);
            }
            if (track->SfxFadeType >= 0) {
                PATHI_setsfxfadevolume(track);
            }
            if (track->DryFadeType >= 0) {
                PATHI_setdrylevelfadevolume(track);
            }
        }
        if ((track->Streamed != 0) != isB || !ok) {
            continue;
        }
        if (track->StartTime != 0) {
            if (milliseconds + (step >> 1) >= track->StartTime) {
                pathxSND_releasehold(track->Sound, 0);
                track->StartTime = 0;
            }
        } else if (PATHI_getplayerstatus(track->Sound) != 0) {
            queued = PATHI_queuedrequests(track);
            if (track->EndTime != 0) {
                end += step;
                skip = end < track->EndTime;
            } else {
                skip = track->Latency < queued;
            }
            if (!skip) {
                if (track->FadeTo == 0 && PATHI_getplayervolume(track->Sound) == 0) {
                    track->FadeTo = -1;
                }
                PATHI_seeknextnode(i);
            }
        }
    }
    while (!isB && PATHI_serviceeventqueue() != 0) {
    }
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_service__FUc);
#ifdef SKIP_ASM
// descriptive: PATHI_switchproject as retail inlines it here, the in-use check already done by the caller.
static inline unsigned int selectproject(int i)
{
    if ((unsigned int)i < 4) {
        pfstate = &pfstates[i];
        return pflock = pfstates[i].Handle;
    } else if (i != -1) {
        pflock = 0;
    }
    return pflock;
}

// Runs one service pass of the path system over every loaded project, unless it is paused, down or busy: records
// the pass type, locks, reads the tick time and brackets the work with PATHI_serviceplayers (0) and (1); each loaded
// project is selected and has its master track found and its tracks serviced. Clears the selection at the end.
void PATHI_service(unsigned char type)
{
    unsigned char i;
    if (paused != 0)
        return;
    if (inited == 0)
        return;
    if (pflock != 0)
        return;
    servicetype = type;
    pflock = -1;
    milliseconds = PATH_milliseconds();
    PATHI_serviceplayers(0);
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map == 0)
            continue;
        if (pflock == 0)
            pflock = -1;
        if (selectproject(i) != 0) {
            PATHI_getmastertrack();
            PATHI_serviceproject();
        }
    }
    PATHI_serviceplayers(1);
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_gettrackptr__FUi);
#ifdef SKIP_ASM
// The first track a handle selects (see PATHI_gettrackdata).
PATHTRACK* PATHI_gettrackptr(unsigned int trackhandle)
{
    unsigned int type = trackhandle & 0xF0000000;
    unsigned int group = trackhandle & 0x0F000000;
    unsigned int bits = trackhandle & 0x00FFFFFF;
    unsigned int i;
    unsigned int j;
    for (i = 0; i < 4; i++) {
        unsigned int flags = pfstates[i].Handle;
        if (pfstates[i].Map && (flags & type) && (flags & group)) {
            for (j = 0; j < 0x18; j++) {
                if ((bits >> j) & 1) {
                    return pfstates[i].Tracks[j];
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATH_numtracks__FUi);
#ifdef SKIP_ASM
// Counts the tracks across the loaded projects whose group bit (0x1000000 << project) is set in the mask.
int PATH_numtracks(unsigned int tracks)
{
    int count = 0;
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        if (tracks & (0x1000000 << i)) {
            if (pfstates[i].Map != 0) {
                for (j = 0; j < 24; j++) {
                    if (pfstates[i].Tracks[j] != 0) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_findplayinghandle__Fii);
#ifdef SKIP_ASM
// The handle of track `track` of project `project` that is playing (a node of 0 or more), trying class 0x20000000
// before 0x10000000; 0 when neither is.
int PATHI_findplayinghandle(int project, int track)
{
    PATHSTATUS info;
    int i;
    for (i = 1; i >= 0; i--) {
        int id = ((0x10000000 << i) | (0x01000000 << project)) + (1 << track);
        if (PATH_getplayer(id) >= 0) {
            PATH_status(id, &info);
            if (info.playingnode >= 0) {
                return id;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_switchproject__Fi);
#ifdef SKIP_ASM
// Makes project `index` the selected one when it is loaded, otherwise clears the lock unless -1 was asked for;
// returns the lock (the selected id).
unsigned int PATHI_switchproject(int index)
{
    if (pflock == 0) {
        pflock = -1;
    }
    if ((unsigned int)index < 4 && pfstates[index].Map != 0) {
        unsigned int id = pfstates[index].Handle;
        pflock = id;
        pfstate = &pfstates[index];
        return id;
    }
    if (index != -1) {
        pflock = 0;
    }
    return pflock;
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_servicetask__Fv);
#ifdef SKIP_ASM
void PATHI_servicetask(void)
{
    PATHI_service(0x20);
}
#endif

INCLUDE_ASM("lib/path/pathserv", PATHI_servicetimer__Fv);
#ifdef SKIP_ASM
void PATHI_servicetimer(void)
{
    PATHI_service(0x42);
}
#endif

// The projects (pfstate points at the selected one). Retail's only lib/path .bss, at 0x00517610.
PATHPROJECT pfstates[4];

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
PATHPROJECT* pfstate = 0;
unsigned char inited = 0;
unsigned char paused = 0;
unsigned char volscale = 100;
unsigned int pflock = 0;
unsigned char servicetype = 32;
unsigned int milliseconds = 0;
int debugchannels = 256;
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
void (*songprogress)(int, int) = 0;
void (*eventrelease)(int, int) = 0;
#endif
