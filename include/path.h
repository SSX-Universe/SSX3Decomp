#ifndef PATH_H
#define PATH_H

// EA PathFinder, the interactive music library (src/lib/path): its public API.
// PATH is C++ (mangled) in this generation: GoldenEye: Rogue Agent's and Medal of Honor: European Assault's symbol
// tables list PATH_control__FiUi, PATH_volume__FiSc, PATH_status__FiP10PATHSTATUS and so on. Where our arguments
// match those signatures they are used as is, and the struct and enum names are theirs. SSX 3's PATH is older than
// those games' (and NFL Street 2's), so a few functions here take other arguments, and some (PATH_branchto,
// PATH_numevents, ...) are not in their tables.

// What PATH_status fills in. Official name (PATH_status__FiP10PATHSTATUS); this older version's block is 0x2C bytes,
// not the later 0x38, so the fields are by offset.
struct PATHSTATUS {
    /* 0x00 */ int Unknown00;          // the node
    /* 0x04 */ int Unknown04;
    /* 0x08 */ int Unknown08;          // the part
    /* 0x0C */ unsigned int Unknown0C; // the position
    /* 0x10 */ unsigned int Unknown10;
    /* 0x14 */ unsigned int Unknown14;
    /* 0x18 */ unsigned int Unknown18; // the length
    /* 0x1C */ unsigned int Unknown1C;
    /* 0x20 */ unsigned int Unknown20;
    /* 0x24 */ int Unknown24;
    /* 0x28 */ int Unknown28;
};

enum PATHTRACKPLAYSTATUS {
    PATHTRACK_INVALID = 0,
    PATHTRACK_STOPPED = 1,
    PATHTRACK_QUEUEING = 2,
    PATHTRACK_PAUSED = 3,
    PATHTRACK_READYFORNEXT = 4,
    PATHTRACK_PLAYING = 5,
    PATHTRACK_FADING = 6,
    PATHTRACK_MAXVALUE = 7
};

enum PATHEVENTRESULT {
    PATHEVENT_PENDING = 0,
    PATHEVENT_EXPIRED = 1,
    PATHEVENT_PURGED = 2,
    PATHEVENT_FINISHED = 3
};

// pathaction
int PATH_trackstatus(unsigned int trackhandle);
// pathcontrol
int PATH_control(int tracks, unsigned int controller);
int PATH_branchto(int tracks, int node);
void PATH_pause(int tracks, unsigned char pause);
int PATH_status(int trackhandle, PATHSTATUS* psps);
void PATH_stop(int tracks);
int PATH_latency(int tracks, int latency);
// pathevent
int PATH_event(int tracks, unsigned int eventID);
void PATH_clearallevents(int projects);
int PATH_numevents(unsigned int trackhandle);
// pathinit
int PATH_addmapfile(char* pmap);
int PATH_createstream(int trackhandle, char* path, int latency, void* opts, int requests, int maxchunks, char* mem,
                      int size);
int PATH_destroy(int trackhandle);
int PATH_bytesperms(int trackhandle, int multiplier);
int PATH_loadsubbank(int trackhandle, int index, int handle);
int PATH_getdebugchannels(void);
int PATH_shutdown(void);
void PATH_setcallbacks(int songprogress, int eventrelease);
int PATH_getplayer(int trackhandle);
int PATH_streammemsize(int count, int unknown);
void PATH_setstreamparms(int trackhandle, int first, int second);
int PATH_unloadsubbank(int trackhandle, int index);
void PATH_setprojectparms(unsigned int projects, int first, int second);
void* PATH_version(void);
// pathserv
int PATH_numtracks(unsigned int tracks);
// pathvol
void PATH_volume(int tracks, signed char scale);
void PATH_fade(int tracks, int volume, int milliseconds);
void PATH_sfxfade(int tracks, int target, int milliseconds);
void PATH_setfadetime(unsigned int tracks, int value);
void PATH_setfadetype(unsigned int tracks, int value);

// The game's side (src/_Unknown/func_002AE*: the platform glue that NFL Street 2 has as pathsnd/pathreal5).
unsigned int PATH_milliseconds(void);

#endif // PATH_H
