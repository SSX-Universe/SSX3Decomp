// EA PathFinder: pathnode. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
#include "common.h"
#include "string.h"
#include "lib/path/pathi.h"

// EA PathFinder: moving a track from node to node of the path map, and the beat timing that decides when.

// A branch of a node: the selector range it takes and the node it leads to. Official name
// (PATHI_pickclosestbranch__FiiP14PATHFINDBRANCH); field names from NFL Street 2's PathFindBranch_t.
struct PATHFINDBRANCH {
    /* 0x0 */ signed char mLow;
    /* 0x1 */ signed char mHigh;
    /* 0x2 */ short mNode;
};

// A node record of the path map, 4-byte aligned in the map data. Official name
// (PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO); field names from NFL Street 2's PathMapEntry_t,
// whose words agree by offset and use (the bit layout of this older version differs).
struct PATHFINDNODE {
    union {
        // bits 16-20: the track; bits 21-26: the section; bits 28-31: the loop count
        /* 0x00 */ unsigned int mWord0; // descriptive
        struct {
            /* 0x00 */ short mSample;                // the stream record, from 1; 0 or less for control nodes
            /* 0x02 */ unsigned short mPackedControl; // the low 5 bits name the track
        };
    };
    /* 0x04 */ unsigned int mTimingAndBranches; // bits 12-16: branches; 17-19: kind; 20-23: beats; 24-27: bars
    /* 0x08 */ unsigned int mLinkAndSync;       // bits 4-7: the beat unit; 8-9: how to sync; 10-14: a cue;
                                                // 20-31: the linked node
    /* 0x0C */ unsigned int mFlagsAndEvent;     // bit 1: repeats by part; bits 2-13: an event
    /* 0x10 */ PATHFINDBRANCH mBranches[1];     // descriptive
};

// A node's stream record (NFL Street 2: PathStreamRecord_t).
struct PathStreamRecord {
    /* 0x0 */ int mByteOffset;
    /* 0x4 */ unsigned int mDuration;
};

// The head of the path map data (NFL Street 2: PathMapHeader_t).
struct PathMapHeader {
    /* 0x00 */ char Unknown00[0x12];
    /* 0x12 */ unsigned short Unknown12; // the node count
};

// Where a track is within its node; PATHI_beatinfo fills it in. Official name; field names from NFL Street 2's
// PathBeatInfo_t, whose layout this one shares.
struct PATHBEATINFO {
    /* 0x00 */ unsigned int mBeatsPerBar : 4;
    unsigned int mBeatUnit : 4;
    unsigned int mBeat : 8; // the beat (segment) of the node
    unsigned int mUnknown2 : 16;
    /* 0x04 */ int mBeatDuration;      // the beat (segment) length
    /* 0x08 */ int mBarDuration;       // the length per channel
    /* 0x0C */ unsigned int mNodeDuration;
    /* 0x10 */ unsigned int mBeatRemaining;     // up to the next beat boundary
    /* 0x14 */ int mBarRemaining;
    /* 0x18 */ int mRemaining;         // the position in the node
};

// A track's queued stream request.
struct PathChunk { // descriptive
    /* 0x0 */ int Unknown00;          // the node
    /* 0x4 */ unsigned int Unknown04; // its length
    /* 0x8 */ int Unknown08;          // the part
    /* 0xC */ int Unknown0C;          // the stream request
};

// One track (voice) of a project, 0x110 bytes. Official name (PATHI_queuenode__FP9PATHTRACK).
struct PATHTRACK {
    /* 0x00 */ char Unknown00;
    /* 0x01 */ unsigned char Unknown01; // the selector
    /* 0x02 */ char Unknown02[2];
    /* 0x04 */ signed char Unknown04;   // the volume
    /* 0x05 */ char Unknown05[0x20 - 0x05];
    /* 0x20 */ int repeat : 4;                  // the remaining loop count
    int part : 5;                               // the part (channel) of the node
    unsigned int Unknown20_9 : 5;
    unsigned int chunks : 5;                    // the chunk records
    unsigned int chunk : 5;                     // the next chunk record
    unsigned int Unknown20_24 : 8;
    /* 0x24 */ char Unknown24[0x2C - 0x24];
    /* 0x2C */ short Unknown2C;                 // the node being looped, -1 when none
    /* 0x2E */ char Unknown2E;
    /* 0x2F */ unsigned char Unknown2F;         // set when the track follows another
    /* 0x30 */ PATHFINDNODE* next;              // the current (control) record
    /* 0x34 */ signed char Unknown34;
    /* 0x35 */ char Unknown35;
    /* 0x36 */ short node;
    /* 0x38 */ char Unknown38[0x40 - 0x38];
    /* 0x40 */ unsigned int length;
    /* 0x44 */ unsigned int Unknown44;
    /* 0x48 */ int Unknown48;                   // when to start
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ char Unknown50[4];
    /* 0x54 */ int sound;
    /* 0x58 */ int request;
    /* 0x5C */ char path[0x80];
    /* 0xDC */ char Unknown0DC[0x20];
    /* 0xFC */ PathChunk* chunkList;
    /* 0x100 */ char Unknown100[0xC];
    /* 0x10C */ unsigned int Unknown10C;        // when to look again
};

// One action of an event, 16 bytes. Official name (PATHI_addaction__FP9PATHEVENTP10PATHACTION). Bytes 0x08-0x0F
// are read by the action's type; the cue bit-fields sit in a 64-bit word as retail reads them.
struct PATHACTION {
    /* 0x00 */ unsigned int mTrackMask;
    /* 0x04 */ int Unknown04; // the time
    union {
        struct {
            /* 0x08 */ signed char Unknown08;
            /* 0x09 */ unsigned char Unknown09; // the type
            /* 0x0A */ short Unknown0A;
            /* 0x0C */ int Unknown0C;           // the time to wait for
        } wait; // descriptive: type 2
        struct {
            /* 0x08 */ unsigned char Unknown08;  // the section
            /* 0x09 */ unsigned char Unknown09;
            /* 0x0A */ short Unknown0A;
            /* 0x0C */ short Unknown0C;          // the node
            /* 0x0E */ char Unknown0E;
            /* 0x0F */ char Unknown0F;
        } node; // descriptive: type 4
        struct {
            /* 0x08 */ signed char Unknown08;
            /* 0x09 */ unsigned char Unknown09;
            /* 0x0A */ short Unknown0A;
            /* 0x0C */ unsigned char Unknown0C;
            /* 0x0D */ unsigned long Unknown0D_0 : 7; // the cue
            unsigned long Unknown0D_7 : 1;
            /* 0x0E */ unsigned short Unknown0E;     // the delay
        } cue; // descriptive: type 6
    };
};

// An event: this header, then its actions (PATHI_addaction appends them). Official name.
struct PATHEVENT {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ int Unknown04; // NFL Street 2: mLifetime
    /* 0x08 */ int Unknown08;
    /* 0x0C */ unsigned long Unknown0C_0 : 12;
    unsigned long Unknown0C_12 : 4;
    unsigned long Unknown0C_16 : 6;
    unsigned long Unknown0C_22 : 10;
};

// descriptive (NFL Street 2: PathProject_t)
// One project's state, 0x928 bytes; pfstate points at the selected one of pfstates.
struct PATHPROJECT {
    /* 0x000 */ int Unknown00;                  // the leading track, negative when none
    /* 0x004 */ char Unknown04[0x30 - 0x04];
    /* 0x030 */ unsigned int Unknown30;         // the project's tracks
    /* 0x034 */ unsigned int* Unknown34;        // the path map data, addressed in words
    /* 0x038 */ short* Unknown38;               // the node offsets, in words
    /* 0x03C */ char Unknown3C[4];
    /* 0x040 */ short* Unknown40;               // the event offsets, in words
    /* 0x044 */ char Unknown44[4];
    /* 0x048 */ int* Unknown48;                 // the route lists' starts, in words
    /* 0x04C */ char Unknown4C[4];
    /* 0x050 */ PathStreamRecord* Unknown50;    // the nodes' stream records
    /* 0x054 */ unsigned int* Unknown54;        // the cues
    /* 0x058 */ PATHTRACK* Unknown58[24];       // the tracks
    /* 0x0B8 */ char UnknownB8[0x91C - 0xB8];
    /* 0x91C */ int Unknown91C;                 // the pending events
    /* 0x920 */ char Unknown920[0x928 - 0x920];
};

extern PATHPROJECT pfstates[];
extern unsigned int D_0044F79C; // when the last follow-on was queued

static inline PATHFINDNODE* PathNode(int index) // descriptive
{
    return (PATHFINDNODE*)(pfstate->Unknown34 + pfstate->Unknown38[index]);
}

INCLUDE_ASM("lib/path/pathnode", PATHI_beatinfo__FP9PATHTRACKP12PATHBEATINFO);
#ifdef SKIP_ASM
// Works out which beat (segment) of its node a track is in and optionally fills the timing.
int PATHI_beatinfo(PATHTRACK* track, PATHBEATINFO* info)
{
    PATHFINDNODE* node;
    PathStreamRecord record;
    unsigned int end;
    unsigned int start;
    float len;
    float rate;
    float startPos;
    float endPos;
    float x;
    float p;
    float q;
    float toNextSeg;
    int n;

    node = PathNode(track->node);
    record = pfstate->Unknown50[node->mSample - 1];
    len = record.mDuration;
    if (node->mTimingAndBranches & 0x0F000000) {
        len /= (unsigned int)(((node->mTimingAndBranches >> 24) & 0xF) * ((node->mTimingAndBranches >> 20) & 0xF));
    }
    rate = (float)record.mDuration / (float)((node->mTimingAndBranches >> 20) & 0xF);
    pathxSND_getposition(track->sound, &end, &start);
    if (track->part > 0 && (node->mFlagsAndEvent & 2)) {
        startPos = (float)start + (float)track->length *
                                      (float)(unsigned int)(((node->mTimingAndBranches >> 24) & 0xF) *
                                                                ((node->mTimingAndBranches >> 20) & 0xF) +
                                                            (1 - track->part));
        endPos = (float)record.mDuration - startPos;
    } else {
        startPos = start;
        endPos = end;
    }
    x = endPos / len;
    n = (int)x;
    p = x * len;
    q = rate - p;
    toNextSeg = (float)(n + 1) * len - p;
    if (info != 0) {
        info->mBeatsPerBar = (node->mTimingAndBranches >> 24) & 0xF;
        info->mBeatUnit = (node->mLinkAndSync >> 4) & 0xF;
        info->mRemaining = (int)startPos;
        info->mNodeDuration = record.mDuration;
        info->mBeatDuration = (int)len;
        info->mBarDuration = (int)rate;
        info->mBarRemaining = (int)q;
        info->mBeatRemaining = (int)toNextSeg;
        info->mBeat = n;
    }
    return n;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO);
#ifdef SKIP_ASM
// 96.65%: same behaviour, see docs/problematic_functions.md.
// Gives the part of a node to start on for a track, by the sync mode of the node it links to.
int PATHI_calcwaitbeat(PATHFINDNODE* node, PATHTRACK* track, PATHBEATINFO* info)
{
    PATHFINDNODE* target = PathNode(node->mLinkAndSync >> 20);
    PathStreamRecord record;
    unsigned int timing;
    int segment;
    int result;

    // The two identical arms below keep retail's unused "done > count" compare.
    if (track == 0 || track->next == 0) {
        return (target->mLinkAndSync & 0x300) == 0;
    }
    segment = PATHI_beatinfo(track, info);
    record = pfstate->Unknown50[node->mSample - 1];
    timing = node->mTimingAndBranches;
    if ((target->mLinkAndSync & 0x300) == 0x200) {
        int done = (unsigned int)info->mRemaining / (unsigned int)info->mBeatDuration;
        int count = ((timing >> 20) & 0xF) * ((timing >> 24) & 0xF);
        if (done > count) {
            count -= done;
            result = count + 1;
        } else {
            count -= done;
            result = count + 1;
        }
    } else if ((target->mLinkAndSync & 0x300) == 0x100) {
        int count = info->mBeatsPerBar;
        result = (unsigned int)(segment + 1) % count + 1;
        if (result == 0) {
            result = count;
        }
    } else {
        result = (target->mLinkAndSync & 0x300) == 0x300;
    }
    return result;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_nextnode__Fii);
#ifdef SKIP_ASM
// Picks the node that follows node `node` for a selector value from the node's branch table: the first branch whose
// range holds the selector wins, else the branch with the nearest range edge; -1 when the node has no branches. A
// track looping this node uses its remaining loop count as the selector and counts it down.
int PATHI_nextnode(int node, int selector)
{
    PATHPROJECT* project = pfstate;
    int nextNode = -1;
    PATHFINDNODE* record = (PATHFINDNODE*)(project->Unknown34 + project->Unknown38[node]);
    unsigned int w0 = record->mWord0;
    PATHTRACK* track = project->Unknown58[(w0 >> 16) & 0x1F];
    PATHFINDBRANCH* branch = record->mBranches;
    unsigned int i;
    if (track->Unknown2C == node) {
        selector = track->repeat & 0x7F;
        if ((int)w0 >> 28 > 0) {
            if (--track->repeat == -1) {
                track->Unknown2C = -1;
            }
        }
    }
    for (i = 0; i < ((record->mTimingAndBranches >> 12) & 0x1F); i++) {
        if (selector >= branch[i].mLow && branch[i].mHigh >= selector) {
            nextNode = branch[i].mNode;
            break;
        }
    }
    if (nextNode < 0) {
        int n = (record->mTimingAndBranches >> 12) & 0x1F;
        if (n <= 0) {
            nextNode = -1;
        } else {
            PATHFINDBRANCH* best = branch;
            int bd = 0x7F;
            int k;
            for (k = 0; k < n; k++) {
                int loDist = branch[k].mLow - selector;
                int hiDist = branch[k].mHigh - selector;
                int nearDist;
                if (loDist < 0)
                    loDist = -loDist;
                if (hiDist < 0)
                    hiDist = -hiDist;
                nearDist = loDist < hiDist ? loDist : hiDist;
                if (nearDist < bd) {
                    bd = nearDist;
                    best = &branch[k];
                }
            }
            nextNode = (unsigned short)best->mNode;
        }
    }
    return nextNode;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_enternode__Fiii);
#ifdef SKIP_ASM
// Follows a path from a node through its control nodes until a playable node and returns it.
int PATHI_enternode(int current, int target, int velocity)
{
    PATHACTION action;
    PATHEVENT event;
    PATHFINDNODE* node;
    PATHTRACK* track;
    unsigned int t;
    unsigned int w;
    short k;
    short type;
    int save;

    save = velocity;
    k = PATHI_routenode(current, target);
    node = PathNode(k);
    track = pfstate->Unknown58[node->mPackedControl & 0x1F];
    while (node->mSample <= 0) {
        type = node->mSample;
        if (type == 0) {
            track->next = node;
            if (node->mLinkAndSync & 0x7C00) {
                memset(&event, 0, 0x10);
                memset(&action, 0, 0x10);
                t = pfstate->Unknown54[((node->mLinkAndSync >> 10) & 0x1F) - 1];
                if (t & 0x80) {
                    action.cue.Unknown0C = 100;
                } else {
                    action.cue.Unknown0C = 0;
                }
                action.cue.Unknown0D_7 = (t >> 7) & 1;
                action.cue.Unknown09 = 6;
                action.cue.Unknown0E = 9632;
                action.cue.Unknown0D_0 = ((node->mLinkAndSync >> 10) & 0x1F) - 1;
                action.cue.Unknown08 = -1;
                event.Unknown04 = action.cue.Unknown0E;
                action.Unknown04 = milliseconds + action.cue.Unknown0E;
                action.mTrackMask = 0x1F000001;
                event.Unknown0C_12 = 0;
                PATHI_addaction(&event, &action);
                PATHI_addevent(pfstates[0].Unknown30, PATHI_copyevent(&event));
            }
            if ((node->mTimingAndBranches & 0xE0000) == 0x20000) {
                velocity = (milliseconds / 23) & 0x7F;
            }
            if (songprogress != 0) {
                songprogress(pflock, k);
            }
        } else if (type == -1) {
            w = node->mWord0;
            if (w & 0xF0000000) {
                if (k != track->Unknown2C) {
                    track->Unknown2C = k;
                    track->repeat = w >> 28;
                }
            }
        } else if (type == -2) {
            velocity = (milliseconds / 23) & 0x7F;
        } else if (type == -3) {
            PATHI_addevent(pfstate->Unknown30,
                           (PATHEVENT*)(pfstate->Unknown34 + pfstate->Unknown40[(node->mFlagsAndEvent >> 2) & 0xFFF]));
        }
        t = PATHI_nextnode(k, velocity);
        velocity = save;
        k = PATHI_routenode(current, t);
        node = PathNode(k);
    }
    return (short)PATHI_routenode(current, k);
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_routenode__Fii);
#ifdef SKIP_ASM
// Maps a node through the route list of node `index`: a list of (from, to) pairs.
int PATHI_routenode(int index, int value)
{
    PATHPROJECT* project;
    int list;
    if (index < 0) {
        return value;
    }
    project = pfstate;
    list = *(unsigned char*)(project->Unknown34 + project->Unknown38[index] + 1);
    if (!list) {
        return value;
    }
    {
        int start = project->Unknown48[list - 1];
        int count = project->Unknown48[list] - start;
        int* pairs = (int*)project->Unknown34 + start;
        int i;
        for (i = 0; i < count; i++) {
            int pair = pairs[i];
            if (value == pair >> 16) {
                value = pair & 0xFFFF;
            }
        }
    }
    return value;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_seeknextnode__Fi);
#ifdef SKIP_ASM
// Moves a track on to its next node and queues it, or hands the path to another track. The track and the event count
// are restored when queueing fails.
void PATHI_seeknextnode(int index)
{
    PATHTRACK save;
    PATHTRACK* track;
    PATHTRACK* w;
    PATHFINDNODE* node;
    int old;
    int ch;
    int sel;
    int n;
    int k;
    int queueResult;

    sel = -1;
    old = pfstate->Unknown91C;
    track = pfstate->Unknown58[index];
    save = *track;
    ch = -1;
    k = track->node;
    node = PathNode(k);
    n = track->part;
    if (track->Unknown2F) {
        ch = 1;
    }
    if (n > 0 && (node->mFlagsAndEvent & 2) &&
        (int)(((node->mTimingAndBranches >> 24) & 0xF) * ((node->mTimingAndBranches >> 20) & 0xF)) >= n) {
        sel = k;
        ch = n;
    } else if (track->node >= 0) {
        sel = PATHI_nextnode(track->node, track->Unknown01);
    }
    if (sel >= 0) {
        sel = PATHI_enternode(track->node, sel, track->Unknown01);
    }
    node = PathNode(sel);
    w = pfstate->Unknown58[node->mPackedControl & 0x1F];
    if (w != 0 && w != track) {
        track->node = -1;
        track->part = ch;
        PATHI_nodeevent(sel);
        return;
    }
    track->node = sel;
    track->part = ch;
    queueResult = PATHI_queuenode(track);
    if (queueResult >= 0 || queueResult == -9999) {
        return;
    }
    pfstate->Unknown91C = old;
    *track = save;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_nodeevent__Fi);
#ifdef SKIP_ASM
// Posts an event that starts node `index` on its own track, after the leading track's current beat when one is
// playing. Does nothing when the node's track slot is empty. Returns the queued copy of the event, or 0.
PATHEVENT* PATHI_nodeevent(int index)
{
    PATHACTION action;
    PATHEVENT event;
    PATHBEATINFO info;
    PATHPROJECT* project = pfstate;
    PATHFINDNODE* node = (PATHFINDNODE*)(project->Unknown34 + project->Unknown38[index]);
    PATHEVENT* copy = 0;
    int k, tracks;
    if (node != 0) {
        k = node->mPackedControl & 0x1F;
        if (project->Unknown58[k] != 0) {
            tracks = (int)((1L << k) | 0x11000000);
            memset(&event, 0, 0x10);
            memset(&action, 0, 0x10);
            if (pfstate->Unknown00 >= 0) {
                PATHI_beatinfo(pfstate->Unknown58[pfstate->Unknown00], &info);
                action.wait.Unknown09 = 2;
                action.mTrackMask = tracks;
                action.wait.Unknown0C = info.mRemaining - 10;
                PATHI_addaction(&event, &action);
            }
            action.node.Unknown09 = 4;
            action.mTrackMask = tracks;
            action.node.Unknown08 = (node->mWord0 >> 21) & 0x3F;
            action.node.Unknown0C = index;
            action.node.Unknown0E = -1;
            PATHI_addaction(&event, &action);
            copy = PATHI_copyevent(&event);
            PATHI_addevent(tracks, copy);
        }
    }
    return copy;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_queuenode__FP9PATHTRACK);
#ifdef SKIP_ASM
static inline void LeadTiming(PATHTRACK* track, PATHBEATINFO* info) // descriptive
{
    if (PATHI_beatinfo(track, info) < 0) {
        info->mBeatDuration = 0;
        info->mBeatRemaining = 0xFFFFFFFF;
    }
}

// PATHI_sampleoffset, inlined.
static inline int SampleOffset(int index) // descriptive
{
    int offset = 0;
    PATHFINDNODE* node;
    if (index < 0 || index >= ((PathMapHeader*)pfstate->Unknown34)->Unknown12) {
        return 0;
    }
    node = PathNode(index);
    if (node->mSample > 0) {
        int sample = node->mSample - 1;
        offset = pfstate->Unknown50[sample].mByteOffset;
    }
    return offset;
}

// 99.73%: same behaviour, see docs/problematic_functions.md.
// Queues the next piece of a track's current node on its stream, timed against the leading track when it follows
// one. Returns the stream request, 0 when there is no node, or -9999 when it is too early.
int PATHI_queuenode(PATHTRACK* self)
{
    PATHTRACK* lead = 0;
    int offset;
    int how = 0;
    int hold = 0;
    int picked = 0;
    int part;
    int queued = 0;
    PATHBEATINFO timing;
    PATHBEATINFO other;
    PATHFINDNODE* node;
    unsigned int i;

    int total;
    int volume;

    if (pfstate->Unknown00 >= 0) {
        lead = pfstate->Unknown58[pfstate->Unknown00];
    }

    if (self->node >= 0) {
        total = 0;
        for (i = 0; i < self->chunks; i++) {
            int size = func_002AEAA8(self->sound, i);
            if (size >= 0) {
                total += size;
            }
        }

        node = PathNode(self->node);
        if (!self->Unknown2F) {
            if (total <= 0) {
                hold = -1;
                if (self->Unknown4C == 0) {
                    self->Unknown4C = milliseconds;
                }
            }
            self->part = -1;
        } else if (self->part <= 0) {
            int value;
            picked = 1;
            value = PATHI_calcwaitbeat(node, lead, &timing);
            self->part = value;
            how = value << 27 >> 27;
            if (self->part <= 0) {
                self->part = 1;
            }
        }
        part = self->part;

        volume = (int)(self->Unknown04 * 0.01 * self->Unknown34);
        if (volume < 0) {
            volume = PATHI_getplayervolume(self->sound);
        }
        self->next = PathNode(node->mLinkAndSync >> 20);
        self->length = self->Unknown44 = pfstate->Unknown50[node->mSample - 1].mDuration;
        offset = SampleOffset(self->node);

        if (self->Unknown2F) {
            if (lead != 0 && lead != self &&
                ((self->next->mLinkAndSync & 0x300) == 0x100 || (self->next->mLinkAndSync & 0x300) == 0x200 ||
                 (self->next->mLinkAndSync & 0x300) == 0x300)) {
                int wait;
                if (node->mTimingAndBranches & 0xF00000) {
                    self->Unknown44 /= (node->mTimingAndBranches >> 20) & 0xF;
                }
                if (node->mTimingAndBranches & 0x0F000000) {
                    self->length /= ((node->mTimingAndBranches >> 24) & 0xF) * ((node->mTimingAndBranches >> 20) & 0xF);
                }

                if (!picked) {
                    if (self->Unknown10C != 0) {
                        if (self->Unknown10C >= milliseconds + 5) {
                            return -9999;
                        }
                        self->Unknown10C = 0;
                        LeadTiming(lead, &other);
                        wait = other.mBeatRemaining;
                        if (other.mBeatDuration / 2 >= wait) {
                            wait += other.mBeatDuration;
                        }
                        self->Unknown48 = wait + milliseconds;
                    } else {
                        LeadTiming(lead, &other);
                        wait = other.mBeatRemaining;
                        if ((int)self->length / 2 >= wait) {
                            wait += other.mBeatDuration;
                        }
                        self->Unknown48 = milliseconds + wait;
                    }
                } else {
                    unsigned int mode = self->next->mLinkAndSync & 0x300;
                    if (mode == 0x100 || mode == 0x300) {
                        self->Unknown48 = 0;
                        wait = timing.mBeatRemaining;
                        self->Unknown10C = wait + milliseconds;
                        self->Unknown10C -= self->Unknown10C % 10;
                        return -9999;
                    }
                    if (mode == 0x200) {
                        if (how < 0) {
                            how = -how;
                            wait = timing.mBeatRemaining + how * timing.mBeatDuration;
                        } else {
                            wait = timing.mBeatRemaining;
                        }
                        self->Unknown48 = milliseconds + wait;
                    }
                }

                if (milliseconds - D_0044F79C >= self->length >> 1) {
                    queued = 1;
                    self->request = pathxSND_play(self->sound, hold, self->path, offset, self->length,
                                                  (signed char)volume, self->part, 0);
                    D_0044F79C = milliseconds;
                }
            } else {
                self->Unknown48 = 0;
                self->request = pathxSND_play(self->sound, hold, self->path, offset, self->length,
                                              (signed char)volume, self->part, 0);
            }
            self->Unknown4C = 0;
            if (queued) {
                int old = self->part;
                self->part = old + 1;
                if (old >= (int)(((node->mTimingAndBranches >> 24) & 0xF) * ((node->mTimingAndBranches >> 20) & 0xF)) ||
                    !(node->mFlagsAndEvent & 2)) {
                    self->part = 0;
                }
            }
        } else {
            self->request = pathxSND_play(self->sound, hold, self->path, offset, self->length,
                                          (signed char)volume, self->part, 0);
        }

        if (self->request >= 0) {
            PathChunk* record = &self->chunkList[self->chunk];
            node = PathNode(self->node);
            record->Unknown0C = self->request;
            record->Unknown00 = self->node;
            record->Unknown04 = pfstate->Unknown50[node->mSample - 1].mDuration;
            record->Unknown08 = part;
            self->chunk++;
            if (self->chunk >= self->chunks) {
                self->chunk = 0;
            }
        }
    } else {
        self->next = 0;
        self->part = 0;
        self->request = -1;
        self->node = -1;
        return 0;
    }
    return self->request;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_sampleoffset__Fi);
#ifdef SKIP_ASM
// The stream offset of a node's sample; 0 for a control node or a node out of range.
int PATHI_sampleoffset(int index)
{
    int result = 0;
    if (index < 0 || index >= ((PathMapHeader*)pfstate->Unknown34)->Unknown12) {
        return 0;
    }
    {
        PATHFINDNODE* node = PathNode(index);
        int n = node->mSample;
        if (n > 0) {
            n--;
            result = pfstate->Unknown50[n].mByteOffset;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_timeremaining__FiPi);
#ifdef SKIP_ASM
// The time to the track's next beat, or -1 when it has none; stores the beat length through out when it is not null.
// The handle goes to PATHI_beatinfo as is.
int PATHI_timeremaining(int trackhandle, int* out)
{
    PATHBEATINFO info;
    if (PATHI_beatinfo((PATHTRACK*)trackhandle, &info) < 0) {
        info.mBeatDuration = 0;
        info.mBeatRemaining = 0xFFFFFFFF;
    }
    if (out) {
        *out = info.mBeatDuration;
    }
    return info.mBeatRemaining;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_queuedrequests__FP9PATHTRACK);
#ifdef SKIP_ASM
// The sum of the sizes of the track's queued chunks.
int PATHI_queuedrequests(PATHTRACK* track)
{
    int total = 0;
    unsigned int i;
    for (i = 0; i < track->chunks; i++) {
        int size = func_002AEAA8(track->sound, i);
        if (size >= 0) {
            total += size;
        }
    }
    return total;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_pickclosestbranch__FiiP14PATHFINDBRANCH);
#ifdef SKIP_ASM
// The node of the branch whose range edge is nearest to `key`; -1 when there are none.
int PATHI_pickclosestbranch(int count, int key, PATHFINDBRANCH* branches)
{
    PATHFINDBRANCH* found;
    int best;
    int i;
    found = branches;
    if (count <= 0) {
        return -1;
    }
    best = 0x7F;
    for (i = 0; i < count; i++) {
        int low = branches[i].mLow - key;
        int high = branches[i].mHigh - key;
        int distance;
        if (low < 0) {
            low = -low;
        }
        if (high < 0) {
            high = -high;
        }
        distance = low < high ? low : high;
        if (distance < best) {
            best = distance;
            found = &branches[i];
        }
    }
    return (unsigned short)found->mNode;
}
#endif

INCLUDE_RODATA("lib/path/pathnode", D_00495B98);

INCLUDE_RODATA("lib/path/pathnode", jtbl_00495BA0);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int D_0044F79C = 0;
#endif
