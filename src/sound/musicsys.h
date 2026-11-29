#ifndef SOUND_MUSICSYS_H
#define SOUND_MUSICSYS_H

#include "common.h"
#include "sound/bankmonitor.h" // SNDREQUESTSTATUS

class cMusicSys;

// The stream request that func_003B7B48 fills in (no known name). Only the request handle is read.
struct tUnknownStreamOverhead {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Request;
    /* 0x8 */ char Unknown8[0x8];
};

// What func_003D11B8 fills in for the stream with the given ID (no known name).
struct tUnknownStreamInfo {
    /* 0x00 */ char Unknown00[0x24];
    /* 0x24 */ int Unknown24;
    /* 0x28 */ char Unknown28[0x8];
};

extern "C" {
// Unnamed sound library functions (0x003D0000-0x003D5FFF) and stream functions (0x003B7000).
void func_003D0D70(int id);
void func_003D1038(int id, int on);
void func_003D11B8(int id, tUnknownStreamInfo* info);
void func_003D15C8(int id);
void func_003D16F0(int a, short value);
int func_003D3030(int id);
void func_003D5508(int id, int value);
int func_003B7B48(int handle, tUnknownStreamOverhead* overhead);
void func_003B7EB0(int handle, int a, int b);
// Returns the entry of D_004D3E98 for a func_003D3030 result (_Unknown/func_002ADFB0).
int* func_002ADFB0(int index);
float fmodf(float x, float y);
}

// One song's configuration (no known name; mSongConfigurations in the prototypes). Only the members used by
// decompiled code are declared.
struct tUnknownMusicSong {
    /* 0x00 */ char Unknown00[0x40];
    /* 0x40 */ unsigned int Unknown40;
    /* 0x44 */ char Unknown44[0x20];
    /* 0x64 */ int Unknown64;
    /* 0x68 */ int Unknown68;
    /* 0x6C */ unsigned int Unknown6C;
    /* 0x70 */ char Unknown70[0x4];
    /* 0x74 */ int Unknown74;
    /* 0x78 */ char Unknown78[0x18];
    /* 0x90 */ float Unknown90; // divides 60.0f in func_002B2690: a tempo in beats per minute
    /* 0x94 */ int Unknown94;
    /* 0x98 */ int Unknown98;
};

// The object cMusicSys keeps at 0x408 (no known name).
struct tUnknownMusicStream {
    void func_002B2018(); // sets the stream's pitch to 0 and calls func_003D1038(..., 1)
    void func_002B2070(); // sets the pitch back to 0x1000 and calls func_003D1038(..., 0)
    void func_002B20C8(int value, int force);
    void func_002B2120();
    void func_002B2140();
    void func_002B2160();
    void func_002B21E0(int value);
    void func_002B23E8(signed char value);
    void func_002B2418(float seconds);
    int func_002B2488(); // the stream's handle
    int func_002B24C0(); // a random number below Song->Unknown40
    int func_002B2500();
    int func_002B2550();
    int func_002B2578(tUnknownStreamOverhead* overhead);
    void func_002B25C8(SNDREQUESTSTATUS* status);
    float func_002B2600(); // the request's current time, or 0
    float func_002B2640(); // the request's time to end, or func_002B26B8()
    float func_002B2690(); // the length of a beat in ms
    float func_002B26B8(); // func_002B2690() times Unknown64 and Unknown68
    float func_002B26F8();
    float func_002B2718(); // the time left in the current beat
    int func_002B2778(); // the current beat number
    // Copies the system's delay settings into the stream (sound/musicsys).
    void func_002B2850(cMusicSys* sys);
    int func_002B4868(); // Song->Unknown94
    int func_002B48B8(); // Song->Unknown98

    /* 0x00 */ tUnknownMusicSong* Song;
    /* 0x04 */ char Unknown04[0x28];
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ char Unknown34[0xC];
    /* 0x40 */ signed char Unknown40;
    /* 0x41 */ char Unknown41[0x7];
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
};

// The music system: cSSXAudio's base at 0x118 (see docs/notes/musicsys.md). Only the members used by decompiled
// code are declared. Not in the PSP debug build.
class cMusicSys {
public:
    char* MUSIC_SongName(); // the name of the current song
    void MUSIC_SetDelay();
    int MUSIC_GetStreamHandle(); // -1 without a stream

    void func_002B3A70();
    void func_002B3B88(int value);
    int func_002B3BC0(int value); // calls unknownSlot3 when the value changes
    void func_002B3C28();
    void func_002B3C60();
    void func_002B3C98(signed char value);
    void func_002B3CC0(int value);
    void func_002B3CD8();
    void func_002B3D10(signed char value);
    void func_002B3D48(float seconds);
    void func_002B3EB0(); // clears the played-song counts
    void func_002B3FE8(int song); // counts a played song
    long func_002B4068(); // the mask of played songs
    char* func_002B40F0(int song); // the display title (song < 0: the current one)
    char* func_002B4120(int song); // the display artist
    char* func_002B4150(int song); // the display album
    void func_002B4180(int count);
    void func_002B42B8(int a, int b);
    void func_002B4388();
    int func_002B4540(int value);
    void func_002B4620();
    void func_002B46D0();
    int func_002B46E8();
    void func_002B4708();
    int func_002B4720();
    int func_002B4878();
    int func_002B48C8();
    int func_002B4908(); // the current song's Unknown98
    float func_002B4920(); // the time left in the current beat, or 0
    void func_002B49C0(int value);
    int func_002B49E0();
    void func_002B4A08(int value);
    int func_002B4AA0(int force); // 1 when forced or the file load has finished
    int func_002B4AE8();

    // The slots at vtable +0x8 and +0x18 that cMusicSys calls on itself; their names aren't known.
    virtual int unknownSlot1(int value);
    virtual void unknownSlot2();
    virtual void unknownSlot3(int value);

    /* 0x000 */ char Unknown000[0x4]; // the virtual base pointer (cBankManager)
    /* 0x004 */ tUnknownMusicSong* Songs[64];
    /* 0x104 */ char Unknown104[0x20];
    /* 0x124 */ char SongNames[64][11];
    /* 0x3E4 */ char Unknown3E4[0x4];
    /* 0x3E8 */ int NumPlayedSongs;
    /* 0x3EC */ char Unknown3EC[0x4];
    /* 0x3F0 */ int CurrentSong;
    /* 0x3F4 */ char Unknown3F4[0x4];
    /* 0x3F8 */ long PlayedSongMask;
    /* 0x400 */ char Unknown400[0x8];
    /* 0x408 */ tUnknownMusicStream* Unknown408;
    /* 0x40C */ char Unknown40C[0xC];
    /* 0x418 */ int Unknown418;
    /* 0x41C */ int Unknown41C;
    /* 0x420 */ int SongGroups[64][5];
    /* 0x920 */ int GroupPlayCounts[5];
    /* 0x934 */ char DisplaySongName[64][100];
    /* 0x2234 */ char DisplaySongArtist[64][100];
    /* 0x3B34 */ char DisplaySongAlbum[64][100];
    /* 0x5434 */ int Unknown5434;
    /* 0x5438 */ int FileHandle;
    /* 0x543C */ char Unknown543C[0x4];
    // vtable pointer at 0x5440
};

// Unnamed: an empty function (sound/musicsys).
void func_002B4060();

#endif /* SOUND_MUSICSYS_H */
