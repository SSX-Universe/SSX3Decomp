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

extern unsigned int gLastFollowOnTime; // descriptive name: when the last follow-on was queued

static inline PATHFINDNODE* PathNode(int index) // descriptive
{
    return (PATHFINDNODE*)((unsigned int*)pfstate->Map + pfstate->NodeOffsets[index]);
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

    node = PathNode(track->Node);
    record = pfstate->StreamRecords[node->Sample - 1];
    len = record.Duration;
    if (node->TimingAndBranches & 0x0F000000) {
        len /= (unsigned int)(((node->TimingAndBranches >> 24) & 0xF) * ((node->TimingAndBranches >> 20) & 0xF));
    }
    rate = (float)record.Duration / (float)((node->TimingAndBranches >> 20) & 0xF);
    pathxSND_getposition(track->Sound, &end, &start);
    if (track->Part > 0 && (node->FlagsAndEvent & 2)) {
        startPos = (float)start + (float)track->Length *
                                      (float)(unsigned int)(((node->TimingAndBranches >> 24) & 0xF) *
                                                                ((node->TimingAndBranches >> 20) & 0xF) +
                                                            (1 - track->Part));
        endPos = (float)record.Duration - startPos;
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
        info->BeatsPerBar = (node->TimingAndBranches >> 24) & 0xF;
        info->BeatUnit = (node->LinkAndSync >> 4) & 0xF;
        info->Remaining = (int)startPos;
        info->NodeDuration = record.Duration;
        info->BeatDuration = (int)len;
        info->BarDuration = (int)rate;
        info->BarRemaining = (int)q;
        info->BeatRemaining = (int)toNextSeg;
        info->Beat = n;
    }
    return n;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_calcwaitbeat__FP12PATHFINDNODEP9PATHTRACKP12PATHBEATINFO);
#ifdef SKIP_ASM
// 96.77%: same behaviour, see docs/problematic_functions.md.
// Gives the part of a node to start on for a track, by the sync mode of the node it links to.
int PATHI_calcwaitbeat(PATHFINDNODE* node, PATHTRACK* track, PATHBEATINFO* info)
{
    PATHFINDNODE* target = PathNode(node->LinkAndSync >> 20);
    PathStreamRecord record;
    unsigned int timing;
    int segment;
    int result;

    // The two identical arms below keep retail's unused "done > count" compare.
    if (track == 0 || track->NextNode == 0) {
        return (target->LinkAndSync & 0x300) == 0;
    }
    unsigned int beatSync = 0x200;
    segment = PATHI_beatinfo(track, info);
    record = pfstate->StreamRecords[node->Sample - 1];
    timing = node->TimingAndBranches;
    if ((target->LinkAndSync & 0x300) == beatSync) {
        int done = (unsigned int)info->Remaining / (unsigned int)info->BeatDuration;
        int count = ((timing >> 20) & 0xF) * ((timing >> 24) & 0xF);
        if (done > count) {
            count -= done;
            result = count + 1;
        } else {
            count -= done;
            result = count + 1;
        }
    } else if ((target->LinkAndSync & 0x300) == 0x100) {
        int count = info->BeatsPerBar;
        result = (unsigned int)(segment + 1) % count + 1;
        if (result == 0) {
            result = count;
        }
    } else {
        result = (target->LinkAndSync & 0x300) == 0x300;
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
    PATHFINDNODE* record = (PATHFINDNODE*)((unsigned int*)project->Map + project->NodeOffsets[node]);
    unsigned int w0 = record->Word0;
    PATHTRACK* track = project->Tracks[(w0 >> 16) & 0x1F];
    PATHFINDBRANCH* branch = record->Branches;
    unsigned int i;
    if (track->LoopNode == node) {
        selector = track->Repeat & 0x7F;
        if ((int)w0 >> 28 > 0) {
            if (--track->Repeat == -1) {
                track->LoopNode = -1;
            }
        }
    }
    for (i = 0; i < ((record->TimingAndBranches >> 12) & 0x1F); i++) {
        if (selector >= branch[i].Low && branch[i].High >= selector) {
            nextNode = branch[i].Node;
            break;
        }
    }
    if (nextNode < 0) {
        int n = (record->TimingAndBranches >> 12) & 0x1F;
        if (n <= 0) {
            nextNode = -1;
        } else {
            PATHFINDBRANCH* best = branch;
            int bd = 0x7F;
            int k;
            for (k = 0; k < n; k++) {
                int loDist = branch[k].Low - selector;
                int hiDist = branch[k].High - selector;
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
            nextNode = (unsigned short)best->Node;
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
    PATHCUEACTION action;
    PATHCUEEVENT event;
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
    track = pfstate->Tracks[node->PackedControl & 0x1F];
    while (node->Sample <= 0) {
        type = node->Sample;
        if (type == 0) {
            track->NextNode = node;
            if (node->LinkAndSync & 0x7C00) {
                memset(&event, 0, 0x10);
                memset(&action, 0, 0x10);
                t = pfstate->Cues[((node->LinkAndSync >> 10) & 0x1F) - 1];
                if (t & 0x80) {
                    action.Cue.Unknown0C = 100;
                } else {
                    action.Cue.Unknown0C = 0;
                }
                action.Cue.Unknown0D_7 = (t >> 7) & 1;
                action.Cue.Operation = 6;
                action.Cue.Delay = 9632;
                action.Cue.Cue = ((node->LinkAndSync >> 10) & 0x1F) - 1;
                action.Cue.Unknown08 = -1;
                event.Event.Lifetime = action.Cue.Delay;
                action.Action.Time = milliseconds + action.Cue.Delay;
                action.Action.TrackMask = 0x1F000001;
                event.Cue.Unknown0C_12 = 0;
                PATHI_addaction(&event.Event, &action.Action);
                PATHI_addevent(pfstates[0].Handle, PATHI_copyevent(&event.Event));
            }
            if ((node->TimingAndBranches & 0xE0000) == 0x20000) {
                velocity = (milliseconds / 23) & 0x7F;
            }
            if (songprogress != 0) {
                songprogress(pflock, k);
            }
        } else if (type == -1) {
            w = node->Word0;
            if (w & 0xF0000000) {
                if (k != track->LoopNode) {
                    track->LoopNode = k;
                    track->Repeat = w >> 28;
                }
            }
        } else if (type == -2) {
            velocity = (milliseconds / 23) & 0x7F;
        } else if (type == -3) {
            PATHI_addevent(pfstate->Handle, (PATHEVENT*)((unsigned int*)pfstate->Map +
                                                         pfstate->EventOffsets[(node->FlagsAndEvent >> 2) & 0xFFF]));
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
    list = *(unsigned char*)((unsigned int*)project->Map + project->NodeOffsets[index] + 1);
    if (!list) {
        return value;
    }
    {
        int start = project->RouteOffsets[list - 1];
        int count = project->RouteOffsets[list] - start;
        int* pairs = (int*)project->Map + start;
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
    old = pfstate->NumEvents;
    track = pfstate->Tracks[index];
    save = *track;
    ch = -1;
    k = track->Node;
    node = PathNode(k);
    n = track->Part;
    if (track->Streamed) {
        ch = 1;
    }
    if (n > 0 && (node->FlagsAndEvent & 2) &&
        (int)(((node->TimingAndBranches >> 24) & 0xF) * ((node->TimingAndBranches >> 20) & 0xF)) >= n) {
        sel = k;
        ch = n;
    } else if (track->Node >= 0) {
        sel = PATHI_nextnode(track->Node, track->Controller);
    }
    if (sel >= 0) {
        sel = PATHI_enternode(track->Node, sel, track->Controller);
    }
    node = PathNode(sel);
    w = pfstate->Tracks[node->PackedControl & 0x1F];
    if (w != 0 && w != track) {
        track->Node = -1;
        track->Part = ch;
        PATHI_nodeevent(sel);
        return;
    }
    track->Node = sel;
    track->Part = ch;
    queueResult = PATHI_queuenode(track);
    if (queueResult >= 0 || queueResult == -9999) {
        return;
    }
    pfstate->NumEvents = old;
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
    PATHFINDNODE* node = (PATHFINDNODE*)((unsigned int*)project->Map + project->NodeOffsets[index]);
    PATHEVENT* copy = 0;
    int k, tracks;
    if (node != 0) {
        k = node->PackedControl & 0x1F;
        if (project->Tracks[k] != 0) {
            tracks = (int)((1L << k) | 0x11000000);
            memset(&event, 0, 0x10);
            memset(&action, 0, 0x10);
            if (pfstate->MasterTrack >= 0) {
                PATHI_beatinfo(pfstate->Tracks[pfstate->MasterTrack], &info);
                action.ControlBytes.Operation = 2;
                action.TrackMask = tracks;
                action.Operand = info.Remaining - 10;
                PATHI_addaction(&event, &action);
            }
            action.ControlBytes.Operation = 4;
            action.TrackMask = tracks;
            action.ControlBytes.Unknown08 = (node->Word0 >> 21) & 0x3F;
            action.Branch.Node = index;
            action.Branch.Part = -1;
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
        info->BeatDuration = 0;
        info->BeatRemaining = 0xFFFFFFFF;
    }
}

// PATHI_sampleoffset, inlined.
static inline int SampleOffset(int index) // descriptive
{
    int offset = 0;
    PATHFINDNODE* node;
    if (index < 0 || index >= pfstate->Map->NumNodes) {
        return 0;
    }
    node = PathNode(index);
    if (node->Sample > 0) {
        int sample = node->Sample - 1;
        offset = pfstate->StreamRecords[sample].ByteOffset;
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

    if (pfstate->MasterTrack >= 0) {
        lead = pfstate->Tracks[pfstate->MasterTrack];
    }

    if (self->Node >= 0) {
        total = 0;
        for (i = 0; i < self->NumRequests; i++) {
            int size = pathxSND_getrequestposition(self->Sound, i);
            if (size >= 0) {
                total += size;
            }
        }

        node = PathNode(self->Node);
        if (!self->Streamed) {
            if (total <= 0) {
                hold = -1;
                if (self->StartTime == 0) {
                    self->StartTime = milliseconds;
                }
            }
            self->Part = -1;
        } else if (self->Part <= 0) {
            int value;
            picked = 1;
            value = PATHI_calcwaitbeat(node, lead, &timing);
            self->Part = value;
            how = value << 27 >> 27;
            if (self->Part <= 0) {
                self->Part = 1;
            }
        }
        part = self->Part;

        volume = (int)(self->Volume * 0.01 * self->Level);
        if (volume < 0) {
            volume = PATHI_getplayervolume(self->Sound);
        }
        self->NextNode = PathNode(node->LinkAndSync >> 20);
        self->Length = self->Unknown44 = pfstate->StreamRecords[node->Sample - 1].Duration;
        offset = SampleOffset(self->Node);

        if (self->Streamed) {
            if (lead != 0 && lead != self &&
                ((self->NextNode->LinkAndSync & 0x300) == 0x100 || (self->NextNode->LinkAndSync & 0x300) == 0x200 ||
                 (self->NextNode->LinkAndSync & 0x300) == 0x300)) {
                int wait;
                if (node->TimingAndBranches & 0xF00000) {
                    self->Unknown44 /= (node->TimingAndBranches >> 20) & 0xF;
                }
                if (node->TimingAndBranches & 0x0F000000) {
                    self->Length /= ((node->TimingAndBranches >> 24) & 0xF) * ((node->TimingAndBranches >> 20) & 0xF);
                }

                if (!picked) {
                    if (self->RetryTime != 0) {
                        if (self->RetryTime >= milliseconds + 5) {
                            return -9999;
                        }
                        self->RetryTime = 0;
                        LeadTiming(lead, &other);
                        wait = other.BeatRemaining;
                        if (other.BeatDuration / 2 >= wait) {
                            wait += other.BeatDuration;
                        }
                        self->EndTime = wait + milliseconds;
                    } else {
                        LeadTiming(lead, &other);
                        wait = other.BeatRemaining;
                        if ((int)self->Length / 2 >= wait) {
                            wait += other.BeatDuration;
                        }
                        self->EndTime = milliseconds + wait;
                    }
                } else {
                    unsigned int mode = self->NextNode->LinkAndSync & 0x300;
                    if (mode == 0x100 || mode == 0x300) {
                        self->EndTime = 0;
                        wait = timing.BeatRemaining;
                        self->RetryTime = wait + milliseconds;
                        self->RetryTime -= self->RetryTime % 10;
                        return -9999;
                    }
                    if (mode == 0x200) {
                        if (how < 0) {
                            how = -how;
                            wait = timing.BeatRemaining + how * timing.BeatDuration;
                        } else {
                            wait = timing.BeatRemaining;
                        }
                        self->EndTime = milliseconds + wait;
                    }
                }

                if (milliseconds - gLastFollowOnTime >= self->Length >> 1) {
                    queued = 1;
                    self->Request = pathxSND_play(self->Sound, hold, self->Path, offset, self->Length,
                                                  (signed char)volume, self->Part, 0);
                    gLastFollowOnTime = milliseconds;
                }
            } else {
                self->EndTime = 0;
                self->Request = pathxSND_play(self->Sound, hold, self->Path, offset, self->Length,
                                              (signed char)volume, self->Part, 0);
            }
            self->StartTime = 0;
            if (queued) {
                int old = self->Part;
                self->Part = old + 1;
                if (old >= (int)(((node->TimingAndBranches >> 24) & 0xF) * ((node->TimingAndBranches >> 20) & 0xF)) ||
                    !(node->FlagsAndEvent & 2)) {
                    self->Part = 0;
                }
            }
        } else {
            self->Request = pathxSND_play(self->Sound, hold, self->Path, offset, self->Length,
                                          (signed char)volume, self->Part, 0);
        }

        if (self->Request >= 0) {
            PATHREQUEST* record = &self->Requests[self->NextRequest];
            node = PathNode(self->Node);
            record->Request = self->Request;
            record->Node = self->Node;
            record->Length = pfstate->StreamRecords[node->Sample - 1].Duration;
            record->Part = part;
            self->NextRequest++;
            if (self->NextRequest >= self->NumRequests) {
                self->NextRequest = 0;
            }
        }
    } else {
        self->NextNode = 0;
        self->Part = 0;
        self->Request = -1;
        self->Node = -1;
        return 0;
    }
    return self->Request;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_sampleoffset__Fi);
#ifdef SKIP_ASM
// The stream offset of a node's sample; 0 for a control node or a node out of range.
int PATHI_sampleoffset(int index)
{
    int result = 0;
    if (index < 0 || index >= pfstate->Map->NumNodes) {
        return 0;
    }
    {
        PATHFINDNODE* node = PathNode(index);
        int n = node->Sample;
        if (n > 0) {
            n--;
            result = pfstate->StreamRecords[n].ByteOffset;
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
        info.BeatDuration = 0;
        info.BeatRemaining = 0xFFFFFFFF;
    }
    if (out) {
        *out = info.BeatDuration;
    }
    return info.BeatRemaining;
}
#endif

INCLUDE_ASM("lib/path/pathnode", PATHI_queuedrequests__FP9PATHTRACK);
#ifdef SKIP_ASM
// The sum of the sizes of the track's queued chunks.
int PATHI_queuedrequests(PATHTRACK* track)
{
    int total = 0;
    unsigned int i;
    for (i = 0; i < track->NumRequests; i++) {
        int size = pathxSND_getrequestposition(track->Sound, i);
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
        int low = branches[i].Low - key;
        int high = branches[i].High - key;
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
    return (unsigned short)found->Node;
}
#endif

INCLUDE_RODATA("lib/path/pathnode", D_00495B98);

INCLUDE_RODATA("lib/path/pathnode", jtbl_00495BA0);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
unsigned int gLastFollowOnTime = 0;
#endif
