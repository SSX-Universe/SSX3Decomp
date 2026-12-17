#ifndef PATHI_H
#define PATHI_H

// EA PathFinder internals shared by the src/lib/path files: the PATHI_ functions, the library's globals and the
// game glue it calls. Mangled names from GoldenEye: Rogue Agent's / Medal of Honor: European Assault's symbol
// tables where our arguments match (PATHI_serviceaction__FP9PATHEVENTP10PATHACTION, PATHI_volume__FP9PATHTRACKSc,
// ...).

#include "path.h"

// The structs below are shared by every PATH file. Official type names come from the mangled PATHI_ functions in
// GoldenEye: Rogue Agent's symbol table; field names follow NFL Street 2's decomp where its words agree by offset and
// use (PathFindBranch_t, PathMapEntry_t, PathBeatInfo_t, PathAction_t, PathEvent_t, PathProject_t), and are
// descriptive otherwise. Unknown fields keep their offset names.

// A branch of a node: the selector range it takes and the node it leads to. Official name
// (PATHI_pickclosestbranch__FiiP14PATHFINDBRANCH); field names from NFL Street 2's PathFindBranch_t.
struct PATHFINDBRANCH {
    /* 0x0 */ signed char Low;
    /* 0x1 */ signed char High;
    /* 0x2 */ short Node;
};

// A node record of the path map, 4-byte aligned in the map data. Official name
// (PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO); field names from NFL Street 2's PathMapEntry_t,
// whose words agree by offset and use (the bit layout of this older version differs).
struct PATHFINDNODE {
    union {
        // bits 16-20: the track; bits 21-26: the section (part); bits 28-31: the loop count
        /* 0x00 */ unsigned int Word0; // descriptive
        struct {
            /* 0x00 */ short Sample;                // the stream record, from 1; 0 or less for control nodes
            /* 0x02 */ unsigned short PackedControl; // the low 5 bits name the track
        };
    };
    /* 0x04 */ unsigned int TimingAndBranches; // bits 12-16: branches; 17-19: kind; 20-23: beats; 24-27: bars
    /* 0x08 */ unsigned int LinkAndSync;       // bits 4-7: the beat unit; 8-9: how to sync; 10-14: a cue;
                                               // 20-31: the linked node
    /* 0x0C */ unsigned int FlagsAndEvent;     // bit 1: repeats by part; bits 2-13: an event
    /* 0x10 */ PATHFINDBRANCH Branches[1];     // descriptive: as many as bits 12-16 of TimingAndBranches
};

// A node's stream record (NFL Street 2: PathStreamRecord_t).
struct PathStreamRecord {
    /* 0x0 */ int ByteOffset;
    /* 0x4 */ unsigned int Duration;
};

// The head of the path map data (NFL Street 2: PathMapHeader_t); the node offsets follow it. Field names
// descriptive.
struct PathMapHeader {
    /* 0x00 */ int Magic;            // 'PFDx' (0x50464478)
    /* 0x04 */ unsigned char Version; // 4
    /* 0x05 */ char Unknown05[7];
    /* 0x0C */ unsigned char Project;
    /* 0x0D */ unsigned char NumTracks;
    /* 0x0E */ char Unknown0E;
    /* 0x0F */ unsigned char NumEvents;
    /* 0x10 */ unsigned char Unknown10; // picks the track table's offset from the table after the events
    /* 0x11 */ char Unknown11;
    /* 0x12 */ unsigned short NumNodes;
    /* 0x14 */ char Unknown14[0xC];
};

// Where a track is within its node; PATHI_beatinfo fills it in. Official name; field names from NFL Street 2's
// PathBeatInfo_t, whose layout this one shares.
struct PATHBEATINFO {
    /* 0x00 */ unsigned int BeatsPerBar : 4;
    unsigned int BeatUnit : 4;
    unsigned int Beat : 8; // the beat (segment) of the node
    unsigned int Unknown2 : 16;
    /* 0x04 */ int BeatDuration;           // the beat (segment) length
    /* 0x08 */ int BarDuration;            // the length per channel
    /* 0x0C */ unsigned int NodeDuration;
    /* 0x10 */ unsigned int BeatRemaining; // up to the next beat boundary
    /* 0x14 */ int BarRemaining;
    /* 0x18 */ int Remaining;              // the position in the node
};

// One action of an event, 16 bytes. Official name (PATHI_addaction__FP9PATHEVENTP10PATHACTION); TrackMask, Control
// and Operand from NFL Street 2's PathAction_t. Bytes 0x08-0x0F are read by the action's operation.
struct PATHACTION {
    /* 0x00 */ unsigned int TrackMask; // the tracks it applies to
    /* 0x04 */ unsigned int Time;      // descriptive: when it is due; 0 when it has none
    /* 0x08 */ union {
        // bits 8-15: the operation; 16-19: what to test; 20-21: the block; 22: negate; 23-25: the comparison;
        // 26: done (also set once its time has passed)
        unsigned int Control;
        struct {
            unsigned int : 16;
            unsigned int Test : 4;
            unsigned int Block : 2;
            unsigned int Negate : 1;
            unsigned int Compare : 3;
            unsigned int Done : 1;
        } ControlBits;
        struct {
            signed char Unknown08;   // the section for a branch built by PATHI_nodeevent, -1 from PATH_branchto
            unsigned char Operation; // descriptive: what to do
            unsigned char Unknown0A;
            unsigned char Unknown0B;
        } ControlBytes;
    };
    /* 0x0C */ union {
        unsigned int Operand; // the time to wait for (operation 2), ...
        struct {
            unsigned short Low;
            unsigned short High;
        } OperandHalves;
        struct {
            short Node;       // descriptive
            signed char Part; // descriptive: -1 for any
            unsigned char Unknown0F;
        } Branch; // descriptive: operation 4
    };
};

// An event: this 16-byte header, then its actions (PATHI_addaction appends them). The map file holds the events, and
// a posted copy goes to the project's event pool. Official name; CreatedAt, Lifetime and ActionStartedAt from NFL
// Street 2's PathEvent_t.
struct PATHEVENT {
    /* 0x00 */ unsigned int CreatedAt;
    /* 0x04 */ unsigned int Lifetime;        // 0: no limit
    /* 0x08 */ unsigned int ActionStartedAt; // the time of the last action passed
    /* 0x0C */ union {
        unsigned int Word; // bit 29: filtered (PATH_event skips it)
        struct {
            unsigned char Id; // the event's number
            unsigned char Unknown0D;
            unsigned short ActionCount; // the low 6 bits
        } Bytes;
        struct {
            unsigned int Unknown0 : 16;
            unsigned int NumActions : 6;
            unsigned int ActionIndex : 6; // the next action to run
            unsigned int Unknown28 : 4;
        } Bits;
    } Flags; // descriptive
    /* 0x10 */ PATHACTION Actions[0]; // as many as Flags.Bits.NumActions
};

// pathnode's PATHI_enternode builds its cue action and event through these: retail reads and writes their bit-fields
// as one 64-bit word (ld/sd of bytes 0x08-0x0F), which only a 64-bit (unsigned long) bit-field container gives, and
// that container would make PATHACTION and PATHEVENT 8-byte aligned everywhere (PATHI_addaction copies actions with
// unaligned ldl/ldr, so they aren't). Descriptive.
union PATHCUEACTION {
    PATHACTION Action;
    struct {
        /* 0x00 */ char Unknown00[8];
        /* 0x08 */ signed char Unknown08;
        /* 0x09 */ unsigned char Operation; // 6
        /* 0x0A */ short Unknown0A;
        /* 0x0C */ unsigned char Unknown0C;
        /* 0x0D */ unsigned long Cue : 7; // the cue
        unsigned long Unknown0D_7 : 1;
        /* 0x0E */ unsigned short Delay; // the delay
    } Cue; // descriptive: operation 6
};
union PATHCUEEVENT {
    PATHEVENT Event;
    struct {
        /* 0x00 */ char Unknown00[0xC];
        /* 0x0C */ unsigned long Unknown0C_0 : 12;
        unsigned long Unknown0C_12 : 4;
        unsigned long Unknown0C_16 : 6;
        unsigned long Unknown0C_22 : 10;
    } Cue;
};

// A track's queued stream request. Descriptive.
struct PATHREQUEST {
    /* 0x0 */ int Node;
    /* 0x4 */ unsigned int Length;
    /* 0x8 */ int Part;
    /* 0xC */ int Request; // the stream request (what pathxSND_status returns while it plays); -1 while unused
};

// One of a track's three level words (PATH_createstream sets them to 0xFFFF00FF, the first with level 0x7F).
// Descriptive.
struct PathLevel {
    int Level : 8;
    unsigned int Unknown1 : 8;
    unsigned int Node : 16;
};

// One track (voice) of a project, 0x110 bytes. Official name (PATHI_volume__FP9PATHTRACKSc). Field names
// descriptive. A streamed track lives at the start of the memory PATH_createstream is given, followed by its
// request records and then the stream's own memory.
struct PATHTRACK {
    /* 0x00 */ char Track;                       // its number in the project
    /* 0x01 */ unsigned char Controller;         // the selector; set by PATH_control
    /* 0x02 */ unsigned char PreviousController;
    /* 0x03 */ unsigned char Paused;             // non-zero: not serviced, and never the master track
    /* 0x04 */ signed char Volume;               // the track's volume percent (PATH_volume)
    /* 0x05 */ char Unknown05[3];
    /* 0x08 */ unsigned int FadeStart;   // the volume fade: the tick it started,
    /* 0x0C */ signed char FadeFrom;     // its start level,
    /* 0x0D */ signed char FadeType;     // its curve (negative while no fade runs)
    /* 0x0E */ signed char FadeTo;       // and its target (negative when none)
    /* 0x0F */ char Unknown0F;
    /* 0x10 */ unsigned int SfxFadeStart; // the same for the effect-send level
    /* 0x14 */ signed char SfxFadeFrom;
    /* 0x15 */ signed char SfxFadeType;
    /* 0x16 */ signed char SfxFadeTo;
    /* 0x17 */ char Unknown17;
    /* 0x18 */ unsigned int DryFadeStart; // and for the dry level
    /* 0x1C */ signed char DryFadeFrom;
    /* 0x1D */ signed char DryFadeType;
    /* 0x1E */ signed char DryFadeTo;
    /* 0x1F */ char Unknown1F;
    /* 0x20 */ int Repeat : 4;              // the remaining loop count
    int Part : 5;                           // the part (channel) of the node
    unsigned int Unknown20_9 : 5;
    unsigned int NumRequests : 5;           // the request records
    unsigned int NextRequest : 5;           // the next request record
    unsigned int Unknown20_24 : 8;
    /* 0x24 */ int Latency;                 // set by PATH_latency; the master track search takes it as the play
                                            // position (largest wins), the service as a look-ahead (in ms)
    /* 0x28 */ char Unknown28[4];
    /* 0x2C */ short LoopNode;              // descriptive: the node being looped, -1 when none
    /* 0x2E */ signed char Unknown2E;
    /* 0x2F */ unsigned char Streamed;      // serviced on the 'B' pass instead of the task pass; set when the track
                                            // follows another
    /* 0x30 */ PATHFINDNODE* NextNode;      // the current node's link record; 0 when none
    /* 0x34 */ union {
        PathLevel Levels[3];
        struct {
            /* 0x34 */ signed char Level; // the track's level before the volume percent
            /* 0x35 */ char Unknown35;
            /* 0x36 */ short Node;        // negative when none
        };
    };
    /* 0x40 */ unsigned int Length;
    /* 0x44 */ unsigned int Unknown44;
    /* 0x48 */ unsigned int EndTime;   // when set, the next node is queued once the tick passes it
    /* 0x4C */ unsigned int StartTime; // when the queued node starts (the player's hold is released), 0 when none
    /* 0x50 */ char Unknown50[4];
    /* 0x54 */ int Sound;              // the stream player (PATHI_createplayer, PATH_getplayer)
    /* 0x58 */ int Request;            // the last stream request
    /* 0x5C */ char Path[0x80];        // the stream's file
    /* 0xDC */ char Name[0x20];        // the stream's name
    /* 0xFC */ PATHREQUEST* Requests;  // NumRequests of them
    /* 0x100 */ int State;             // what PATHI_trackstatus works out (2 when created)
    /* 0x104 */ unsigned int SubBankSizeA; // the loaded sub-banks' sizes
    /* 0x108 */ unsigned int SubBankSizeB;
    /* 0x10C */ unsigned int RetryTime;    // descriptive: when to look again (ms), 0 when not waiting
};
typedef char PATHTRACK_size_check[sizeof(PATHTRACK) == 0x110 ? 1 : -1];

// One fade setting of a project (descriptive): the time (PATH_setfadetime; its low 16 bits are the fade length in
// ms) and the curve type (PATH_setfadetype; its low 7 bits: 1 linear, 2 squared, 3 inverse).
struct PATHFADESETTING {
    /* 0x00 */ int Time;
    /* 0x04 */ int Type;
};

// One project's state, 0x928 bytes; pfstate points at the selected one of pfstates. Descriptive (NFL Street 2:
// PathProject_t). Field names descriptive.
struct PATHPROJECT {
    /* 0x000 */ int MasterTrack;             // PATHI_getmastertrack: the playing track furthest along (-1: none),
    /* 0x004 */ unsigned int MasterPosition; // its position
    /* 0x008 */ int MasterPart;              // and bits 21-26 of its record's first word (the current part)
    /* 0x00C */ unsigned int ServiceStep;    // the service period of the task pass (PATH_setprojectparms' first)
    /* 0x010 */ unsigned int ServiceStepB;   // and of the 'B' pass (PATH_setprojectparms' second)
    /* 0x014 */ PATHFADESETTING Fades[3];    // volume, effect send, dry level
    /* 0x02C */ char DefaultController;      // descriptive: the controller new tracks start with
    /* 0x02D */ char Unknown02D[3];
    /* 0x030 */ unsigned int Handle;         // the class (bits 28-31) and group (bits 24-27) bits
    /* 0x034 */ PathMapHeader* Map;          // the path map data, 0 while the slot is free
    /* 0x038 */ short* NodeOffsets;          // each node's offset in the map, in words
    /* 0x03C */ char* Unknown3C;
    /* 0x040 */ short* EventOffsets;         // each event's offset in the map, in words
    /* 0x044 */ char* Unknown44;
    /* 0x048 */ int* RouteOffsets;           // the route lists' starts, in words
    /* 0x04C */ int* TrackOffsets;           // each track's first entry, as a word offset into the map
    /* 0x050 */ PathStreamRecord* StreamRecords; // the nodes' stream records
    /* 0x054 */ unsigned int* Cues;
    /* 0x058 */ PATHTRACK* Tracks[24];
    /* 0x0B8 */ int UnknownB8;               // cleared with the slot
    /* 0x0BC */ short Variables[16];
    // The posted events; the 17th slot is the start of the event pool (NFL Street 2 has the same overlap).
    /* 0x0DC */ PATHEVENT* Events[17];
    /* 0x120 */ char EventPool[0x91C - 0x120];
    /* 0x91C */ int NumEvents;               // the pending events
    /* 0x920 */ char Unknown920[4];
    /* 0x924 */ void** TrackData;            // per track
};
typedef char PATHPROJECT_size_check[sizeof(PATHPROJECT) == 0x928 ? 1 : -1];

struct SNDPLAYOPTS;

extern PATHPROJECT pfstates[]; // 4
extern PATHPROJECT* pfstate;
extern void (*songprogress)(int, int);
extern void (*eventrelease)(int, int);
extern unsigned char inited;
extern unsigned char paused;
extern unsigned char volscale;
extern unsigned int pflock;
extern unsigned char servicetype; // descriptive
extern unsigned int milliseconds;
extern int debugchannels;
extern char pathlibauthor[]; // descriptive

// pathaction
int PATHI_serviceaction(PATHEVENT* event, PATHACTION* action);
void PATHI_addaction(PATHEVENT* event, PATHACTION* action);
void PATHI_conditiondone(PATHACTION* action, int count, PATHACTION* end);
void PATHI_skiptoendwhile(PATHACTION* action, PATHACTION* end);
void PATHI_skipnextaction(PATHACTION* action, PATHACTION* end);
int PATHI_trackstatus(PATHTRACK* track);
// pathdebug
void PATHI_error(const char* format, ...);
void PATHI_printf(char* format, ...);
void PATHI_debugprintf(char* format, ...);
void func_003D16C8(void);
int PATHI_getdebugchannels(void);
int func_003D16E0(int value);
void func_003D16E8(void);
// pathevent
void PATHI_releaseevent(int index, PATHEVENTRESULT result);
int PATHI_serviceevent(int index);
int PATHI_serviceeventqueue(void);
int PATHI_addevent(unsigned int tracks, PATHEVENT* event);
PATHEVENT* PATHI_copyevent(PATHEVENT* event);
int PATHI_eventqueuedaction(PATHEVENT* event, int key);
void PATHI_seteventfilter(PATHEVENT* event, int on);
void PATHI_clearalleventfilters(void);
// pathinit
int PATHI_init(void);
void func_003D2FA0(void);
void func_003D3010(void);
// pathnode
int PATHI_beatinfo(PATHTRACK* track, PATHBEATINFO* info);
int PATHI_calcwaitbeat(PATHFINDNODE* node, PATHTRACK* track, PATHBEATINFO* info);
int PATHI_nextnode(int node, int selector);
int PATHI_enternode(int current, int target, int velocity);
int PATHI_routenode(int index, int value);
void PATHI_seeknextnode(int index);
PATHEVENT* PATHI_nodeevent(int index);
int PATHI_queuenode(PATHTRACK* track);
int PATHI_sampleoffset(int index);
int PATHI_timeremaining(int trackhandle, int* out);
int PATHI_queuedrequests(PATHTRACK* track);
int PATHI_pickclosestbranch(int count, int key, PATHFINDBRANCH* branches);
// pathserv
void* PATHI_gettrackdata(unsigned int trackhandle);
void PATHI_getmastertrack(void);
int PATHI_switchvoice(unsigned int trackhandle);
void PATHI_sortprojects(void);
void PATHI_serviceproject(void);
void PATHI_service(unsigned char type);
PATHTRACK* PATHI_gettrackptr(unsigned int trackhandle);
int PATHI_findplayinghandle(int project, int track);
unsigned int PATHI_switchproject(int index);
void PATHI_servicetask(void);
void PATHI_servicetimer(void);
// pathvol
void PATHI_finishfades(unsigned int tracks);
void PATHI_setfadevolume(PATHTRACK* track);
void PATHI_setsfxfadevolume(PATHTRACK* track);
void PATHI_setdrylevelfadevolume(PATHTRACK* track);
void PATHI_volume(PATHTRACK* track, signed char scale);
void PATHI_fade(PATHTRACK* track, int volume, int milliseconds, int type);
void PATHI_setsfxfade(PATHTRACK* track, int a, int b, int c);
void PATHI_customvolumefade(PATHTRACK* track, int target, int time);
void PATHI_customsfxfade(PATHTRACK* track, int target, int time);
void PATHI_customdrylevelfade(PATHTRACK* track, int target, int time);

// The game glue (sound/soundsys), C++ like the library.
int PATHI_memsize(int requests, int priority);
int PATHI_createplayer(char* name, SNDPLAYOPTS* opts, int count, int maxchunks, char* mem, int size);
void PATHI_serviceplayers(int reset);
int PATHI_getplayerstatus(int index);
int PATHI_getplayervolume(int index);

// The game's sound callbacks and other plain-C functions the library calls. The pathxSND_ names are descriptive (no
// symbol table has them); the glue defines them with C linkage.
#ifdef __cplusplus
extern "C" {
#endif
void pathxSND_create(void (*task)(void), void (*timer)(void));
void pathxSND_destroy(void);
void pathxSND_close(int index);
int pathxSND_loadbank(int owner, int unused, int id, int handle);
int pathxSND_unloadbank(int handle, int value);
int pathxSND_freeoldestbank(int owner);
void pathxSND_setstreammem(unsigned int index, int first, int second);
int pathxSND_play(int sound, int hold, char* path, int offset, int length, int volume, int part, int flags);
void pathxSND_releasehold(int index, int hold);
int pathxSND_getposition(int sound, unsigned int* end, unsigned int* start);
int pathxSND_status(int index, int* out48, int* out4C, int unused); // PATH_status passes a 4th argument (0) the glue ignores
int pathxSND_pause(int index, int pause);
int pathxSND_stop(int index);
int pathxSND_getdrylevel(int index);
int pathxSND_getfxlevel(int index);
int pathxSND_setdrylevel(int index, int value);
int pathxSND_setfxlevel(int index, int fx, int level);
int pathxSND_setvolume(int index, int volume);
int pathxSND_fade(int index, int volume, int time, char skip);
int pathxSND_getrequestposition(int index, int sound); // descriptive name
int pathxSND_invalidate(int index); // descriptive name
void func_00411310(int unknown) __attribute__((noreturn));
#ifdef __cplusplus
}
#endif

#endif // PATHI_H
