#ifndef SND_H
#define SND_H

// EA's PS2 sound library: the SND* family and the unnamed C functions in its address range (0x003B0000-0x003E5FFF).
// One declaration per function, with the signature every call site agrees on; game headers include this instead of
// declaring their own.

// The library's per-voice play options (names from the PSP debug info). Size 0x18.
struct SNDPLAYOPTS {
    /* 0x00 */ signed char vol;
    /* 0x01 */ signed char bend;
    /* 0x02 */ signed char keynum;
    /* 0x03 */ signed char velocity;
    /* 0x04 */ signed char drylevel;
    /* 0x05 */ signed char fxlevel0;
    /* 0x06 */ char pad[2];
    /* 0x08 */ unsigned short azimuth;
    /* 0x0A */ short elevation;
    /* 0x0C */ unsigned short pitchmult;
    /* 0x0E */ unsigned short timemult;
    /* 0x10 */ unsigned short tempomult;
    /* 0x12 */ unsigned short pad2;
    /* 0x14 */ unsigned short lowpasscutoff;
    /* 0x16 */ unsigned short highpasscutoff;
};

// A stream request's state (PSP layout). Size 0x10.
struct SNDREQUESTSTATUS {
    /* 0x0 */ int state;
    /* 0x4 */ int currenttime;
    /* 0x8 */ int timetoend;
    /* 0xC */ int timebuffered;
};

// A stream's status, filled by SNDSTRM_status (PSP type and field names; 0xC there). Size 0x10.
struct SNDSTREAMSTATUS {
    /* 0x0 */ int outstandingrequests; // zero while there is no current request
    /* 0x4 */ int currentrequest;
    /* 0x8 */ int timebuffered;
    /* 0xC */ int Unknown0C; // not in the PSP build
};

// What SNDBANK_patchinfo fills in after the format (unnamed); only the sample count is used. Size 0x20.
struct SNDPATCHINFO {
    int Samples;
    int Unknown04[7];
};

// Sample format, attributes, description and packet (PSP types and field names).
struct SNDSAMPLEFORMAT {
    /* 0x0 */ unsigned short samplerate;
    /* 0x2 */ unsigned char channels;
    /* 0x3 */ unsigned char samplerep; // the codec
};

struct SNDSAMPLEATTR {
    /* 0x00 */ short detune;
    /* 0x02 */ signed char priority;
    /* 0x03 */ signed char vol;
    /* 0x04 */ signed char pan;
    /* 0x05 */ signed char fxlevel0;
    /* 0x06 */ signed char bendrange;
    /* 0x07 */ unsigned char platformver;
    /* 0x08 */ unsigned short rendermode;
    /* 0x0A */ char padchar[2];
    /* 0x0C */ unsigned short azimuth[6];
    /* 0x18 */ void* ptsdata[6];
    /* 0x30 */ int tsdatasize[6];
    /* 0x48 */ void* puserdata[4];
    /* 0x58 */ int userdatasize[4];
};

struct SNDSAMPLEDESC {
    /* 0x0 */ unsigned int totalframes;
    /* 0x4 */ void* psamples[6];
};

struct SNDPACKET {
    /* 0x00 */ SNDSAMPLEFORMAT ssf;
    /* 0x04 */ unsigned int numframes : 31;
    /* 0x04 */ unsigned int continuation : 1;
    /* 0x08 */ int sizeofsamples;
    /* 0x0C */ void* psamples[6];
};

// The sound library's doubly linked lists (PSP names). Mangled in the PSP map.
struct SNDLINKNODE {
    /* 0x0 */ SNDLINKNODE* pnext;
    /* 0x4 */ SNDLINKNODE* pprev;
};
struct SNDLINKLIST {
    /* 0x0 */ SNDLINKNODE* phead;
    /* 0x4 */ SNDLINKNODE* ptail;
    /* 0x8 */ int items;
};

// A custom filter's descriptor (PSP type and field names; the PS2's priority is a short). MIX_filteradd builds a
// filter node from it; a stream keeps one, which SNDSTRMI_startstream adds when its filter function is set.
#ifndef SFILTERFN_DEFINED
#define SFILTERFN_DEFINED
typedef int (*SFILTERFN)(void* pstate, int frames, void* psrc, void* pdst, int requester);
typedef void (*SFILTERRESTOREFN)(void* pstate);
#endif
struct SNDFILTERDEF {
    /* 0x00 */ int id;        // passed to filterinit
    /* 0x04 */ int statesize; // the size of the filter state
    /* 0x08 */ unsigned short priority;
    /* 0x0A */ short pad;
    /* 0x0C */ int (*filterinit)(void* state, int id, int channel);
    /* 0x10 */ SFILTERFN filter;
    /* 0x14 */ SFILTERRESTOREFN filterrestore;
};

// A stream (PSP type and field names; the PS2 has no pFxVolume and ends at parsingrequest).
struct SNDSTREAMCHANNEL {
    // The voice handle and the fields after it are volatile: a read of one can't go into a delay slot and nothing
    // after it can be moved above it, which is what gives the stream setters their `beql v0, zero` / `li v0, -8`
    // bad-handle test. The realcore stream handle is not (as in DevvyDont's decomp): SNDSTRM_destroy loads it late.
    /* 0x00 */ int streamhandle; // the realcore stream handle (SNDSTRM_setgreedylevel passes it to STREAM_setgreedylevel)
    /* 0x04 */ volatile int shandle; // the voice handle SNDpitchmult takes
    /* 0x08 */ volatile int packetinstancehandle; // the packet player handle (SNDSTRM_destroy passes it to SNDPKTPLAY_destroy)
    /* 0x0C */ volatile int lastsndrequesthandle; // the request counter SNDSTRMI_queue builds request handles from
    /* 0x10 */ volatile signed char state; // 1 once the packet player runs; 2 when it must restart with a new format
    /* 0x11 */ volatile char fromtap; // nonzero when SNDSTRM_destroy leaves the realcore stream alone
    /* 0x12 */ unsigned char useOldAzimuthBehaviour; // PSP name
    /* 0x13 */ char pad[1];
    /* 0x14 */ SNDSAMPLEFORMAT cursf; // the format of the playing request
    /* 0x18 */ SNDSAMPLEFORMAT newsf; // the format of the queued requests
    /* 0x1C */ SNDSAMPLEATTR cursa;   // the playing request's attributes
    /* 0x84 */ SNDSAMPLEATTR newsa;   // the queued requests' attributes
    /* 0xEC */ SNDPLAYOPTS po;     // the play options; SNDSTRM_vol, _drylevel, _fxlevel, _setazimuth, _pitchmult,
                                   // _timemult and _lowpass set its fields
    // (The PSP has pFxVolume here; from filter on, each PSP offset is 4 more.)
    /* 0x104 */ SNDFILTERDEF filter[1];
    /* 0x11C */ SNDLINKLIST allocatedrequests; // the queued requests
    /* 0x128 */ SNDLINKLIST freerequests;
    /* 0x134 */ struct SNDSTREAMREQUEST* volatile parsingrequest; // SNDSTRMI_removerequest clears it with its request
};

// A queued stream request (PSP type and field names); a stream's requests form a list.
struct SNDSTREAMREQUEST {
    // Volatile like the fields below: SNDSTRMI_parseheader's read of node.pnext stays out of a delay slot.
    /* 0x0 */ volatile SNDLINKNODE node;
    /* 0x8 */ int streamrequestid; // the realcore stream request
    /* 0xC */ volatile int sndrequesthandle;
    /* 0x10 */ volatile unsigned int avgdatarate; // the data rate
    /* 0x14 */ volatile unsigned int currentframe; // samples played
    /* 0x18 */ volatile unsigned int totalframes; // samples in the request
    /* 0x1C */ volatile unsigned int outstandingframes; // samples buffered
    /* 0x20 */ volatile int holdtime; // the milliseconds to buffer before it plays; negative holds it (SNDSTRM_modifyhold sets it)
    /* 0x24 */ unsigned char continuation; // zero until the request has started
    /* 0x25 */ unsigned char isgeneric; // set by SNDI_patchtohdr; nonzero: the data's words are byte-swapped
    /* 0x26 */ char pad[2];
};

#include "sndsysopts.h"
#include "sndfilter.h"
#include "sifrpc.h"

#ifdef __cplusplus
extern "C" {
#endif

// Bank helpers (names unknown on the PS2; the PSP build's names and signatures differ, see SNDbankremove).
int SNDBANKI_valid(int bank);                   // 0 for a usable bank, -8 when it is not loaded, -18 while it is locked
int SNDPLATFORM_memfree(int type, void* mem);       // frees sound memory; 0, or -8 for an unknown SPU address
// Refreshes one music slot of the sound server and gives its elapsed and remaining time; -1 for an empty slot, -2
// for one with no stream, else 0 (devvy: pathxSND_refreshPlayer; sound/soundsys, called by the path
// library PATHI_beatinfo).
int pathxSND_getposition(int index, int* elapsed, int* remaining);
// Plays a bank patch or queues a file section on a sound server slot (devvy: pathxSND_play; sound/soundsys,
// called by the path library PATHI_queuenode).
int pathxSND_play(int index, int priority, const char* fileName, unsigned int key, int length, signed char volume,
                  int patchOffset, int purge);
// Sets a sound server slot's volume (devvy: pathxSND_setVolume; sound/soundsys).
int pathxSND_setvolume(int index, int volume);

// The library's 64-bit helpers (names unknown): a 32x32-bit product as two words, and that divided by a 32-bit value.
struct tSndU64 {
    unsigned int lo;
    unsigned int hi;
};
tSndU64 iSNDmulu64(unsigned int a, unsigned int b);
unsigned int iSNDdivu64(tSndU64 value, unsigned int divisor);

// Called by cMidiSys's constructor and destructor; they return 0.
int SNDmidiinit();
int SNDmidirestore();
int SNDmidistopall(); // SNDseqstop on every sequence slot; returns 0
int SNDrelease(int handle); // starts a bank sound's release envelope (MIDI note off); returns its voice
int SND_attrsetdef(SNDSAMPLEATTR* attr); // fills in the attribute defaults (PSP library/cmn/sattrdef.c); returns 0

// Memory (the heap the library loads sound banks into; names unknown)
void SNDSYS_linkdtsencoder();
int SNDMEMI_percentused(); // SNDMEMI_restore returns it
int SNDSYS_vectortoreal(); // hooks the library up to realcore: abort message, system task and exit handler
int SNDSYS_inited(void);     // nonzero once SNDSYSI_init has run
void SNDSYS_service();      // runs the server clients
int SNDSYS_restore();       // -14 when not inited, else what SNDMEMI_restore returns
void SNDstopall();
int SNDI_fxrestore(int mask, int unknown, int value, int a, int b); // SNDSYS_restore calls it with (0, 0, 0, -1, -1)
int SNDmemlimits(int low, int high);  // limits where loads may go; (-1, top) is everything below top; 0, or -8
int SNDmemlargest(int* base);          // returns the memory's size and stores its base address

// System
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
int SNDPROFILE_outputlatency(); // the output latency in ms
// A server client; declared here so the C-linkage type is shared by the declarations and definitions.
typedef void (*SNDSERVERCLIENT)();
void SNDSYS_add100hzclient(SNDSERVERCLIENT callback);
void SNDSYS_remove100hzclient(SNDSERVERCLIENT callback);
// Adds a callback for user data chunks in streams (PSP name).
struct SNDUSERDATACBINFO;
void SNDSYS_adduserdataclient(void (*callback)(struct SNDUSERDATACBINFO* info));
// Removes a callback that SNDSYS_adduserdataclient added (PSP name).
void SNDSYS_removeuserdataclient(void (*callback)(struct SNDUSERDATACBINFO* info));

// Speech events
// Packs an event header into one word.
int SPCH_MakeEventSpec(int type, int unknown, int id);
// The speech library's event handler; numArgs word arguments follow.
extern void (*gSPCH_AddEvent)(int header, int numArgs, ...);

// Banks and voices
int SNDbankadd(int* pHandle, void* pData);
// SNDbankadd's helpers (unnamed; the PSP's SNDbankadd differs). SNDBANKI_alloc returns the first free banklist
// entry, or -9 (the PSP's SNDBANKI_alloc does the same). SNDPLATFORM_memalloc allocates size bytes of IOP memory
// (type 0x100) or SPU memory (type 8). SNDPLATFORM_download starts a transfer of size bytes from src to dst and returns
// its id; SNDPLATFORM_downloadcomplete returns nonzero once it is done. SNDBANKI_asyncresolvepatch (C++, below) sets
// up one of the bank's patches.
char* SNDPLATFORM_memalloc(int type, int size);
int SNDPLATFORM_download(int type, void* src, void* dst, int size);
int SNDPLATFORM_downloadcomplete(int id);
struct SNDIPATCHHEADER;
int SNDPLATFORM_asyncresolvetimbre(struct SNDIPATCHHEADER* timbre, char* mem, int* state); // resolves a timbre's samples
// For a bank SNDbankadd returns 7 for: the size of the part to keep (PSP name; the PSP adds a second field of
// the bank record to it), and copying that part to dest.
int SNDbankheadersize(int bankHandle);
int SNDbankheadercopy(void* dest, int bankHandle);
int SNDbankremove(int handle);
int SNDplaysetdef(SNDPLAYOPTS* opts); // fills opts with the defaults; returns 0
int SNDover(int handle);
int SNDPKTPLAY_overhead(int channels);
// Sets a packet-player channel up in mem (PSP name; parameter names from the SNDPACKETCHAN fields they fill).
// Returns the channel, -9 when none is free or -6 when the platform can't create one.
int SNDPKTPLAY_create(void* preleasefunc, void* pframesfunc, void* pclientdata, void* mem, int memsize);
int SNDPKTPLAY_stop(int chan); // stops a packet-player channel and frees its buffers; returns 0
// Unnamed packet-player queries (the PS2's SND 8 has more of them than the PSP's): a channel's total plus
// outstanding frames, and its outstanding frames.
int SNDPKTPLAY_framesoutstanding(int chan);
int SNDPKTPLAY_hardwareframesoutstanding(int chan);
int SNDPKTPLAY_purge(int chan, int a, int b); // SNDPKTPLAY_stop calls it with (chan, 0, 0x7FFFFFFF)
int SNDPKTPLAY_submit(int chan, struct SNDPACKET* packet); // returns the packet handle, or -13 when full
int SNDPKTPLAY_submitspace(int chan);
int SNDSTRM_overheadtap(int taps, int channels);
int SNDSTRM_overhead(int taps, int channels);
int SND3dpos(int handle, int azimuth, int elevation); // returns the voice, or negative once the sound has finished
// Fades a playing sound to a volume over fadeTime server ticks (at least 1); returns the voice, or negative once
// the sound has finished.
int SNDautovol(int handle, int fadeTime, int volume);
// Sets a playing sound's volume; returns the voice, 0 if the volume was already set, or negative once the
// sound has finished.
int SNDvol(int handle, int volume);
int SNDpitchmult(int handle, int pitch); // returns the voice, 0 if the pitch is unchanged, or negative if it isn't playing
int SNDstop(int handle); // stops a bank sound; returns its voice, or negative if it isn't playing
// Start a bank sound and a MIDI sequence with the given options; each returns a handle.
int SNDBANK_play(int bank, int patch, SNDPLAYOPTS* opts);
// Reads a bank patch's sample format and details (no known name for the last two).
int SNDBANK_patchinfo(int bank, int patch, SNDSAMPLEFORMAT* format, void* buffer, SNDPATCHINFO* info);
int SNDMIDI_play(SNDPLAYOPTS* opts, int bank, int patch, int unknown);
int SNDmastervol(int volume); // sets the master volume (0 to 127); returns 0

// MIDI sequences
int SNDseqstatus(int handle);
int SNDseqpause(int handle); // pauses a playing sequence and stops its notes; returns its status, or a negative error
int SNDseqresume(int handle); // resumes a paused sequence; returns its status, or a negative error
int SNDseqvol(int handle, int volume); // 0, -1 if it is not playing, or the bad handle error
int SNDseqautovol(int handle, int fadeTime, int volume); // 0, or the negative error for a bad handle
int SNDMIDI_azimuth(int handle, int azimuth); // 0, or -1 when the sequence isn't playing
int SNDMIDI_pitchmult(int handle, int pitch); // 0, or -1 when the sequence isn't playing
int SNDseqstop(int handle); // stops a MIDI sequence and its notes; 0 on success, negative if it isn't playing

// Streams
int SNDSTRM_requeststatus(int handle, SNDREQUESTSTATUS* status);
int SNDSTRM_pitchmult(int handle, int pitch); // 0, or -8 for a bad handle
int SNDSTRM_setazimuth(int handle, int azimuth, int elevation); // 0, or -8 for a bad handle
int SNDSTRM_purge(int handle); // 0, or -8 for a bad handle
int SNDSTRM_overhead(int requests, int priority);
// Creates a stream in buffer; returns its handle.
int SNDSTRM_create(SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size);
int SNDSTRM_destroy(int handle);                                             // destroys a stream
int SNDSTRM_createtap(int tap, SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size); // creates a tap stream
int SNDSTRM_queuerequestid(int handle, int priority, int id);                  // queues a request by its id
// SNDSTRM_create is this with the last two arguments 0 (their meaning is unknown).
int SNDSTRMI_create(SNDPLAYOPTS* opts, int requests, int priority, void* buffer, int size, int arg5, int arg6);
int SNDSTRMI_numcreated();                        // how many streams are in the table
int SNDSTRMI_destroyall();                        // destroys every stream; 0
void SNDSTRMI_removerequest(int request);         // moves a request to its stream's free list
void SNDSTRMI_releasecallback(void* frames);      // the packet player's release function
void SNDSTRMI_service();                          // the streams' server client
// The packet player's frames function; clientdata is the stream.
void SNDSTRMI_framescallback(int channel, unsigned int frames, void* clientdata);
int SNDSTRMI_isheld(SNDSTREAMCHANNEL* stream);   // whether the stream waits for more data
int SNDSTRMI_calcdatarate(SNDSAMPLEFORMAT* format); // the data rate of a format
void SNDSTRMI_startstream(SNDSTREAMCHANNEL* stream); // starts the stream's packet player
// Handles a stream chunk: 1, or 0 for a header chunk.
int SNDSTRMI_parsechunk(int handle, void* chunk);
void SNDSTRMI_parsedata(SNDSTREAMCHANNEL* stream, void* chunk);
int SNDSTRMI_parseheader(int handle, void* chunk); // 0
int SNDCTRL_filteradd(int handle, SNDFILTERDEF* entry); // adds a filter to each of the voice's keys; returns the voice
int SNDCTRL_filterremove(int handle, int id); // removes a filter from each of the voice's keys; returns the voice
// The driver calls behind them (src/_UnknownLib, plain names until the snddrv split).
int SNDPLATFORM_filteradd(int key, SNDFILTERDEF* entry);
void SNDI_memcpy(void* dest, const void* source, int size); // copies (hand-written asm at 0x3C51E8; FIFA 2005 map smemcpy.o, MOH Frontline callers)
int SNDPLATFORM_filterremove(int key, int id);
void SNDPLATFORM_setdrylevel(int key);
int SNDPKTPLAY_destroy(int channel);
// Starts a packet player and returns its voice handle (the argument types aren't confirmed).
int SNDPKTPLAY_start(int channel, void* format, void* attributes, void* opts);
int SNDSTRMI_queue(int handle, int priority, const char* name, int offset, int flags); // queues a file (SNDSTRM_queuefile passes flags 0)
int SNDSTRM_queuefile(int handle, int priority, const char* name, int offset); // queues a file
int SNDSTRM_queuemem(int handle, int priority, const char* mem, int offset); // queues from memory
int SNDSTRM_status(int handle, SNDSTREAMSTATUS* status);
int SNDSTRM_modifyhold(int request, int arg);
// Stream setters (names unknown): each returns 0, or -8 for a bad handle.
int SNDSTRM_vol(int handle, int volume);               // volume
int SNDSTRM_autovol(int handle, int fadeTime, int volume); // volume fade
int SNDSTRM_getprogvol(int handle);                           // the stream's volume
int SNDSTRM_drylevel(int handle, int value);
int SNDSTRM_fxlevel(int handle, int index, int value);
int SNDSTRM_setgreedylevel(int handle, int value);
// The voice calls behind them (names unknown); each returns the voice, negative when the handle is not playing.
int SNDCTRL_getprogvol(int handle); // the voice's volume
int SNDCTRL_drylevel(int handle, int value);
int SNDCTRL_timemult(int handle, int value);
int SNDfxlevel(int handle, int index, int value);
// Sets the level of the effect buses the flags select (all if none) and reapplies every channel's send; returns 0.
int SNDI_fxbuslevel(int flags, int level);
int SNDDRV_resetfx(int index, int rendermode);
void SNDDRV_setcliplevel(int key, int value);  // plain on main until the snddrv split (opus-hard-2)
void SNDPLATFORM_highpass(int key, int value); // likewise // the driver calls behind seffect (plain until the snddrv split)
int SNDtimeremaining(int handle);
int SNDCTRL_lowpass(int handle, int value);
int SNDbankinuse(int handle); // 1 while a bank sound is playing
int SNDSTRM_lowpass(int handle, int value);
int SNDSTRM_timemult(int handle, int value);

// What SNDSYSI_init calls (the PSP SNDSYSI_init calls SNDMEMI_init, SNDI_randomseed, SNDI_mutexalloc,
// SNDMEMI_allocd, SNDPLATFORM_init, SNDPLATFORM_restore, SNDI_mutexfree and SNDI_spkrconfig in the same places).
extern signed char sndlibauthor[]; // SNDSYSI_init sets its first byte to 0x53 (not gp-addressed)
void MIX_stop(int voice);
// EA speech library (SPCH). Names from other EA games' symbols: see docs/notes/speech_hdr.md.
void SPCH_FreeBank(int bankHandle);
int SPCH_Choose(int inChannel);
int SPCH_Play(int inChannel);
int SPCH_AddBank(void* bankHdr); // takes a loaded .hdr file; returns the bank handle, or -1
void SPCH_AddEventDB(void* dataFile, int channel);
// The library's external hooks (name and fields from NFS Most Wanted's DWARF).
struct SPCHType_ExtVecs {
    /* 0x00 */ void (*spchAbortMessage)(const char*, ...);
    /* 0x04 */ int (*spchPrint)(const char*, ...);
    /* 0x08 */ int (*spchGetTick)();
};
SPCHType_ExtVecs* SPCH_GetExtVecs(void);
int SPCH_GetSampleDataRate(int sampleRate, int sampleBits, int type);
void SPCH_Deinit(void);
void SPCH_Init(int (*sampleRequest)(int), int gameSeed, int sampleDataRate);
int SPCH_GetBankPtrMemSize(int numBanks);
void SPCH_InitBankMem(int numBanks, void* bankMem);
void MIX_setpitch(int voice, int pitch); // SNDPLATFORM_setpitch's path for voices that are neither kind it writes directly
void MIX_setlowpass(int voice, float ratio); // SNDPLATFORM_lowpass's per-voice call; ratio is cutoff / half the output rate
void MIX_settimemult(int voice, int timemult); // SNDPLATFORM_timemult's per-voice call

// The PS2 platform's unnamed helpers (what SNDPLATFORM_init calls and installs).
void SNDDRV_strcat(char* dest, const char* text); // appends text to dest
void SNDDRV_initpacketbuffer(int rate);                      // lays out the IOP command buffer for an output rate
void SNDDRV_initfx(int bus);
void SNDDRV_setfxpair(int a, int b);
// The software mixer's public API (plain names in the PSP map).
void MIX_create(struct MIXCONFIG* params);
void MIX_destroy(void);
void MIX_reset(void);
void MIX_setresamplequality(int quality);
void MIX_playinit(int voice, int samplerep, int playtype, void* psample, void* ploopstart, void* ptsdata, int numchan,
                  int totalframes, int sustainstart, int sustainend, void* pcoeftable, void* ploopstate, int platformver,
                  int requester);
void MIX_play(int voice);
void MIX_audioslice(float** poutput, int frames);
void MIX_audio(void** poutputpassed, int frames);
void MIXI_interpolatemix(float* psrc, float* pdst, float gain, float gaintarget);
void MIXI_initunpack16(void);
void MIXI_initunpackxa(void);
void MIXI_initunpackmt(void);
void SNDMIX_setmasterlowpass(float leakage);
void SNDMIX_setdrygain(int voice, int channel, float gain);
void SNDMIX_setwetgain(int voice, int bus, float gain); // FIFA 2005 and PSP name
// Links a node into a filter chain by its priority.
void SFILTER_add(SFILTERNODE** phead, SFILTERNODE* psfn);
void SFILTER_remove(SFILTERNODE** phead, SFILTERNODE* psfn);
// Converts 16-bit samples to floats (VU0 code; no PSP counterpart, and its unit is still C).
// Copies size bytes (hand-written assembly, so C linkage; name from FIFA 2005 smemcpy.o).
void SNDI_memcpy(void* dest, const void* source, int size);
// The C filter files (snd/mix/sfir, sfir8, sfhpffir8, sfilter); the software effect (snd/mix/sfxrevc) and its
// plain-named functions (FIFA 2005 sfxrevc.o, MOH: MIX_getwetbuffer, SNDMIXI_modlapifxadd, MIX_initreverb/restorereverb).
void SNDI_fir8(void* filter, int count, void* src, void* dst);
void SNDI_fir8init(void* filter);
void calcFIRCoeffs(void* filter, int type);
void SFILTER_createHPFFIR8(void* effect);
void SFILTER_modifyHPFFIR8(void* effect, int* values);
int SFILTER_connect(void* source, void* target, int output, int input);
// The software effect's mixer calls (plain in the PSP map, like MIX_createFxglobals in sfxrevc.c.obj).
struct CLIPSTATE;
void SFILTER_clipsetlevel(struct CLIPSTATE* state, int value); // PS2-only (no FIFA/MOH/PSP entry); MIX_setclip calls it
void SFILTER_clipinit(struct CLIPSTATE* obj);
void MIX_setfxdest(int value);   // PS2-only; SNDDRV_initpacketbuffer and SNDPLATFORM_restore call it
void* MIX_getwetbuffer(void);
void MIX_initreverb(int outputRate, unsigned char* data);
void MIX_restorereverb(void);
void SNDMIXI_modlapifxadd(int frames);
void SNDMIXI_sendfxtoiop(int n); // PS2-only; SNDDRV_setupiopfx installs it
void MIX_setclip(int voice, int level); // PS2-only (snd/mix/smixclip)
void MIX_filteradd(int voice, int channel, struct SNDFILTERDEF* desc); // MOH: plain
void MIX_filterremove(int voice, int order); // SNDPLATFORM_filterremove calls it
int SFILTER_destroy(SFILTERNODE* node); // snd/mix/sfilter.c (PSP DWARF names, inlined there)
void SFILTER_cleanup(SFILTERNODE* node);
int SFILTER_disconnect(SFILTERNODE* source, SFILTERNODE* target, int output, int input);
void SNDDRV_iopcall(int function, void* data, int size); // an RPC call to snddrv
void SNDDRV_freegroupvoice(void* voice); // frees a mixer voice, given as its index (the mixer's voice-done callback)
void SNDDRV_sifcmdhandler(void* packet, void* data); // the SIF command handler
void SNDDRV_thread(void* arg);                // the sound thread
int SNDDRV_enableinterrupts(int cause);                 // the VBlank handler
// The rest of the PS2 driver's C functions (names from the PS2 build or descriptive; see snd/ps2/snddrv.cpp).
void SNDDRV_vu0setmacflags(int flags);
void SNDDRV_vu0save(void* buf);
void SNDDRV_vu0restore(void* buf);
void SNDDRV_sprsave(void);
void SNDDRV_sprrestore(void);
void SNDDRV_freeendedvoices(void);
void SNDDRV_setcliplevel(int key, int level);
void SNDPLATFORM_highpass(int key, int cutoff);
void SNDDRV_setupiopfx(int type);
void SNDDRV_reverbmode(unsigned int setting);
int SNDDRV_resetfx(int unused, int rendermode);
void SNDDRV_azimuthgains(unsigned int angle, float* out);
void SNDDRV_mirrorgains(int angle, float* x, float* y, int dx, int dy);
void SNDDRV_sendblock(void* data, void* addr, int size, int fromInterrupt);
void SNDDRV_startnexttransfer(int fromInterrupt);
void SNDDRV_kicktransfers(int fromInterrupt);
int SNDDRV_queuetransfer(int type, int src, int dst, int size, int priority);
int SNDDRV_queuedownload(int type, int src, int dst, int size, int priority);
int SNDDRV_waittransfer(int id);
void SNDDRV_transferdone(int id);
void SNDDRV_dmatospr(int src, int spr, int count, int flags);
void SNDDRV_dmafromspr(int dst, int spr, int count, int flags);
void SNDDRV_clipsegment(int* start, int* count);
int SNDDRV_memlargest(int* out);
int SNDPLATFORM_outputlatency(void);
// Software mixer functions the driver calls.
void MIX_sethighpass(int voice, int cutoff);
int MIX_getframe(int voice);
// The snddrv init command SNDPLATFORM_init sends (names unknown). Size 0x14.
struct SNDDRVINITCMD {
    // Descriptive names: the set-up values are named after the SNDSYSSET fields they are copied from.
    /* 0x00 */ int version; // descriptive: 0x80303, the library version (8.3.3)
    /* 0x04 */ void* iopdata; // descriptive: SndDrvPs2.UnknownA40
    /* 0x08 */ int Unknown08;
    /* 0x0C */ unsigned short outputrate;
    /* 0x0E */ unsigned short outputrateiopcpu;
    /* 0x10 */ unsigned char outputchannels;
    /* 0x11 */ unsigned char outputlfe;
    /* 0x12 */ unsigned char voicesiopcpu;
    /* 0x13 */ unsigned char routespufxtoiopcpu; // with 4 or more channels, else 0
};
extern struct SNDDRVINITCMD snddrvinitcmd; // descriptive name
// The DTS encoder hooks: the state and work sizes for a mode (2 for 5 channels, else 1) and quality, and the
// state's set-up.
extern int (*snddtsgetsizes)(int mode, int quality, int* stateSize, int* workSize);
extern int (*snddtsinit)(int mode, int quality, char* state);
extern int (*snddtsencode)(int* data, int output, char* work); // encodes one frame
// The DTS encoder's LFE scale factor indices (snd/ps2/snddrv defines it; dtsencoder.c declares it too, as it can't
// include this header).
extern signed char snddtslfescale[4];
extern int snddrvbound;          // set once SNDPLATFORM_init has loaded the IOP modules and bound the RPC
extern int snddrvthread;          // the sound thread
extern unsigned int D_00515D24; // fast RAM in use elsewhere (SNDPLATFORM_init keeps the rest)
extern struct SemaParam snddrvsemaparam;  // the sound thread semaphore's parameters (descriptive name)
extern struct ThreadParam snddrvthreadparam; // the sound thread's parameters (descriptive name)
extern char snddrvthreadstack[];       // descriptive name: the sound thread's stack (0x6000 bytes)
extern char snddrvsifcmdbuffer[];       // descriptive name: the SIF command handler table
extern char snddrvsifcmddata[];       // descriptive name: the data passed to SNDDRV_sifcmdhandler

// Sound files
// Looks an entry up by name, or by number when name is null, and gives its offset in the file.

#ifdef __cplusplus
}
#endif

// A queued packet (PSP type and field names). Size 0x20.
struct SNDPACKETENTRY {
    /* 0x00 */ int handle;
    /* 0x04 */ int numframes : 31;
    /* 0x04 */ int continuation : 1;
    /* 0x08 */ void* psamples[6];
};

// A packet-player channel (PSP type and field names, at the PS2 offsets: the PS2 has no
// outstandingplatformframes).
struct SNDPACKETCHAN {
    /* 0x00 */ volatile int shandle; // the bank sound playing the channel
    /* 0x04 */ volatile int lastpackethandle;
    /* 0x08 */ volatile unsigned int masterReleasePacket;
    /* 0x0C */ volatile unsigned int masterCurrentPacket;
    /* 0x10 */ volatile unsigned int numPacketsProcessed[6];
    /* 0x28 */ volatile short playpacket[6];
    /* 0x34 */ volatile short outstandingpackets[6];
    /* 0x40 */ volatile short maxpackets;
    /* 0x42 */ volatile signed char masterpacketchan;
    /* 0x43 */ char pad;
    /* 0x44 */ volatile short releasepacket;
    /* 0x46 */ volatile short submitpacket;
    /* 0x48 */ volatile unsigned int totalframes;
    /* 0x4C */ volatile unsigned int outstandingframes;
    /* 0x50 */ void* pplatformmem;
    /* 0x54 */ void (*preleasefunc)(void* data, void* clientdata);
    /* 0x58 */ void (*pframesfunc)(int chan, int frames, void* clientdata);
    /* 0x5C */ void* pclientdata;
    /* 0x60 */ SNDSAMPLEFORMAT sampleformat;
    /* 0x64 */ void* ptsdata[6]; // SNDPKTPLAY_stop frees these (SNDMEMI_free)
    /* 0x7C */ SNDPACKETENTRY pe[1];
};

// A callback the packet players queue for SNDPKTPLAYI_flushcallbackdata (PSP type and field names; the union's
// member names are not in the DWARF). Size 0x8.
struct SNDIPACKETCALLBACK {
    /* 0x0 */ unsigned short type; // 0: frames freed; 1: a packet released
    /* 0x2 */ unsigned short chan;
    /* 0x4 */ union {
        int frames;
        void* data;
    } u;
};

// The packet players' state (PSP type, field names and global name).
struct SNDPACKETSTATE {
    /* 0x000 */ int callbackindex;
    /* 0x004 */ SNDIPACKETCALLBACK spcb[96];
    /* 0x304 */ SNDPACKETCHAN* ppc[32];
};
extern SNDPACKETSTATE sndpps;

// The effect send buffer, and the count of slices since it last had input.
typedef struct {
    /* 0x0000 */ float Samples[0x600];
    /* 0x1800 */ int Idle;
} tFxSend;

int SNDPKTPLAYI_overhead(int maxpackets);
// Bank sound voices (PSP names and signatures; C++-mangled on the PS2 too).
int SNDVOICEI_get(int handle); // the voice playing a handle, negative once the sound has finished (SNDover)
int iSNDpatchkey(int chan, int* psetchan); // steps key through the voice's keys; 0 when there are no more
int SNDPLATFORM_stop(int voice); // keys a channel's voices off; returns 0
int SNDPLATFORM_outputcaps(); // the output capabilities; SNDSYS_getopts keeps and returns them
int SNDPLATFORM_init(); // starts the PS2 sound platform; 0, or -1 when an IOP module or the RPC bind fails
int SNDPLATFORM_outputset(); // applies sso.set's output settings (SNDSYS_setopts calls it)
void iSNDcalcpitch(int key);
int iSNDdetunetolinear(int detune); // a detune in cents as a linear pitch (0x1000 = unchanged)
// The fractional semitone steps iSNDdetunetolinear scales by (256 entries for 0 to +1200 cents, then 256 for
// -1200 to 0; each is the pitch ratio minus one, in 256ths).
extern unsigned char sndcents[];
int SNDPLATFORM_setpitch(int voice); // sends a channel's finalpitch to its voices; returns 0
void SNDPLATFORM_lowpass(int voice, int cutofffreq); // sets the cutoff of a channel's voices (rendermode 4)
int SNDPLATFORM_timemult(int voice, int timemult); // sets a channel's voices' time multiplier (rendermode 4); returns 0
// MIDI sequences: the slot index of a sequence handle, or -8 when the handle is invalid (PSP name and signature).
int SNDI_midigetseqindex(int seqhandle);
void SNDI_midiserver(); // the 100 Hz client that runs the sequences
int SNDPLATFORM_packetoverhead();
int SNDPLATFORM_packetplaycreate(int pktchan, void* pmem);

// The sound system's global state (PSP type and field names; the PS2's older layout from the asm, only the
// fields decompiled code uses). The instance is sndgs (PSP name).
// A node of the list SNDSYSI_variabletimerservice walks (the PSP's is a CListDNode with the same two
// links; the struct's name is unknown).
struct SNDTIMERCLIENT {
    /* 0x0 */ struct SNDTIMERCLIENT* pnext;
    /* 0x4 */ struct SNDTIMERCLIENT* pprev;
    /* 0x8 */ void (*func)(void* data);
    /* 0xC */ void* data;
};
// One allocation of the sound heap (PSP type and field names; the PSP's record also has a name).
struct SNDMEMREC {
    /* 0x0 */ unsigned int addr; // offset from pheap
    /* 0x4 */ int size;
};
// The sound heap's header, at the start of the memory SNDMEMI_init is given (PSP type and field names).
struct SNDMEMSTATE {
    /* 0x00 */ char* pheap;
    /* 0x04 */ struct SNDMEMREC* r;   // the last record; r[0], r[-1], ... in address order
    /* 0x08 */ int heapsize;
    /* 0x0C */ unsigned int endaddr;  // offset the records start at, so allocations end below it
    /* 0x10 */ int lowmark;           // the least space left so far
    /* 0x14 */ int nummallocs;        // minus the number of records
};

// One effect bus record (size 0x14). Bus 0's Unknown00 is compared with 1 by SNDDRV_initfx and its Unknown04 is the
// output rate argument of MIX_initreverb; bus 2's Unknown04 and Unknown08 are copied into the reverb settings by
// SNDDRV_reverbmode. Unknown02 is the level SNDI_fxbuslevel stores.
struct SNDFXPAIR {
    /* 0x0 */ float Unknown00;
    /* 0x4 */ float Unknown04;
};

struct SNDFXBUS {
    /* 0x00 */ short Unknown00;
    /* 0x02 */ signed char Unknown02;
    /* 0x03 */ char Unknown03;
    /* 0x04 */ union {
        int Word;
        unsigned char Byte;
    } Unknown04;
    /* 0x08 */ union {
        int Word;
        unsigned char Byte;
    } Unknown08;
    /* 0x0C */ SNDFXPAIR Pair; // a pair of levels (SNDI_fxpairlevel)
};

// A speaker layout: one word per speaker, a 16-bit angle and a 16-bit gain of 0x7FFF (names unknown).
struct SNDSPEAKERLAYOUT6 {
    int Unknown[6];
};
struct tLayout4 {
    int Unknown[4];
};
// The speaker direction and level of each input channel (names unknown).
typedef struct {
    unsigned short azimuth;
    short level;
} tSndSource;
// The layouts SNDPLATFORM_set3dpos pans with (sndgs + 0x238): seven layouts of six channels. SNDI_defaultspeakers
// copies five six-channel and two four-channel defaults into them (names unknown). Size 0xA8.
union SNDSPEAKERLAYOUTS {
    tSndSource layout[7][6];
    struct {
        SNDSPEAKERLAYOUT6 a, b, c, d, e;
        tLayout4 f;
        int Unknown[2];
        tLayout4 g;
    } defaults;
};

struct SNDGLOBALSTATE {
    /* 0x000 */ SNDSYSOPTS sso;     // PSP name; the options SNDSYS_setopts applied
    /* 0x0D4 */ SNDSYSSET prevset; // PSP name; a copy of sso.set, kept by SNDSYS_setopts
    /* 0x174 */ signed char installed;
    /* 0x175 */ signed char mastervol; // descriptive (the PSP has a global, Snd::gMasterVol); SNDmastervol sets it (0 to 127)
    /* 0x176 */ volatile signed char incritical;
    /* 0x177 */ signed char numserverclients100hz;
    /* 0x178 */ signed char numserverclients; // clients in serverclient, run by SNDSYS_service
    /* 0x179 */ signed char numuserdataclients; // PSP name
    /* 0x17A */ unsigned char Unknown17A; // the CPU byte the mixer's decoders and resamplers get
    /* 0x17B */ char Unknown17B[0x3];
    /* 0x17E */ short voicestotal; // PSP name; the number of channels in chan
    /* 0x180 */ volatile unsigned int audiotick; // PSP name; counts SNDSYSI_100hzserver runs
    /* 0x184 */ SNDSERVERCLIENT serverclient100hz[6];
    /* 0x19C */ SNDSERVERCLIENT serverclient[6];
    /* 0x1B4 */ struct SNDTIMERCLIENT* variabletimerclients; // descriptive: the list SNDSYSI_variabletimerservice calls
    /* 0x1B8 */ char Unknown1B8[0x8];
    /* 0x1C0 */ int variabletimertick; // descriptive: the sound thread counts it; the list is called once each time it changes
    /* 0x1C4 */ float variabletimerincr; // milliseconds per timer tick (SNDPLATFORM_init); the PSP keeps it in SNDDRVPSP
    /* 0x1C8 */ void (*userdataclient[4])(struct SNDUSERDATACBINFO* info); // PSP name; 4 entries in the PSP build
    /* 0x1D8 */ void (*aemsrestore)(void);       // PSP names; SNDSYS_restore calls whichever of these hooks are set
    /* 0x1DC */ void (*aemsstreamrestore)(void);
    /* 0x1E0 */ void (*eventrestore)(void);
    /* 0x1E4 */ int (*bankremove)(int handle); // PSP name; SNDbankadd installs SNDbankremove here
    /* 0x1E8 */ int (*midirestore)();   // PSP name; SNDmidiinit installs SNDmidirestore here
    /* 0x1EC */ int (*streamrestore)(); // PSP name; SNDSTRM_destroy clears it with the last stream
    /* 0x1F0 */ struct CHANPUB* chan; // PSP name; indexed by key (iSNDpatchkey)
    /* 0x1F4 */ struct BANKLIST* banklist; // indexed by bank handle
    /* 0x1F8 */ struct SNDFXBUS fxbus0[1]; // effect bus records (0x14 each, three in a row); SNDFX_setBusLevel indexes
    /* 0x20C */ struct SNDFXBUS fxbus1[1]; // each of the three starting at its own member, by bus number
    /* 0x220 */ struct SNDFXBUS fxbus2[1];
    /* 0x234 */ struct SNDMEMSTATE* mm; // PSP name; the sound heap
    /* 0x238 */ SNDSPEAKERLAYOUTS speakers; // descriptive: the layouts SNDPLATFORM_set3dpos pans with
    /* 0x2E0 */ unsigned short srcchancfg3d[6][6]; // PSP name; speaker azimuths by channel count (SNDSYSI_init)
    /* 0x328 */ void (*profileenter)(void); // PSP names (just before servertick there too); run by the PS2 sound
    /* 0x32C */ void (*profileleave)(void); // thread before and after each frame, when set
    /* 0x330 */ volatile unsigned int servertick;  // PSP name; counts SNDSYSI_timerservice calls
    /* 0x334 */ volatile short currenttimerhz;     // PSP name; the rate servertick counts at
};
// sndms is declared ahead of sndgs: GCC lays a unit's .bss out in declaration order, and retail has sndms first.
struct SNDMIDISTATE;
extern SNDMIDISTATE sndms;
extern SNDGLOBALSTATE sndgs;
// The channels SNDVOICEI_alloc has picked so far (PSP name).
extern short sndvoicereserved[];
// The count in the high bytes of the last handle given out (the PSP's lasthandle, a static of SNDVOICEI_alloc).
extern int lasthandle;

// What SndDrvPs2's pointer at 0xCB0 points to (layout from SNDPLATFORM_stop; names unknown).
struct SNDVOICETABLE {
    /* 0x000 */ char Unknown000[0x8];
    /* 0x008 */ unsigned long Unknown008; // SNDPLATFORM_init sets the low 48 bits
    /* 0x010 */ unsigned char Unknown010; // the reverb mode (SNDDRV_reverbmode)
    /* 0x011 */ unsigned char Unknown011; // copied from sndgs.Unknown224
    /* 0x012 */ unsigned char Unknown012; // copied from sndgs.Unknown228
    /* 0x013 */ unsigned char Unknown013; // sndgs.sso.set.iopcpuresamplequality (SNDPLATFORM_init)
    /* 0x014 */ short Unknown014; // SNDDRV_setfxpair sets it from sndgs.fxbus2
    /* 0x016 */ short Unknown016;
    /* 0x018 */ char Unknown018[8];
    /* 0x020 */ struct {
        int Unknown0;
        unsigned short Unknown4; // the voice pitch SNDPLATFORM_setpitch writes
        signed char Unknown6; // the left and right volumes SNDPLATFORM_setvol writes
        signed char Unknown7;
    } Unknown020[48]; // per hardware voice; the second core's voices start at 24
    /* 0x1A0 */ struct {
        int Unknown0;
        unsigned short Unknown4; // the voice pitch SNDPLATFORM_setpitch writes
        signed char Unknown6[0xA]; // a volume per output channel (SNDPLATFORM_setvol), then the fx send levels
    } Unknown1A0[1]; // indexed by voice - sndgs.Unknown030; the count is unknown
};
// One voice's speaker gains and sample address in SndDrvPs2 (0x20 bytes, from 0xE98; names unknown).
struct SNDDRVVOICE {
    /* 0x00 */ float balances[6]; // a gain per output channel (SNDPLATFORM_set3dpos)
    /* 0x18 */ int Unknown18;      // the sample's sound memory address (SNDPLATFORM_playtimbre)
    /* 0x1C */ short Unknown1C;    // the last direction of a 2-speaker panned channel
    /* 0x1E */ short Unknown1E;
};
// A voice's key and play position as the IOP last reported them (names unknown).
struct SNDDRVKEY {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4; // the sample address, then what is left of it (SNDDRV_freeendedvoices)
};
// One queued sound memory transfer (0x10 bytes; descriptive names).
struct SNDDRVTRANSFER {
    /* 0x0 */ unsigned int id;        // 0 for a free slot
    /* 0x4 */ int src;
    /* 0x8 */ int dst;
    /* 0xC */ unsigned short size;
    /* 0xE */ unsigned char priority;
    /* 0xF */ char pad;
};
// One allocated block of SPU memory, in 64-byte units (descriptive names).
struct SNDDRVSEGMENT {
    /* 0x0 */ unsigned short start;
    /* 0x2 */ unsigned short size;
};
// Sound platform state at 0x0050AD00 (name unknown); only the members decompiled code uses are declared. The named
// members are descriptive (the PSP driver's SNDDRVPSP is a different layout), except mutex, mutexowner and mutexlocks.
struct SNDPLATFORMSTATE {
    /* 0x000 */ char Unknown000[0x800]; // the data SNDDRV_iopcall sends
    /* 0x800 */ char Unknown800[0x3C];  // the IOP's reply, copied here from UnknownA40 each frame by the sound thread
    /* 0x83C */ SNDDRVKEY Unknown83C[48]; // per SPU voice
    /* 0x9BC */ SNDDRVKEY Unknown9BC[16]; // per IOP CPU voice
    /* 0xA3C */ char UnknownA3C[0x4];
    /* 0xA40 */ char UnknownA40[0x240]; // the reply the IOP sends
    /* 0xC80 */ struct sceSifClientData sifclient; // the snddrv RPC client (id 0x534E44, "SND")
    /* 0xCA8 */ char UnknownCA8[0x8];
    /* 0xCB0 */ SNDVOICETABLE* pvoicetable;
    /* 0xCB4 */ int* ppackethdr; // the packet buffer header (SNDDRV_initpacketbuffer); [0] gets servertick
    /* 0xCB8 */ int* Unknown0CB8; // another packet buffer block that gets servertick
    /* 0xCBC */ volatile int lasttransferid; // the last transfer id
    /* 0xCC0 */ volatile unsigned char numtransfers; // the number of queued transfers
    /* 0xCC1 */ volatile unsigned char nexttransfer; // the transfer SNDDRV_startnexttransfer picked
    /* 0xCC2 */ unsigned char transferactive; // set while a transfer runs
    /* 0xCC3 */ char Unknown0CC3;
    /* 0xCC4 */ unsigned int transferstart; // audiotick when that transfer started
    /* 0xCC8 */ SNDDRVTRANSFER transfers[28];
    /* 0xE88 */ char Unknown0E88[0x4];
    /* 0xE8C */ union {
        struct {
            void* Unknown0; // 0x1000 bytes of IOP heap, where transfers are staged
            int Unknown4;
            int Unknown8;
            int UnknownC;
        } Unknown0E8C[1];
        struct {
            char Unknown00[0xC];
            SNDDRVVOICE Unknown0C[0x60]; // per voice, from 0xE98
        } UnknownE8C;
    };
    /* 0x1A98 */ unsigned short numsegments; // the number of SPU memory segments
    /* 0x1A9A */ unsigned short memlimitlow; // the lowest SPU memory limit (SNDPLATFORM_memlimits)
    /* 0x1A9C */ unsigned short memlimithigh; // an upper SPU memory limit
    /* 0x1A9E */ unsigned short Unknown1A9E; // another upper limit, in 64-byte units
    /* 0x1AA0 */ SNDDRVSEGMENT* psegments; // the SPU memory segments, in address order (one per bank)
    /* 0x1AA4 */ int threadsema;       // the sound thread's semaphore
    /* 0x1AA8 */ int vblankhandler;       // the VBlank handler, -1 when the timer runs every 10.67 ms
    /* 0x1AAC */ char Unknown1AAC;
    /* 0x1AAD */ signed char initialized; // set once SNDPLATFORM_init has finished
    /* 0x1AAE */ unsigned short fastramsize; // the fast RAM work area size
    /* 0x1AB0 */ short framesamples;      // samples per frame: 0x100, 0x180 or 0x200 for 24, 36 or 48 kHz
    /* 0x1AB2 */ unsigned short packetbufused; // bytes of the packet buffer in use
    /* 0x1AB4 */ char* ppacketbuf;      // the packet buffer, uncached
    /* 0x1AB8 */ int Unknown1AB8;        // added to each sample address SNDPLATFORM_playtimbre writes
    /* 0x1ABC */ char* pmixout[6];   // the mix output of each output channel, in the packet buffer
    // The DTS input buffers (sso.set.outputspdifmode bit 2): the allocation, its 64-byte aligned start, then a
    // 0x400-byte buffer per output channel.
    /* 0x1AD4 */ char* Unknown1AD4;
    /* 0x1AD8 */ unsigned int Unknown1AD8;
    /* 0x1ADC */ unsigned int Unknown1ADC;
    /* 0x1AE0 */ unsigned int Unknown1AE0;
    /* 0x1AE4 */ unsigned int Unknown1AE4;
    /* 0x1AE8 */ unsigned int Unknown1AE8;
    /* 0x1AEC */ unsigned int Unknown1AEC;
    /* 0x1AF0 */ unsigned int Unknown1AF0;
    /* 0x1AF4 */ char* pdtsout; // the DTS output, in the packet buffer
    /* 0x1AF8 */ char* pdtsstate; // the DTS encoder's state (snddtsinit sets it up)
    /* 0x1AFC */ char* pdtswork; // its work area (fast RAM when it fits)
    /* 0x1B00 */ char* ppacketbufcached; // the packet buffer, cached
    /* 0x1B04 */ int Unknown1B04;   // the word the IOP's SIF command 0 brings
    /* 0x1B08 */ int packetbufsize;   // the packet buffer's length
    /* 0x1B0C */ int Unknown1B0C;
    // The mutex fields have the PSP driver's (SNDDRVPSP) names; SNDI_mutexlock/unlock use them the same way.
    /* 0x1B10 */ int mutex;      // the sound library's mutex semaphore (SNDI_mutexfree deletes it)
    /* 0x1B14 */ int mutexowner; // the thread holding the mutex, -1 when free
    /* 0x1B18 */ int mutexlocks; // how many times that thread has locked it
    // The DMA registers 0x1000D010, D080, D020, D410, D430, D480 and D420, saved by SNDDRV_sprsave.
    /* 0x1B1C */ int Unknown1B1C;
    /* 0x1B20 */ int Unknown1B20;
    /* 0x1B24 */ int Unknown1B24;
    /* 0x1B28 */ int Unknown1B28;
    /* 0x1B2C */ int Unknown1B2C;
    /* 0x1B30 */ int Unknown1B30;
    /* 0x1B34 */ int Unknown1B34;
    /* 0x1B38 */ void* pscratchsave; // fastramsize + 0x10 bytes of sound heap, where the scratchpad is saved
};
extern SNDPLATFORMSTATE SndDrvPs2;
extern struct SemaParam snddrvmutexparam; // the parameters the mutex semaphore is created with (unnamed)

// One channel (PSP type name; the PS2 entry is 0x8C bytes). Only the members used by decompiled code are
// declared.
// One step of a volume envelope (PSP type and field names).
struct ENVELOPE {
    /* 0x0 */ int duration; // 100 Hz ticks; negative holds for ever
    /* 0x4 */ int targetvol;
};

struct CHANPUB {
    /* 0x00 */ int handle; // PSP name; negative when the channel is free
    /* 0x04 */ short voices[6];            // PSP name
    /* 0x10 */ unsigned short patnum;         // PSP name
    /* 0x12 */ short bhandle;                 // PSP name; the bank the channel's sound is from
    /* 0x14 */ unsigned int frames;           // PSP name
    /* 0x18 */ int sustainend;                // PSP name
    /* 0x1C */ unsigned short azimuth;        // PSP name
    /* 0x1E */ short elevation;               // PSP name
    /* 0x20 */ unsigned short samplerate;     // PSP name
    /* 0x22 */ unsigned char samplerep;       // PSP name
    /* 0x23 */ unsigned char numchan;         // PSP name; the number of voices in voices
    /* 0x24 */ unsigned short rendermode;     // PSP name
    /* 0x26 */ unsigned char patchkey;      // PSP name; nonzero for the voices of a multi-key patch (iSNDpatchkey)
    /* 0x27 */ unsigned char ismaster;         // PSP name
    /* 0x28 */ short masterchan;               // PSP name; the channel holding a multi-channel sound's handle
    /* 0x2A */ unsigned char priority;         // PSP name
    /* 0x2B */ signed char builtinvol;         // PSP name
    /* 0x2C */ unsigned int timestamp;         // PSP name; audiotick when the channel was last taken or freed
    /* 0x30 */ int fadePer100Hz;              // PSP name (a float there; 16.16 fixed point on the PS2)
    /* 0x34 */ int fadeTargetVol;             // PSP name (a float there); SNDautovol stores volume << 16
    /* 0x38 */ int programmedVol;             // PSP name (a float there); SNDvol stores volume << 16
    /* 0x3C */ int envpertick;                // PSP names (0x3C to 0x47); added to envvol at 100 Hz
    /* 0x40 */ int envvol;                    // 16.16 fixed point
    /* 0x44 */ int envduration;               // 100 Hz ticks left in the current envelope step
    /* 0x48 */ float finalvol;                 // PSP name; iSNDcalcvol works it out
    /* 0x4C */ unsigned short builtinazimuth; // PSP name; SND3dpos adds the azimuth to it
    /* 0x4E */ unsigned char isLfe;        // PSP name
    /* 0x4F */ char pad[1];
    /* 0x50 */ unsigned short azimuthOffsets[6]; // PSP name
    /* 0x5C */ signed char numenvelopes;      // PSP name
    /* 0x5D */ signed char curenvelope;       // PSP name
    /* 0x5E */ signed char releaseenvelope;   // PSP name
    /* 0x5F */ signed char drylevel;          // PSP name
    /* 0x60 */ signed char Unknown60[1];      // the patch's fx level, per fx bus
    /* 0x61 */ signed char progfxlevel[1];    // PSP name; SNDfxlevel stores the level here, per fx bus
    /* 0x62 */ short Unknown62[1];            // the level SNDI_calcfxlevel works out, per fx bus; SNDvol calls SNDPLATFORM_setfxlevel on voices[0] when this is above 0
    /* 0x64 */ signed char pitchbend;          // PSP name; from 0x64 on, each PSP offset is 4 more
    /* 0x65 */ unsigned char vollfolength;    // PSP name
    /* 0x66 */ unsigned char pitchlfolength;  // PSP name
    /* 0x67 */ unsigned char curvollfoentry;  // PSP name
    /* 0x68 */ unsigned char curpitchlfoentry;  // PSP name
    /* 0x69 */ signed char status;            // PSP name; 1 while the channel plays
    /* 0x6A */ unsigned short timemult;         // PSP name; SNDCTRL_timemult
    /* 0x6C */ struct ENVELOPE* paenvelope;   // PSP name
    /* 0x70 */ signed char* pvoltable;          // PSP name (a SCALINGTABLE* there)
    /* 0x74 */ signed char* pbendtable;         // PSP name (a SCALINGTABLE* there)
    /* 0x78 */ signed char* pvollfo;           // PSP name (a SCALINGTABLE* there)
    /* 0x7C */ signed char* ppitchlfo;          // PSP name (a SCALINGTABLE* there)
    /* 0x80 */ short pitchlfodepth;             // PSP name
    /* 0x82 */ short bendrange;                 // PSP name
    /* 0x84 */ short initialdetune;             // PSP name
    /* 0x86 */ unsigned short detunepitch;      // PSP name; iSNDcalcpitch caches the linear detune here
    /* 0x88 */ unsigned short progpitch; // PSP name (PSP offset 0x8C)
    /* 0x8A */ unsigned short finalpitch;       // PSP name; detunepitch * progpitch >> 12
};

// One loaded bank (PSP type and field name; the PS2 entry is 0x10 bytes).
struct BANKLIST {
    /* 0x0 */ void* phdr; // the bank header (a BANKVER5)
    /* 0x4 */ char* Unknown04; // the bank's IOP copy (SNDbankadd allocates it with SNDPLATFORM_memalloc(0x100, ...))
    /* 0x8 */ char* Unknown08; // the bank's SPU copy (SNDbankadd allocates it with SNDPLATFORM_memalloc(8, ...))
    /* 0xC */ signed char locked; // PSP name; set while SNDbankadd uploads the bank
    /* 0xD */ char padD[3];
};

// A bank file's header (PSP type and field names). The PSP's patch is TAGGEDPATCH* patch[512]; in the file each
// entry is an offset from the entry itself to the patch, or 0.
struct BANKVER5 {
    /* 0x00 */ int id;
    /* 0x04 */ unsigned char ver;
    /* 0x05 */ char resolved;
    /* 0x06 */ unsigned short numpatches;
    /* 0x08 */ int hdrsize;    // the IOP part, then the SPU part, follow the header at this offset
    /* 0x0C */ int spusize;
    /* 0x10 */ int iopcpusize;
    /* 0x14 */ int patch[512];
};

// One MIDI channel of a playing sequence (PSP type and fields). Size 0x4.
struct SNDMIDICHAN {
    unsigned int azimuth10 : 10;
    unsigned int vol : 7;
    unsigned int bend : 7;
    int patch : 8;
};

// A playing MIDI sequence (PSP type and field names). Size 0x70.
struct SNDSEQINSTANCE {
    /* 0x00 */ unsigned int servertick;
    /* 0x04 */ unsigned int miditick;
    /* 0x08 */ unsigned char* psongpos;
    /* 0x0C */ unsigned char* prepeatpos;
    /* 0x10 */ int seqhandle;
    /* 0x14 */ int progvol;
    /* 0x18 */ int fadepertick;
    /* 0x1C */ int fadetargetvol;
    /* 0x20 */ unsigned short azimuth;
    /* 0x22 */ unsigned short pitchmult;
    /* 0x24 */ unsigned short tempo;
    /* 0x26 */ unsigned char numrepeats;
    /* 0x27 */ unsigned char nextevent;
    /* 0x28 */ signed char status;
    /* 0x29 */ char pad[3];
    /* 0x2C */ short bhandle;
    /* 0x2E */ short drumbhandle;
    /* 0x30 */ SNDMIDICHAN smc[16];
};
// A note a sequence is playing on a bank voice (PSP type and field names). Size 0x8.
struct SNDMIDIPARTIAL {
    /* 0x0 */ int shandle;          // the bank sound's handle, negative when free
    /* 0x4 */ signed char seqindex; // the sequence slot playing it
    /* 0x5 */ signed char channel;
    /* 0x6 */ signed char key;
    /* 0x7 */ signed char velocity;
};

// The MIDI player's state (PSP type and field names). Size 0x7C4.
struct SNDMIDISTATE {
    /* 0x000 */ SNDSEQINSTANCE ssi[16]; // the sequence slots SNDI_midigetseqindex indexes
    /* 0x700 */ SNDMIDIPARTIAL smp[24];
    /* 0x7C0 */ int lasthandle;
};
// The MIDI player's state (the PSP build's instance name isn't known).
extern SNDMIDISTATE sndms;
// The last partial SNDI_midiparsenoteon used (lastpartial: a static of smidi.c in the NASCAR GameCube symbol map; the
// library is -G0, so not gp-relative).
extern int lastpartial;
// The MIDI player's internals (PSP names).
int SNDI_midiupdatefade(int seqindex); // non-zero when the fade stopped the sequence
int SNDI_midiseqover(int seqindex);    // 1 once none of the sequence's notes is still sounding
void SNDI_midiparsenoteon(int seqindex, SNDMIDICHAN* smc, int channel, int key);
void SNDI_midiparsenoteoff(int seqindex, int channel, int key);
void SNDI_midiparsecontrol(int seqindex, SNDMIDICHAN* smc, int channel, int control);
void SNDI_midiparsepitchbend(int seqindex, SNDMIDICHAN* smc, int channel, int lsb);
void SNDI_midiprocesstick(int seqindex);
int SNDI_pantoazimuth(int pan);
// The lock and unlock hooks SNDSYS_entercritical/leavecritical call (PSP: Snd::gMutexLockFn, gMutexUnlockFn).
extern void (*gMutexLockFn)();
extern void (*gMutexUnlockFn)();

// The library's internal (...I_) functions are C++-mangled on the PS2, so they're declared outside extern "C".

void SNDLINKI_init(SNDLINKLIST* plist);                          // empties a list
void SNDLINKI_push(SNDLINKLIST* plist, SNDLINKNODE* pnode);     // onto the front
void SNDLINKI_pushtail(SNDLINKLIST* plist, SNDLINKNODE* pnode); // onto the back
SNDLINKNODE* SNDLINKI_pop(SNDLINKLIST* plist);                 // the first node, or 0
void SNDLINKI_remove(SNDLINKLIST* plist, SNDLINKNODE* pnode);

// SNDvol calls it for channels with CHANPUB::Unknown62 above 0 (PSP: SNDPLATFORM_setfxlevel(int, int)).
int SNDPLATFORM_setfxlevel(int voice, int bus); // 0

// The software mixer's internals (C++: mangled in the PSP map, or PS2-only with no plain-name evidence).
int SNDDRV_getmastervoice(int voice);
int SNDDRV_getsamplechan(int voice);
int SNDPKTPLAYI_voicetopackethandle(int voice);
void MIXI_mixscaled(int frames, float* psrc, float* pdst, float gain);
void MIXI_convert16tofloatunaligned(int n, short* src, float* dst);
void MIXI_convert16tofloat(int n, short* src, float* dst);
// The filter nodes (FIFA 2005 libsndgcz signatures; MOH mangles SFILTER_amplf__FPviT0T0i and the rest the same way).
int SFILTER_clip(void* pstate, int n, void* psrc, void* pdst, int requester);
int SFILTER_lpfFIR8(void* pstate, int count, void* psrc, void* pdst, int requester);
int SFILTER_createLPFFIR8(LPFSTATE* object);
void SFILTER_modifyLPFFIR8(LPFSTATE* object, int* values);
int SFILTER_bpfFIR8(void* pstate, int count, void* psrc, void* pdst, int requester);
int SFILTER_createBPFFIR8(BPFSTATE* object);
void SFILTER_modifyBPFFIR8(BPFSTATE* object, int* values);
int SFILTER_amplf(void* pstate, int n, void* psrc, void* pdst, int requester);
int SFILTER_createAMPLF(AMPLFSTATE* obj);
void SFILTER_modifyAMPLF(AMPLFSTATE* obj, int* value);
int SFILTER_mixer(void* pstate, int n, void* psrc, void* pdst, int requester);
void SFILTER_mixerrestore(void* pstate);
int SFILTER_createMIX(MIXERSTATE* object);
void resonx87(RESONSTATE* self, int count, void* pin, void* pout);
int SFILTER_reson(void* pstate, int count, void* psrc, void* pdst, int requester);
int SFILTER_createRESON(RESONSTATE* object);
void SFILTER_modifyRESON(RESONSTATE* self, int* pparams);
int SFILTER_splitter(void* pstate, int frames, void* psrc, void* pdst, int requester);
void SFILTER_splitrestore(void* pstate);
int SFILTER_createSPLIT(SPLITSTATE* object);
int SFILTER_src(void* pstate, int count, void* psrc, void* pdst, int requester);
void SFILTER_initSOURCE(SRCSTATE* obj, void* data);
int SFILTER_createSOURCE(SRCSTATE* obj);
int SFILTER_echo(void* pstate, int n, void* psrc, void* pdst, int requester);
void SFILTER_echorestore(void* pstate);
int SFILTER_createECHO(ECHOSTATE* self);
void SFILTER_modifyECHO(ECHOSTATE* self, int* pparams);
int remap(int first, int second, int third);
void SNDMIXI_restorefx2(void);
void SNDMIXI_initfx(int rate, void* data);
float SNDI_rootof1plusx(float x);
int SNDI_findmult16(int value1, int value2);
int SNDI_cheapsqrt(int value);
int SNDI_findprime(int rate, int time);
void SFILTER_unpackfinit(void* pupsin, UNPACKINITPARAMS* pupip);
void SFILTER_unpacklfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackpfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackxafinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackxalfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackxapfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackmtfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackmtlfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_unpackmtpfinit(void* pstate, UNPACKINITPARAMS* pupip);
void SFILTER_ft16init(FT16STATE* ps);
int SFILTER_createLPFRC(LPFRCSTATE* pls);
void SFILTER_modifyLPFRC(LPFRCSTATE* pls, int* pparams);
void SFILTER_rsfsetpitch(RSFSTATE* prss, int incrementor);
void SFILTER_rsfinit(RSFSTATE* prss, int cpu, int method);
void SFILTER_timestretchsetratio(TIMESTRETCHSTATE* ptss, int timemult);
int SFILTER_timestretchinit(TIMESTRETCHSTATE* ptss, unsigned char* psideband, int voice);
// Sets the sound system up on a heap of size bytes; 0, or the negative error from SNDSYS_getopts or the platform.
int SNDSYSI_init(void* psndheap, int heapsize, int headerversion);
// The stream table, indexed by handle (PSP name; declared without a size so it's reached by address).
extern SNDSTREAMCHANNEL* sndss[];
void iSNDserveraddclient(void (*client)()); // adds a client SNDSYS_service runs
void iSNDserverremoveclient(void (*client)());
SNDSTREAMCHANNEL* SNDSTRMI_getstreamptr(int sndstreamhandle); // the stream for a handle, or null when it is out of range
// The request with this handle (the stream is its low byte), or null.
SNDSTREAMREQUEST* SNDSTRMI_getrequestptr(int sndrequesthandle);

// Named from the PSP map and other EA games' symbol tables (docs/notes/ea_symbol_sources.md).
// One timbre of a patch as SNDI_parsetimbre unpacks it (PSP type and field names; 0xCC there, 0xD0 on the
// PS2's stack).
struct SNDIPATCHHEADER {
    /* 0x00 */ short masterranddetune;
    /* 0x02 */ unsigned char platformver;
    /* 0x03 */ signed char numchan;
    /* 0x04 */ short detune;
    /* 0x06 */ short randdetune;
    /* 0x08 */ signed char velmin;
    /* 0x09 */ signed char velmax;
    /* 0x0A */ signed char keymin;
    /* 0x0B */ signed char keymax;
    /* 0x0C */ signed char priority;
    /* 0x0D */ signed char basekey;
    /* 0x0E */ signed char releaseenvelope;
    /* 0x0F */ signed char numenvelopes;
    /* 0x10 */ signed char bendrange;
    /* 0x11 */ signed char pan;
    /* 0x12 */ signed char randpan;
    /* 0x13 */ unsigned char samplerep;
    /* 0x14 */ signed char vol;
    /* 0x15 */ signed char randvol;
    /* 0x16 */ signed char fxlevel0;
    /* 0x17 */ signed char numuserdata;
    /* 0x18 */ unsigned short rendermode;
    /* 0x1A */ signed char initialenvvol;
    /* 0x1B */ unsigned char lfovollength;
    /* 0x1C */ signed char lfovolrand;
    /* 0x1D */ unsigned char lfopitchlength;
    /* 0x1E */ unsigned char lfopitchrand;
    /* 0x1F */ signed char panmult;
    /* 0x20 */ signed char* pvoltable;
    /* 0x24 */ signed char* pbendtable;
    /* 0x28 */ ENVELOPE* penvelope;
    /* 0x2C */ signed char* plfovol;
    /* 0x30 */ signed char* plfopitch;
    /* 0x34 */ void* puserdata[4];
    /* 0x44 */ int userdatasize[4];
    /* 0x54 */ short lfopitchdepth;
    /* 0x56 */ unsigned short samplerate;
    /* 0x58 */ unsigned int totalframes;
    /* 0x5C */ int sustainstart;
    /* 0x60 */ int sustainend;
    /* 0x64 */ int* paudioramaddr;
    /* 0x68 */ int sampleoffset[6];
    /* 0x80 */ int loopoffset[6];
    /* 0x98 */ void* ptimestretchdata[6];
    /* 0xB0 */ unsigned short timestretchsize[6];
    /* 0xBC */ unsigned short azimuth[6];
    /* 0xC8 */ void* ptimbre;
    /* 0xCC */ char UnknownCC[0x4];
};
// The start of a tagged patch in a bank (PSP type and field names); its timbres' tags follow.
struct TAGGEDPATCH {
    /* 0x0 */ short id;
    /* 0x2 */ unsigned char platform;
    /* 0x3 */ unsigned char flags;
};
// Reads a tagged patch's header.
// Sets up one of a bank's patches for the given memory type (FIFA 2005 sresopat.o); returns 0.
int SNDBANKI_asyncresolvepatch(int type, TAGGEDPATCH* patch, char* mem, int* state);
// A generic ("GSTR") patch (its layout isn't known; the name is from the GameCube EA symbol maps).
namespace Sndgendef {
struct GENTAGGEDPATCH;
}
// Reads a generic ("GSTR") patch's format, attributes and description (sgparse).
void SNDI_patchtohdrgen(void* unused, Sndgendef::GENTAGGEDPATCH* patch, SNDSAMPLEFORMAT* hdr, SNDSAMPLEATTR* out,
                        SNDSAMPLEDESC* extra);
void SNDI_patchtohdr(void* bank, TAGGEDPATCH* patch, SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attributes,
                     SNDSAMPLEDESC* description, unsigned char* flags);
int SNDBANKI_findfreekey(void);
int SNDBANKI_playtimbre(int bhandle, int patnum, void* psampledata, SNDPLAYOPTS* pspo, SNDIPATCHHEADER* pph, int keynum,
                        int velocity, int masterranddetune);
int SNDBANKI_playpatch(void* psampledata, TAGGEDPATCH* ptp, int bhandle, int patnum, SNDPLAYOPTS* pspo);
extern "C" void SNDI_calcfxlevel(int bus, int voice);
// The effect bus helpers of seffect (FIFA 2005 seffect.o: SNDCTRLI_getfxbus, SNDCTRLI_fxbustoplayloc, C++ there).
SNDFXBUS* SNDI_fxlevelentry(int bus, int rendermode); // the bus record of a render mode (4, 0x100 or 8)
int SNDI_fxbusflags(unsigned long flags);              // the render modes that bus flags 0x10/0x20/0x40 select
int SNDI_fxpairlevel(int index, int flags, int unused, float* values); // sets a bus's level pair (flags & 8)
int randrange(int range);
int SNDPLATFORM_getcurframe(int voice);
int SNDVOICEI_alloc(int voicesneeded, int priority, int* phandle, int minvoicerange, int maxvoicerange);
// The next render mode of the patch to play, or 0; *index starts at 0.
int SNDI_validrendermode(int* prenderindex, SNDIPATCHHEADER* pph);
void SNDPLATFORM_getvoicerange(int playloc, int* minvoicerange, int* maxvoicerange);
int SNDPLATFORM_playtimbre(SNDIPATCHHEADER* patch, void* bank, int voice, int timemult, int unknown, int lowpasscutoff,
                           int highpasscutoff);
// The last patch key SNDBANKI_findfreekey gave out (the PSP's freekey, a static of that function).
extern unsigned char freekey;
void SNDI_mutexlock();
void SNDI_mutexunlock();
void* SNDBANKI_getppatch(BANKVER5* pb, int patnum); // a patch of a bank
// The envelope a timbre gets when its tags give none (unnamed).
extern signed char snddefaultenvelope[8];
int SNDI_parsetimbre(void** pptp, SNDIPATCHHEADER* pph); // reads the next timbre; 0 after the last
// What a user-data client is told (PSP names).
struct SNDUSERDATACBINFO {
    /* 0x00 */ int type;
    /* 0x04 */ void* pdata;
    /* 0x08 */ int size;
    /* 0x0C */ int shandle;
    /* 0x10 */ int sndstrmrequest;
};
void SNDBANKI_userdatacallback(SNDIPATCHHEADER* patch, int event); // tells the user-data clients
int SNDpitchbend(int handle, int bend); // returns the voice, 0 if the bend is unchanged or unused, or negative if not playing
int SNDBANKI_alloc(void);
void SNDPKTPLAYI_flushcallbackdata(void);
int SNDPKTPLAYI_gethighchannel(int chan, int channels);
void* SNDPKTPLAYI_get(int packetinstancehandle, int chan, int* pframes, int* pcontinuation);
void SNDPKTPLAYI_freeframes(int packetinstancehandle, int chan, int frames);
int SNDPLATFORM_packetplaydestroy(int pktchan); // returns 0
// Starts the voice on a packet channel; negative on failure.
int SNDPLATFORM_packetplay(int chan, int voice, int timemult, int pad2, int lowpasscutoff, int highpasscutoff,
                           SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attributes);
void SNDMEMI_free(void* paddr); // SNDPKTPLAY_stop calls it on each of a channel's buffers
void SNDPLATFORM_set3dpos(int channel); // SND3dpos calls it for each channel it moves
void iSNDcalcvol(int voice); // SNDmastervol calls these two for each channel it updates
void SNDPLATFORM_setvol(int channel);
void SNDMEMI_init(void* pheap, int size);
void SNDMEMI_constrain(unsigned int* pfreeaddr, int* pfreespace); // cuts a gap off at the end of the heap
void* SNDMEMI_allocz(int size); // allocates from the sound heap
void SNDI_defaultspeakers(); // sets up the default speaker layouts (C++, like the other SNDI_ functions)
void SNDI_randomseed(unsigned int seed);
unsigned int iSNDrandom(void);
int randrange(int range); // a random number from -range to range
void SNDI_mutexalloc(void);
int SNDPLATFORM_init(void); // negative on failure
int SNDPLATFORM_restore(void);
void SNDI_mutexfree(void);
void iSNDserve(void);
void SNDSYSI_100hzserver(void);
void SNDSYSI_timerservice(int timerhertz);
void SNDSYSI_variabletimerservice(void);
int SNDMEMI_restore(void);
void SNDI_precalcaztospkrvol(void);
void SNDI_freespkrtable(void);
// The azimuth-to-speaker volume tables (PSP names): one 256-byte table per speaker, all in sndaztospkr_buf.
extern unsigned char* sndaztospkr_buf;
extern unsigned char* sndaztospkr[6];
// A pair of speaker gains (PSP type and field names).
struct SNDGAINPAIR {
    /* 0x0 */ float gain1;
    /* 0x4 */ float gain2;
};
// The equal-power gains for azimuth az between the speakers at az1 and az2 (65535 is a full turn).
void SNDI_equalpower(struct SNDGAINPAIR* gains, int az1, int az2, int az);
void SNDI_aztospkrvol(int azimuth, float* balance); // each output channel's volume (0 to 1) for an azimuth
// One tag of a tagged patch header; SNDI_gettag steps through them (PSP names).
struct SNDTAGINFO {
    /* 0x00 */ unsigned char* ptag;
    /* 0x04 */ int tagtype;
    /* 0x08 */ int tagval; // the value, for a tag of 4 bytes or less
    /* 0x0C */ void* tagptr;
    /* 0x10 */ unsigned int tagsize;
};
// A big-endian signed value of 1 to 4 bytes.
int SNDI_getb(void* psrc, int bytes);
// Reads the next tag; returns 0 at the end of the list.
int SNDI_gettag(SNDTAGINFO* psti);
void SNDREAL_exithandler();
// Whether SNDSYS_vectortoreal has added its system task (systaskadded: a static of svecreal.cpp in the MOH and
// GoldenEye GameCube symbol maps).
extern int systaskadded;
float SNDI_sin(float input);
float SNDI_cos(float input);

// Float to int conversions of the sound core (PSP names; there they are out-of-line functions using round.w.s).
// The PS2 code converts in inline asm through a fixed $f4: retail uses $f4 as the scratch only in the units
// that convert this way (satospkr, slib, smixlowp), which the compiler never picks itself, and the asm is a
// scheduling barrier and can't fill a delay slot, as retail's code shows.
// REVISIT (user-approved exception, 2026-12-17): the asm hard-codes $f4, close to a register pin; review at the
// final cleanup (docs/problematic_functions.md, "$f4 inline asm").
// Truncates.
static inline int SNDI_ftoifast(float val)
{
    int result;
    asm volatile("cvt.w.s $f4, %1\n\tmfc1 %0, $f4" : "=r"(result) : "f"(val) : "$f4");
    return result;
}

// Rounds half away from zero.
static inline int SNDI_ftoiround(float val)
{
    float half = 0.5f;
    int result;
    if (val < 0.0f) {
        half = -0.5f;
    }
    asm volatile("add.s %1, %1, %2\n\tcvt.w.s $f4, %1\n\tmfc1 %0, $f4"
                 : "=r"(result), "=f"(half)
                 : "f"(val), "1"(half)
                 : "$f4");
    return result;
}
void SNDVOICEI_free(int voice); // SNDPLATFORM_stop calls it for each voice it stops
int SNDPLATFORM_memlimits(int low, int high); // sets the SPU memory limits; 0, or -8 if one is out of range

#endif /* SND_H */
