#ifndef PATHI_H
#define PATHI_H

// EA PathFinder internals shared by the src/lib/path files: the PATHI_ functions, the library's globals and the
// game glue it calls. Mangled names from GoldenEye: Rogue Agent's / Medal of Honor: European Assault's symbol
// tables where our arguments match (PATHI_serviceaction__FP9PATHEVENTP10PATHACTION, PATHI_volume__FP9PATHTRACKSc,
// ...). Each file defines the structs below with the fields it uses.

#include "path.h"

struct PATHTRACK;      // official: one track (voice) of a project, 0x110 bytes here
struct PATHEVENT;      // official: an event (header + actions)
struct PATHACTION;     // official: one action of an event
struct PATHBEATINFO;   // official
struct PATHFINDNODE;   // official
struct PATHFINDBRANCH; // official
struct PATHPROJECT;    // descriptive (NFL Street 2's PathProject_t): one project's state, 0x928 bytes here
struct SNDPLAYOPTS;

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

// The game glue (src/_Unknown/func_002AE*), C++ like the library.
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
int func_002AEAA8(int index, int sound);
int func_002AEC28(int index);
void func_00411310(int unknown) __attribute__((noreturn));
#ifdef __cplusplus
}
#endif

#endif // PATHI_H
