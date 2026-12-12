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

// A path data (map) file's header ('PFDx', version 4); the node offsets follow it. Descriptive (NFL Street 2:
// PathMapHeader_t).
struct PathMapHeader {
    /* 0x00 */ int magic;
    /* 0x04 */ unsigned char version;
    /* 0x05 */ char Unknown05[7];
    /* 0x0C */ unsigned char project;
    /* 0x0D */ unsigned char numtracks; // descriptive
    /* 0x0E */ char Unknown0E;
    /* 0x0F */ unsigned char numevents; // descriptive
    /* 0x10 */ unsigned char Unknown10;
    /* 0x11 */ char Unknown11;
    /* 0x12 */ unsigned short numnodes; // descriptive
    /* 0x14 */ char Unknown14[0xC];
};

// One volume level of a track (4 bytes). Descriptive.
struct PathLevel {
    int Unknown0 : 8;
    unsigned int Unknown1 : 8;
    unsigned int Unknown2 : 16;
};

// One stream request record of a track (16 bytes). Descriptive.
struct PathStreamRequest {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ int Unknown0C; // -1 while unused
};

// One track (voice) of a project, 0x110 bytes. A streamed track lives at the start of the memory PATH_createstream
// is given, followed by its request records and then the stream's own memory.
struct PATHTRACK {
    /* 0x00 */ char track; // descriptive: its number in the project
    /* 0x01 */ char Unknown01;
    /* 0x02 */ char Unknown02;
    /* 0x03 */ char Unknown03;
    /* 0x04 */ char Unknown04; // the volume scale
    /* 0x05 */ char Unknown05[7];
    /* 0x0C */ signed char Unknown0C;
    /* 0x0D */ signed char Unknown0D;
    /* 0x0E */ signed char Unknown0E;
    /* 0x0F */ char Unknown0F[5];
    /* 0x14 */ signed char Unknown14;
    /* 0x15 */ signed char Unknown15;
    /* 0x16 */ signed char Unknown16;
    /* 0x17 */ char Unknown17[5];
    /* 0x1C */ signed char Unknown1C;
    /* 0x1D */ signed char Unknown1D;
    /* 0x1E */ char Unknown1E[2];
    /* 0x20 */ unsigned int Unknown20_0 : 4;
    int Unknown20_4 : 5; // the channel
    unsigned int Unknown20_9 : 5;
    unsigned int requests : 5; // descriptive: the number of request records
    unsigned int Unknown20_19 : 13;
    /* 0x24 */ int Unknown24; // the latency
    /* 0x28 */ char Unknown28[4];
    /* 0x2C */ short Unknown2C;
    /* 0x2E */ signed char Unknown2E;
    /* 0x2F */ char Unknown2F;
    /* 0x30 */ char Unknown30[4];
    /* 0x34 */ PathLevel level[3];
    /* 0x40 */ char Unknown40[0x54 - 0x40];
    /* 0x54 */ int player; // descriptive: the stream player (PATHI_createplayer, PATH_getplayer)
    /* 0x58 */ int Unknown58;
    /* 0x5C */ char path[0x80];  // descriptive
    /* 0xDC */ char name[0x20];  // descriptive: the stream's name
    /* 0xFC */ PathStreamRequest* requestlist; // descriptive
    /* 0x100 */ int Unknown100;
    /* 0x104 */ unsigned int subbanksizea; // descriptive: the loaded sub-banks' sizes
    /* 0x108 */ unsigned int subbanksizeb; // descriptive
    /* 0x10C */ char Unknown10C[4];
};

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

// descriptive (NFL Street 2: PathProject_t)
// One project's state, 0x928 bytes.
struct PATHPROJECT {
    /* 0x000 */ char Unknown000[0xC];
    /* 0x00C */ int Unknown0C; // PATH_setprojectparms' first
    /* 0x010 */ int Unknown10; // PATH_setprojectparms' second
    /* 0x014 */ int Unknown14;
    /* 0x018 */ int Unknown18;
    /* 0x01C */ char Unknown01C[0x10];
    /* 0x02C */ char Unknown2C;
    /* 0x02D */ char Unknown02D[3];
    /* 0x030 */ unsigned int handle; // descriptive: the class (bits 28-31) and group (bits 24-27) bits
    /* 0x034 */ PathMapHeader* map;  // 0 while the slot is free
    /* 0x038 */ short* nodeoffsets;  // descriptive: each node's offset in the map, in words
    /* 0x03C */ char* Unknown3C;
    /* 0x040 */ short* eventoffsets; // descriptive: each event's offset in the map, in words
    /* 0x044 */ char* Unknown44;
    /* 0x048 */ int* Unknown48;
    /* 0x04C */ int* trackoffsets;   // descriptive: each track's first entry, as a word offset into the map
    /* 0x050 */ char* Unknown50;
    /* 0x054 */ char* Unknown54;
    /* 0x058 */ PATHTRACK* tracks[24];
    /* 0x0B8 */ int UnknownB8; // cleared with the slot
    /* 0x0BC */ char Unknown0BC[0xDC - 0xBC];
    // The posted events; the 17th slot is the start of the event pool (NFL Street 2 has the same overlap).
    /* 0x0DC */ PATHEVENT* events[17];
    /* 0x120 */ char eventpool[0x91C - 0x120];
    /* 0x91C */ int numevents;
    /* 0x920 */ char Unknown920[4];
    /* 0x924 */ int* Unknown924;
};

extern PATHPROJECT pfstates[];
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
        pfstates[i].map = 0;
        pfstates[i].Unknown924 = 0;
        for (j = 0; j < 0x18; j++) {
            pfstates[i].tracks[j] = 0;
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
    project = file->project;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].map == 0) {
            if (slot == 4) {
                slot = i;
            }
        } else if (pfstates[i].map->project == project) {
            same++;
        }
    }
    if (slot < 4 && file->magic == 0x50464478 && file->version == 4) {
        PATHPROJECT* state;
        PathMapHeader* data;
        char* node;
        char* events;
        char* event;
        short* offsets;

        memset(&pfstates[slot], 0, sizeof(PATHPROJECT));
        pfstates[slot].map = file;
        pfstates[slot].handle = (0x10000000 << same) | (0x1000000 << project);
        PATHI_switchvoice(pfstates[slot].handle);
        state = pfstate;
        data = state->map;
        offsets = (short*)(data + 1);
        state->nodeoffsets = offsets;
        state->Unknown3C = (char*)(offsets + data->numnodes);
        // The events start after the last node (0x10 bytes and a word per branch, bits 12-16 of its word 1).
        node = (char*)data + offsets[data->numnodes - 1] * 4;
        events = node + ((*(unsigned int*)(node + 4) >> 10) & 0x7C);
        events = (char*)((int)(events + 0x13) & ~3);
        state->eventoffsets = (short*)events;
        state->Unknown44 = (char*)(((int)((short*)events + data->numevents) + 3) & ~3);
        // The next table starts after the last event (0x10 bytes and 0x10 per action).
        event = (char*)data + ((short*)events)[data->numevents - 1] * 4;
        event += 0x10 + ((*(unsigned short*)(event + 0xE) & 0x3F) << 4);
        event = (char*)(((int)event + 3) & ~3);
        state->Unknown48 = (int*)event;
        state->trackoffsets = (int*)data + ((int*)event)[data->Unknown10];
        state->Unknown50 = (char*)(state->trackoffsets + data->numtracks + 1);
        state->Unknown54 = (char*)((int*)data + state->trackoffsets[data->numtracks]);
        for (int j = 0; j < 16; j++) {
            state->events[j] = 0;
        }
        pfstate->Unknown0C = 50;
        pfstate->Unknown10 = 10;
        pfstate->Unknown14 = 1000;
        pfstate->Unknown18 = 1;
        result = project;
    }
    pflock = 0;
    pfstate = 0;
    return result;
}
#endif

INCLUDE_ASM("lib/path/pathinit", PATH_createstream__FiPciPviiT1i);
#ifdef SKIP_ASM
// 92.91%: same behaviour, see docs/problematic_functions.md.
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

    if (!inited || pflock || !PATHI_switchproject(-1)) {
        return -0x12;
    }
    // The lowest set bit of the track mask.
    while (track < 24 && (((int)((long)trackhandle >> track) ^ 1) & 1)) {
        track++;
    }
    project = trackhandle & 0xFF000000;
    PATHI_switchvoice(trackhandle & (int)project);

    result = -0xD;
    if (pfstate->tracks[track] == 0) {
        PATHTRACK* self = (PATHTRACK*)mem;
        int ch;
        int used;
        PathLevel level;

        memset(self, 0, sizeof(PATHTRACK));
        mem += sizeof(PATHTRACK);
        self->requestlist = (PathStreamRequest*)mem;
        mem += requests * sizeof(PathStreamRequest);
        used = mem - (char*)c;
        mem += 0x10 - used % 0x10;
        size -= mem - (char*)c;
        memset(self->requestlist, 0, requests * sizeof(PathStreamRequest));
        for (i = 0; i < requests; i++) {
            self->requestlist[i].Unknown0C = -1;
        }

        self->track = track;
        self->Unknown02 = 0;
        self->Unknown01 = pfstate->Unknown2C;
        self->Unknown04 = volscale;
        self->Unknown24 = (unsigned short)latency;
        level.Unknown0 = -1;
        level.Unknown1 = 0;
        level.Unknown2 = 0xFFFF;
        self->level[0] = level;
        self->level[1] = level;
        self->level[2] = level;
        self->level[0].Unknown0 = 0x7F;
        self->Unknown2E = -1;
        self->Unknown2C = -1;
        self->Unknown100 = 2;
        self->Unknown0E = -1;
        self->Unknown0C = -1;
        self->Unknown0D = -1;
        self->Unknown16 = -1;
        self->Unknown14 = -1;
        self->Unknown15 = -1;
        self->Unknown1C = -1;
        self->Unknown1D = -1;
        self->requests = (unsigned char)requests;
        if (latency < 0x32) {
            self->Unknown2F = 1;
        } else {
            self->Unknown20_4 = -1;
        }

        strcpy(self->path, path);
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
        sprintf(self->name, D_00495B90, i + 1, c + 1);
        // Keep the leading letters and digits; pad with spaces to 11 characters.
        ch = 'a';
        for (c = (unsigned char*)self->name + 1; c < (unsigned char*)self->name + sizeof(self->name); c++) {
            ch = (ch != 0 && *c != 0) ? (*c | 0x20) : 0;
            if ((unsigned int)(ch - 'a') < 26 || (unsigned int)(ch - '0') < 10) {
                continue;
            }
            ch = 0;
            if (c >= (unsigned char*)self->name + 0xC) {
                *c = 0;
                break;
            }
            *c = ' ';
        }

        pfstate->tracks[track] = self;
        if (PATH_numtracks(0x0F000000) == 1) {
            pathxSND_create(PATHI_servicetask, PATHI_servicetimer);
        }
        self->name[0xB] = 0;
        self->player = PATHI_createplayer(self->name, (SNDPLAYOPTS*)opts, requests, maxchunks, mem, size);
        if (self->player < 0) {
            pfstate->tracks[track] = 0;
            result = self->player;
        } else {
            self->Unknown58 = -1;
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
        if (pfstates[i].map != 0) {
            handle = pfstates[i].handle;
            classBits = handle & 0xF0000000;
            if ((classBits & trackhandle) != 0) {
                groupBits = handle & 0x0F000000;
                if ((groupBits & trackhandle) != 0 && PATHI_switchproject(i & 0xFF) != 0) {
                    for (j = 0; j < 24; j++) {
                        int player;
                        track = pfstate->tracks[j];
                        if (track == 0 || isOff(trackhandle, j)) {
                            continue;
                        }
                        player = track->player;
                        pfstate->tracks[j] = 0;
                        pathxSND_close(player);
                        goto done;
                    }
                }
            }
        }
    }
done:
    if (PATH_numtracks(0x1000000 << i) == 0) {
        pfstate->map = 0;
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
    base = (int*)state->map;
    if (((PathMapHeader*)base)->numtracks < i) {
        return 0;
    }
    for (segment = base + state->trackoffsets[i]; segment < base + state->trackoffsets[i + 1] - 2; segment += 2) {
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
            if (table->limita < track->subbanksizea + entry->sizea ||
                table->limitb < track->subbanksizeb + entry->sizeb) {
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
        ret = pathxSND_loadbank(track->player, (int)track->path, index, handle);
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
    return track->player;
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
        int player = track ? track->player : -8;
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
        result = pathxSND_unloadbank(track->player, index);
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
        if (pfstates[i].map && (pfstates[i].handle & projects)) {
            pfstates[i].Unknown0C = first;
            pfstates[i].Unknown10 = second;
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
