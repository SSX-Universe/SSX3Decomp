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

// Official name (PATHI_volume__FP9PATHTRACKSc): one track (voice) of a project, 0x110 bytes. Only the fields the
// pathvol/pathserv functions use are declared; the field names are descriptive.
struct PATHTRACK {
    char Unknown00[3];
    /* 0x03 */ unsigned char Paused;     // non-zero: not serviced, and never the master track
    /* 0x04 */ signed char Volume;       // the track's volume percent (PATH_volume)
    char Unknown05[3];
    /* 0x08 */ unsigned int FadeStart;   // the volume fade: the tick it started,
    /* 0x0C */ signed char FadeFrom;     // its start level,
    /* 0x0D */ signed char FadeType;     // its curve (negative while no fade runs)
    /* 0x0E */ signed char FadeTo;       // and its target (negative when none)
    char Unknown0F;
    /* 0x10 */ unsigned int SfxFadeStart; // the same for the effect-send level
    /* 0x14 */ signed char SfxFadeFrom;
    /* 0x15 */ signed char SfxFadeType;
    /* 0x16 */ signed char SfxFadeTo;
    char Unknown17;
    /* 0x18 */ unsigned int DryFadeStart; // and for the dry level
    /* 0x1C */ signed char DryFadeFrom;
    /* 0x1D */ signed char DryFadeType;
    /* 0x1E */ signed char DryFadeTo;
    char Unknown1F[0x24 - 0x1F];
    /* 0x24 */ int Unknown24;            // the master track search takes it as the play position (largest wins),
                                         // the service as a look-ahead (in ms, and compared to the queued requests)
    char Unknown28[0x2F - 0x28];
    /* 0x2F */ unsigned char Streamed;   // serviced on the 'B' pass instead of the task pass
    /* 0x30 */ unsigned int* Record;     // the current node's map entry; 0 when none
    /* 0x34 */ signed char Level;        // the track's level before the volume percent
    char Unknown35;
    /* 0x36 */ short Node;               // negative when none
    char Unknown38[0x48 - 0x38];
    /* 0x48 */ unsigned int EndTime;     // when set, the next node is queued once the tick passes it
    /* 0x4C */ unsigned int HoldTime;    // when set, the player's hold is released at this tick
    char Unknown50[4];
    /* 0x54 */ int Sound;                // the player (pathxSND_ index)
    char Unknown58[0x110 - 0x58];
};

// One fade setting of a project (descriptive): the time (PATH_setfadetime; its low 16 bits are the fade length in
// ms) and the curve type (PATH_setfadetype; its low 7 bits: 1 linear, 2 squared, 3 inverse).
struct PATHFADESETTING {
    /* 0x00 */ int Time;
    /* 0x04 */ int Type;
};

// descriptive (NFL Street 2: PathProject_t): one project's state, 0x928 bytes. Only the fields the pathvol/pathserv
// functions use are declared.
struct PATHPROJECT {
    /* 0x00 */ int MasterTrack;             // PATHI_getmastertrack: the playing track furthest along (-1: none),
    /* 0x04 */ unsigned int MasterPosition; // its position
    /* 0x08 */ int MasterBits;              // and bits 21-26 of its record's first word
    /* 0x0C */ unsigned int ServiceStep;    // the service period of the task pass
    /* 0x10 */ unsigned int ServiceStepB;   // and of the 'B' pass
    /* 0x14 */ PATHFADESETTING Fades[3];    // volume, effect send, dry level
    char Unknown2C[4];
    /* 0x30 */ unsigned int Id;             // its handle bits: class 0xF0000000, group 0x0F000000
    /* 0x34 */ int Loaded;                  // 0 when the project is unused
    char Unknown38[0x58 - 0x38];
    /* 0x58 */ PATHTRACK* Tracks[24];
    char UnknownB8[0x924 - 0xB8];
    /* 0x924 */ void** TrackData;           // per track
};

extern PATHPROJECT pfstates[]; // 4

// descriptive: the body of PATHI_switchproject (below), which retail inlines into PATHI_switchvoice.
static inline unsigned int switchproject(int index)
{
    if (pflock == 0) {
        pflock = -1;
    }
    if ((unsigned int)index < 4 && pfstates[index].Loaded != 0) {
        unsigned int id = pfstates[index].Id;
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
        unsigned int flags = pfstates[i].Id;
        if (pfstates[i].TrackData && pfstates[i].Loaded && (flags & type) && (flags & group)) {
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
    return track->Node >= 0 && track->Record != 0;
}

// Records the selected project's master track: the active track (not paused, with a node and a record) with the
// largest position; its index (-1 for none), position and bits 21-26 of its record's first word.
void PATHI_getmastertrack(void)
{
    int i;
    pfstate->MasterTrack = -1;
    pfstate->MasterPosition = 0;
    pfstate->MasterBits = 0;
    for (i = 0; i < 24; i++) {
        PATHTRACK* track = pfstate->Tracks[i];
        if (track != 0 && track->Paused == 0 && IsValidTrack(track) && pfstate->MasterPosition < track->Unknown24) {
            pfstate->MasterPosition = track->Unknown24;
            pfstate->MasterTrack = i;
            pfstate->MasterBits = (*track->Record >> 21) & 0x3F;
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
        if (pfstates[i].Loaded != 0 && pfstates[i].Id == trackhandle) {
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
        if (pfstates[i].Loaded != 0) {
            for (j = i + 1; j < 4; j++) {
                if (pfstates[j].Loaded != 0 && pfstates[j].Id < pfstates[i].Id) {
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
        end = milliseconds + track->Unknown24;
        if (track->Node >= 0) {
            ok = track->Record != 0;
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
        if (track->HoldTime != 0) {
            if (milliseconds + (step >> 1) >= track->HoldTime) {
                pathxSND_releasehold(track->Sound, 0);
                track->HoldTime = 0;
            }
        } else if (PATHI_getplayerstatus(track->Sound) != 0) {
            queued = PATHI_queuedrequests(track);
            if (track->EndTime != 0) {
                end += step;
                skip = end < track->EndTime;
            } else {
                skip = track->Unknown24 < queued;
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
        return pflock = pfstates[i].Id;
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
        if (pfstates[i].Loaded == 0)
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
        unsigned int flags = pfstates[i].Id;
        if (pfstates[i].Loaded && (flags & type) && (flags & group)) {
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
            if (pfstates[i].Loaded != 0) {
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
            if (info.Unknown00 >= 0) {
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
    if ((unsigned int)index < 4 && pfstates[index].Loaded != 0) {
        unsigned int id = pfstates[index].Id;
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
