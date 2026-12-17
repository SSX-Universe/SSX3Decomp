// EA PathFinder: pathinit. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
// PATH_version (returns pathlibauthor) closes the file: no static initialiser here, and GoldenEye's author.cpp
// holds only data.
#include "common.h"
#include "string.h"
#include "stdio.h"
#include "lib/path/pathi.h"

// One sub-bank's entry in a track's sub-bank table (12 bytes). Descriptive (NFL Street 2: PathSubBankInfo_t).
struct PathSubBankInfo {
    /* 0x0 */ unsigned int evictionorder; // the entry with the smallest one is released first
    /* 0x4 */ unsigned int sizea;
    /* 0x8 */ unsigned int sizeb;
};

// A track's sub-bank table: the entries follow the 0xC-byte header. Descriptive.
struct PathSubBankTable {
    /* 0x0 */ unsigned short count;
    /* 0x2 */ unsigned short policy; // 0: evict the oldest bank, 1: release the smallest, 2: no limit
    /* 0x4 */ unsigned int limita;
    /* 0x8 */ unsigned int limitb;
};

extern char D_00495B90[]; // the stream name format (a number and a file name)

INCLUDE_ASM("lib/path/pathinit", PATHI_init__Fv);
#ifdef SKIP_ASM
int PATHI_init(void)
{
    int i;
    int j;
    if (pflock) {
        return -0x12;
    }
    for (i = 0; i < 4; i++) {
        pfstates[i].Map = 0;
        pfstates[i].TrackData = 0;
        for (j = 0; j < 0x18; j++) {
            pfstates[i].Tracks[j] = 0;
        }
    }
    inited = 1;
    debugchannels = 0x100;
    pfstate = 0;
    paused = 0;
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_addmapfile__FPc);
#ifdef SKIP_ASM
// Gives a path data file a free project slot and finds its tables. Returns the file's project number, -1 when there
// is no free slot or the file is not a path file, or -18 while another slot is selected.
int PATH_addmapfile(char* pmap)
{
    PathMapHeader* file = (PathMapHeader*)pmap;
    int result = -1;
    int slot = 4;
    int same;
    int project;
    int i;

    if (!inited) {
        PATHI_init();
    }
    if (pflock) {
        return -0x12;
    }
    same = 0;
    project = file->Project;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map == 0) {
            if (slot == 4) {
                slot = i;
            }
        } else if (pfstates[i].Map->Project == project) {
            same++;
        }
    }
    if (slot < 4 && file->Magic == 0x50464478 && file->Version == 4) {
        PATHPROJECT* state;
        PathMapHeader* data;
        char* node;
        char* events;
        char* event;
        short* offsets;

        memset(&pfstates[slot], 0, sizeof(PATHPROJECT));
        pfstates[slot].Map = file;
        pfstates[slot].Handle = (0x10000000 << same) | (0x1000000 << project);
        PATHI_switchvoice(pfstates[slot].Handle);
        state = pfstate;
        data = state->Map;
        offsets = (short*)(data + 1);
        state->NodeOffsets = offsets;
        state->Unknown3C = (char*)(offsets + data->NumNodes);
        // The events start after the last node (0x10 bytes and a word per branch, bits 12-16 of its word 1).
        node = (char*)data + offsets[data->NumNodes - 1] * 4;
        events = node + ((*(unsigned int*)(node + 4) >> 10) & 0x7C);
        events = (char*)((int)(events + 0x13) & ~3);
        state->EventOffsets = (short*)events;
        state->Unknown44 = (char*)(((int)((short*)events + data->NumEvents) + 3) & ~3);
        // The next table starts after the last event (0x10 bytes and 0x10 per action).
        event = (char*)data + ((short*)events)[data->NumEvents - 1] * 4;
        event += 0x10 + ((*(unsigned short*)(event + 0xE) & 0x3F) << 4);
        event = (char*)(((int)event + 3) & ~3);
        state->RouteOffsets = (int*)event;
        state->TrackOffsets = (int*)data + ((int*)event)[data->Unknown10];
        state->StreamRecords = (PathStreamRecord*)(state->TrackOffsets + data->NumTracks + 1);
        state->Cues = (unsigned int*)((int*)data + state->TrackOffsets[data->NumTracks]);
        for (int j = 0; j < 16; j++) {
            state->Events[j] = 0;
        }
        pfstate->ServiceStep = 50;
        pfstate->ServiceStepB = 10;
        pfstate->Fades[0].Time = 1000;
        pfstate->Fades[0].Type = 1;
        result = project;
    }
    pflock = 0;
    pfstate = 0;
    return result;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_createstream__FiPciPviiT1i);
#ifdef SKIP_ASM
// 98.06%: same behaviour, see docs/problematic_functions.md.
// Makes a track for the track handle (bits 0-23: the track; bits 24-31: the project) that streams the file at path.
// Returns 0, -13 when the track is taken, -18 when the library is not ready, or the stream's error.
int PATH_createstream(int trackhandle, char* path, int latency, void* opts, int requests, int maxchunks, char* mem,
                      int size)
{
    unsigned int track = 0;
    unsigned int project;
    int result;
    int i;
    unsigned char* c = (unsigned char*)mem; // the start of mem, then the walk through the path and the name

    if (!inited) {
        return -0x12;
    }
    if (pflock) {
        return -0x12;
    }
    if (!PATHI_switchproject(-1)) {
        return -0x12;
    }
    // The lowest set bit of the track mask.
    while (track < 24 && (((int)((long)trackhandle >> track) ^ 1) & 1)) {
        track++;
    }
    project = trackhandle & 0xFF000000;
    PATHI_switchvoice(trackhandle & (int)project);

    if (pfstate->Tracks[track] != 0) {
        result = -0xD;
    } else {
        PATHTRACK* self = (PATHTRACK*)mem;
        int ch;
        int used;
        PathLevel level;

        memset(self, 0, sizeof(PATHTRACK));
        mem += sizeof(PATHTRACK);
        self->Requests = (PATHREQUEST*)mem;
        mem += requests * sizeof(PATHREQUEST);
        used = mem - (char*)c;
        mem += 0x10 - used % 0x10;
        size -= mem - (char*)c;
        memset(self->Requests, 0, requests * sizeof(PATHREQUEST));
        for (i = 0; i < requests; i++) {
            self->Requests[i].Request = -1;
        }

        self->Track = track;
        self->PreviousController = 0;
        self->Controller = pfstate->DefaultController;
        self->State = 2;
        self->Volume = volscale;
        self->Latency = (unsigned short)latency;
        level.Level = -1;
        level.Unknown1 = 0;
        level.Node = 0xFFFF;
        self->Unknown2E = -1;
        self->FadeTo = -1;
        self->FadeFrom = -1;
        self->FadeType = -1;
        self->SfxFadeTo = -1;
        self->SfxFadeFrom = -1;
        self->SfxFadeType = -1;
        self->DryFadeFrom = -1;
        self->DryFadeType = -1;
        self->NumRequests = (unsigned char)requests;
        self->Levels[0] = level;
        self->Levels[1] = level;
        self->Levels[2] = level;
        self->Levels[0].Level = 0x7F;
        self->LoopNode = -1;
        if (latency < 0x32) {
            self->Streamed = 1;
        } else {
            self->Part = -1;
        }

        strcpy(self->Path, path);
        for (c = (unsigned char*)path + strlen(path); c >= (unsigned char*)path; c--) {
            if (*c == '\\' || *c == '/' || *c == ':') {
                break;
            }
        }
        // The lowest set bit of the project's class bits.
        i = 0;
        while (i < 4 && ((int)(((long)project >> (i + 28)) & 1)) == 0) {
            i++;
        }
        sprintf(self->Name, D_00495B90, i + 1, c + 1);
        // Keep the leading letters and digits; pad with spaces to 11 characters.
        ch = 'a';
        for (c = (unsigned char*)self->Name + 1; c < (unsigned char*)self->Name + sizeof(self->Name); c++) {
            ch = (ch != 0 && *c != 0) ? (*c | 0x20) : 0;
            if ((unsigned int)(ch - 'a') < 26 || (unsigned int)(ch - '0') < 10) {
                continue;
            }
            ch = 0;
            if (c >= (unsigned char*)self->Name + 0xC) {
                *c = 0;
                break;
            }
            *c = ' ';
        }

        pfstate->Tracks[track] = self;
        if (PATH_numtracks(0x0F000000) == 1) {
            pathxSND_create(PATHI_servicetask, PATHI_servicetimer);
        }
        self->Name[0xB] = 0;
        self->Sound = PATHI_createplayer(self->Name, (SNDPLAYOPTS*)opts, requests, maxchunks, mem, size);
        if (self->Sound < 0) {
            pfstate->Tracks[track] = 0;
            result = self->Sound;
        } else {
            self->Request = -1;
            result = 0;
        }
    }
    pflock = 0;
    pfstate = 0;
    return result;
}
#endif

static inline int isOff(unsigned int mask, int bit)
{
    return ((mask >> bit) & 1) == 0;
}

INCLUDE_ASM("lib/path/pathinit", PATH_destroy__Fi);
#ifdef SKIP_ASM
// Closes the first track trackhandle names, and frees the project (and shuts the sound side down) when nothing is
// left. Returns the closed track, 0 when none or the library isn't up and idle. Likely a retail bug, kept: when
// nothing matches, the "project empty" step still runs on the stale selection.
int PATH_destroy(int trackhandle)
{
    PATHTRACK* track = 0;
    int i, j;
    unsigned int handle, classBits, groupBits;
    int left;

    if (inited == 0) {
        return 0;
    }
    if (pflock != 0) {
        return 0;
    }
    if (PATHI_switchproject(-1) == 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map != 0) {
            handle = pfstates[i].Handle;
            classBits = handle & 0xF0000000;
            if ((classBits & trackhandle) != 0) {
                groupBits = handle & 0x0F000000;
                if ((groupBits & trackhandle) != 0 && PATHI_switchproject(i & 0xFF) != 0) {
                    for (j = 0; j < 24; j++) {
                        int player;
                        track = pfstate->Tracks[j];
                        if (track == 0 || isOff(trackhandle, j)) {
                            continue;
                        }
                        player = track->Sound;
                        pfstate->Tracks[j] = 0;
                        pathxSND_close(player);
                        goto done;
                    }
                }
            }
        }
    }
done:
    if (PATH_numtracks(0x1000000 << i) == 0) {
        pfstate->Map = 0;
        pfstate->UnknownB8 = 0;
        PATHI_sortprojects();
    }
    left = PATH_numtracks(0x0F000000);
    if (inited != 0 && left == 0 && track != 0) {
        pathxSND_destroy();
        inited = 0;
    }
    pflock = 0;
    pfstate = 0;
    return (int)track;
}
#endif

static inline int bitClear(int value)
{
    return !(value & 1);
}

INCLUDE_ASM("lib/path/pathinit", PATH_bytesperms__Fii);
#ifdef SKIP_ASM
// Returns a rounded scale of a track's last stream-segment ratio: (int)(ratio * multiplier + 0.5). -18 unless the
// library is up and idle, 0 when the project or track is missing. As in the retail code the largest ratio is tracked
// but the last one is scaled, and both early returns of 0 leave the lock set.
int PATH_bytesperms(int trackhandle, int multiplier)
{
    float ratio, max;
    unsigned int i;
    PATHPROJECT* state;
    int* base;
    int* segment;
    int rounded;

    ratio = 0.0f;
    max = 0.0f;
    if (inited == 0 || pflock != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    if (PATHI_switchvoice(trackhandle & 0xFF000000) == 0) {
        return 0;
    }
    i = 0;
    while (i < 24 && bitClear((long)trackhandle >> i)) {
        i++;
    }
    state = pfstate;
    base = (int*)state->Map;
    if (((PathMapHeader*)base)->NumTracks < i) {
        return 0;
    }
    for (segment = base + state->TrackOffsets[i]; segment < base + state->TrackOffsets[i + 1] - 2; segment += 2) {
        ratio = (float)((unsigned int)(segment[2] - segment[0]) << 7) / (float)(unsigned int)segment[1];
        if (max < ratio) {
            max = ratio;
        }
    }
    rounded = (unsigned int)((double)(ratio * multiplier) + 0.5);
    pflock = 0;
    pfstate = 0;
    return rounded;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_loadsubbank__Fiii);
#ifdef SKIP_ASM
// Loads sub-bank index on a track, first evicting a loaded one when the track's limits would be exceeded. Returns
// -18 unless the library is up and idle, 0 when nothing was loaded.
int PATH_loadsubbank(int trackhandle, int index, int handle)
{
    int ret = 0;
    PATHTRACK* track;
    PathSubBankTable* table;
    PathSubBankInfo* entry;

    if (inited == 0 || pflock != 0 || PATHI_switchproject(-1) == 0) {
        return -18;
    }
    track = PATHI_gettrackptr(trackhandle);
    if (track != 0) {
        table = (PathSubBankTable*)PATHI_gettrackdata(trackhandle);
        entry = (PathSubBankInfo*)(table + 1);
        entry += index;
        if (table != 0 && table->policy != 2) {
            if (table->limita < track->SubBankSizeA + entry->sizea ||
                table->limitb < track->SubBankSizeB + entry->sizeb) {
                if (table->policy == 1) {
                    unsigned int min = 0x7FFFFFFF;
                    int sel = -1;
                    int i;
                    entry = (PathSubBankInfo*)(table + 1);
                    for (i = 0; i < table->count; i++, entry++) {
                        if (entry->evictionorder <= min) {
                            min = entry->evictionorder;
                            sel = i;
                        }
                    }
                    if (sel == index) {
                        return 0;
                    }
                    PATH_unloadsubbank(trackhandle, sel);
                } else if (table->policy == 0) {
                    pathxSND_freeoldestbank(trackhandle);
                }
            }
        }
        ret = pathxSND_loadbank(track->Sound, (int)track->Path, index, handle);
    }
    pflock = 0;
    pfstate = 0;
    return ret;
}
#endif

INCLUDE_ASM("lib/path/pathinit", func_003D2FA0__Fv);
#ifdef SKIP_ASM
void func_003D2FA0(void)
{
    func_003D16C8();
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_getdebugchannels__Fv);
#ifdef SKIP_ASM
int PATH_getdebugchannels(void)
{
    return PATHI_getdebugchannels();
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_shutdown__Fv);
#ifdef SKIP_ASM
int PATH_shutdown(void)
{
    PATH_destroy(-1);
    inited = 0;
    pflock = 0;
    return 0;
}
#endif

INCLUDE_ASM("lib/path/pathinit", func_003D3010__Fv);
#ifdef SKIP_ASM
void func_003D3010(void)
{
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_setcallbacks__Fii);
#ifdef SKIP_ASM
void PATH_setcallbacks(int songprogress_, int eventrelease_)
{
    songprogress = (void (*)(int, int))songprogress_;
    eventrelease = (void (*)(int, int))eventrelease_;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_getplayer__Fi);
#ifdef SKIP_ASM
int PATH_getplayer(int trackhandle)
{
    PATHTRACK* track = PATHI_gettrackptr(trackhandle);
    if (track == 0) {
        return -8;
    }
    return track->Sound;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_streammemsize__Fii);
#ifdef SKIP_ASM
// A buffer size for a stream with count request records, rounded to 16 bytes with 16 to spare.
int PATH_streammemsize(int count, int unknown)
{
    int size = PATHI_memsize(count, unknown) + 0x110;
    size += count * 16;
    return size / 16 * 16 + 16;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_setstreamparms__Fiii);
#ifdef SKIP_ASM
void PATH_setstreamparms(int trackhandle, int first, int second)
{
    if (inited && !pflock && PATHI_switchproject(-1)) {
        PATHTRACK* track = PATHI_gettrackptr(trackhandle);
        int player = track ? track->Sound : -8;
        pathxSND_setstreammem(player, first, second);
        pflock = 0;
        pfstate = 0;
    }
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_unloadsubbank__Fii);
#ifdef SKIP_ASM
int PATH_unloadsubbank(int trackhandle, int index)
{
    int result = 0;
    PATHTRACK* track;
    if (!inited || pflock || !PATHI_switchproject(-1)) {
        return -0x12;
    }
    track = PATHI_gettrackptr(trackhandle);
    if (track) {
        result = pathxSND_unloadbank(track->Sound, index);
    }
    pflock = 0;
    pfstate = 0;
    return result;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_setprojectparms__FUiii);
#ifdef SKIP_ASM
void PATH_setprojectparms(unsigned int projects, int first, int second)
{
    int i;
    if (!inited || pflock || !PATHI_switchproject(-1)) {
        return;
    }
    projects &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map && (pfstates[i].Handle & projects)) {
            pfstates[i].ServiceStep = first;
            pfstates[i].ServiceStepB = second;
        }
    }
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_version__Fv);
#ifdef SKIP_ASM
void* PATH_version(void)
{
    return pathlibauthor;
}
#endif

INCLUDE_RODATA("lib/path/pathinit", D_00495B90);

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
char pathlibauthor[] = "AUTHOR:  Bjaques, Thursday 06:18PM Sep 04, 2003, V4.04.10";
#endif
