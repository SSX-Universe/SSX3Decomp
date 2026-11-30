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

// A stream's status, filled by func_003B7B48 (no known name). Size 0x10.
struct tUnknownStreamStatus {
    /* 0x0 */ int Unknown0; // zero while there is no current request
    /* 0x4 */ int CurrentRequest;
    /* 0x8 */ int Unknown8;
    /* 0xC */ int Unknown0C;
};

// What func_003D11B8 fills in for the stream with the given ID (no known name).
struct tUnknownStreamInfo {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int Unknown24;
    /* 0x28 */ char Unknown28[0x8];
};

#ifdef __cplusplus
extern "C" {
#endif

// System
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
void SNDSYS_add100hzclient(void (*callback)());

// Speech events
// Packs an event header into one word.
int func_003D8008(int type, int unknown, int id);
// The speech library's event handler; numArgs word arguments follow.
extern void (*D_004A482C)(int header, int numArgs, ...);

// Banks and voices
int SNDbankadd(int* pHandle, void* pData);
int SNDbankremove(int handle);
void SNDplaysetdef(SNDPLAYOPTS* opts);
int SNDover(int handle);
void SND3dpos(int handle, int azimuth, int elevation);
void SNDautovol(int handle, int fadeTime, int volume);
void SNDvol(int handle, int volume);
void SNDpitchmult(int handle, int pitch);
void func_003B89E0(int handle); // stops a bank sound

// MIDI sequences
int SNDseqstatus(int handle);
void SNDseqpause(int handle);
void SNDseqresume(int handle);
void SNDseqvol(int handle, int volume);
void SNDseqautovol(int handle, int fadeTime, int volume);
void SNDMIDI_azimuth(int handle, int azimuth);
void SNDMIDI_pitchmult(int handle, int pitch);
void func_003B9920(int handle); // stops a MIDI sequence

// Streams
int SNDSTRM_requeststatus(int handle, SNDREQUESTSTATUS* status);
void SNDSTRM_pitchmult(int handle, int pitch);
void SNDSTRM_setazimuth(int handle, int azimuth, int elevation);
void SNDSTRM_purge(int handle);
int func_003B7838(int handle);                                             // destroys a stream
int func_003B78D8(int handle, int priority, const char* name, int offset); // queues a file
int func_003B7B48(int handle, tUnknownStreamStatus* status);
void func_003B7D80(int request, int arg);
void func_003B7E70(int handle, int volume);
void func_003B7EB0(int handle, int a, int b);
int func_003B65D0(int handle); // 1 while a bank sound is playing
void func_003B80A0(int handle, int value);
int func_003B80E0(int handle, int request);

// Unnamed (0x003D0000-0x003D7FFF)
void func_003D0D70(int id);
void func_003D1038(int id, int on);
void func_003D11B8(int id, tUnknownStreamInfo* info);
void func_003D15C8(int id);
void func_003D16F0(int a, short value);
int func_003D2A68(int id);
void func_003D2DF8(int id, int a, int handle);
int func_003D3030(int id);
void func_003D5508(int id, int value);
void func_003D6CA0(int bank); // ~cSpeechBank calls it with its bank handle (probably unloads it)
int func_003D7EC8(int value);
int func_003D8040(int value);
int func_003D69F0(void* data); // returns a speech bank handle
// What func_003D6768 returns; only the member used by decompiled code is declared.
struct tUnknownSpeechLib {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ int (*Unknown08)();
};
tUnknownSpeechLib* func_003D6768(void);
int func_003D6778(int unknown1, int unknown2, int unknown3);
void func_003D67F8(void);
void func_003D6840(int (*callback)(int), int unknown1, int unknown2);
int func_003D6C58(int count); // the size of the buffer func_003D6C60 takes
void func_003D6C60(int count, void* buffer);

// Sound files
void* func_003E1EC8(const char* path, int arg); // loads a sound file's header
// Looks an entry up by name, or by number when name is null, and gives its offset in the file.
void func_003E2CE0(void* header, const char* name, int index, int* offset, int* size);

#ifdef __cplusplus
}
#endif

#endif /* SND_H */
