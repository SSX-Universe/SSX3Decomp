#ifndef SOUND_MUSICSYS_H
#define SOUND_MUSICSYS_H

#pragma interface

#include "common.h"
#include "math.h"
#include "snd.h"
#include "sound/bankmonitor.h" // SNDREQUESTSTATUS
#include "sound/streamsys.h"

class cBankManager;
class cController;
class cMonitor;
class cMonitorInstance;
class cMusicSys;

// Returns the entry of gMusicStreamSlots for a PATH_getplayer result (_Unknown/getMusicStreamSlot).
int* getMusicStreamSlot(int index);
extern int* gMusicStreamSlots[];

// Removes an owner's music bank (unnamed; _Unknown/pathxSND_unloadbank). It is a C function: a .c unit calls it too.
extern "C" {
int pathxSND_unloadbank(int owner, int id);
}

// One song's configuration (name from the July 17 prototype's _vt$18cSongConfiguration; mSongConfigurations
// there). Size 0xAC. Only the members used by decompiled code are declared. mNumBankData is named by a July 17
// assert; the other member names are descriptive, taken from the music.inf key each one is read from.
class cSongConfiguration {
public:
    cSongConfiguration();
    virtual ~cSongConfiguration();

    /* 0x00 */ char mPathData[0x20];
    /* 0x20 */ char mMusData[0x20];
    /* 0x40 */ unsigned int mNumBankData;
    /* 0x44 */ char mLoopData[1][0x20];
    /* 0x64 */ int mBeatsPerMeasure;
    /* 0x68 */ int mMeasuresPerBar;
    /* 0x6C */ unsigned int mPhrasesPerBank;
    /* 0x70 */ int mBeatsPerPhrase;
    /* 0x74 */ int mPhraseAlign;
    /* 0x78 */ int mDelayCount; // delay count
    /* 0x7C */ int mDelayFeedback; // delay feedback
    /* 0x80 */ int mDelayTime; // delay time
    /* 0x84 */ int mDelayLevel;
    /* 0x88 */ int mPathLevel;
    /* 0x8C */ int mAsyncLevel;
    /* 0x90 */ float mBPM; // divides 60.0f in GetBeatLength: a tempo in beats per minute
    /* 0x94 */ int mDuckToLoops;
    /* 0x98 */ int mSEDValue;
    /* 0x9C */ int mLowPass;
    /* 0xA0 */ int mPreview;
    /* 0xA4 */ int mSongBig;
    // vtable pointer at 0xA8
};

// The object cMusicSys keeps at 0x408 (no known name).
struct tUnknownMusicStream {
    tUnknownMusicStream(const char* path, const char* name, cSongConfiguration* song, cMonitor* monitor,
                        signed char volume, float* volControl, int bank, int load);
    ~tUnknownMusicStream();
    int IsLoopBankBusy(cBankManager* banks); // whether the stream's bank is still in use
    void Pause(); // sets the stream's pitch to 0 and calls PATH_pause(..., 1)
    void Resume(); // sets the pitch back to 0x1000 and calls PATH_pause(..., 0)
    void SendEvent(int value, int force);
    void SetControl(int value);
    void SetLatency(int value);
    void SetLowpass(int value); // clamps to 0..0xFFFF
    void Start(int value);
    void SetLoopVolume(signed char value);
    void FadeOut(float seconds); // descriptive name
    int GetHandle(); // the stream's handle
    int GetRandomBank(); // a random number below Song->Unknown40
    int GetRandomPhraseOffset(); // descriptive name
    int GetPosition();
    int GetStatus(tUnknownStreamStatus* overhead); // descriptive name
    void GetRequestStatus(SNDREQUESTSTATUS* status); // descriptive name
    float GetCurrentTime(); // the request's current time, or 0
    float GetTimeToEnd(); // the request's time to end, or GetBarLength()
    float GetBeatLength(); // the length of a beat in ms
    float GetBarLength(); // GetBeatLength() times Unknown64 and Unknown68
    float GetTimeRemaining(); // descriptive name
    float GetTimeToNextBeat(); // the time left in the current beat
    int GetCurrentBeat(); // the current beat number
    // Copies the system's delay settings into the stream (sound/musicsys).
    void ApplyDelay(cMusicSys* sys); // descriptive name
    void SetUnknown40(signed char value) { Unknown40 = value; }
    int GetDuckToLoops(); // Song->Unknown94
    int GetSEDValue(); // Song->Unknown98

    /* 0x00 */ cSongConfiguration* Song;
    /* 0x04 */ SNDPLAYOPTS Unknown04; // the bank manager's play options when constructed, passed to both streams
    /* 0x1C */ int Unknown1C;         // the MUSDATA stream
    /* 0x20 */ int Unknown20;         // the LOOPDATA stream
    /* 0x24 */ char* Unknown24;
    /* 0x28 */ char* Unknown28;
    /* 0x2C */ int Unknown2C;
    /* 0x30 */ int Unknown30;
    /* 0x34 */ int Unknown34; // the stream's bank
    /* 0x38 */ int Unknown38; // playback state
    /* 0x3C */ float* Unknown3C;
    /* 0x40 */ signed char Unknown40;
    /* 0x41 */ char Unknown41[0x3];
    /* 0x44 */ int Unknown44;
    /* 0x48 */ int Unknown48;
    /* 0x4C */ int Unknown4C;
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int Unknown54;
    /* 0x58 */ int Unknown58;
    /* 0x5C */ int Unknown5C;
    /* 0x60 */ char Unknown60[0x64];
};

// Allocates a stream and constructs it (sound/musicsys).
tUnknownMusicStream* NewSongInstance(const char* path, const char* name, cSongConfiguration* song, cMonitor* monitor, // descriptive name
                                   signed char volume, float* volControl, int bank, int load);

// The music system: cSSXAudio's base at 0x118 (see docs/notes/musicsys.md). Only the members used by decompiled
// code are declared. Not in the PSP debug build.
class cMusicSys : virtual public cStreamSys {
public:
    cMusicSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode);
    ~cMusicSys();
    // The cStreamSys base, for calls on it and its cBankManager (no source name; it keeps the cBankManager load at
    // the call, as retail does). cSSXAudio reaches it as [this+0x118].
    cStreamSys* GetStreamSys() { return this; }
    char* MUSIC_SongName(); // the name of the current song
    void MUSIC_SetDelay();
    void MUSIC_StoreDefaultActiveMap(); // saves PlayedSongMask into Unknown400
    int MUSIC_GetStreamHandle(); // -1 without a stream
    // Inline in the original (July 17 .gnu.linkonce.t copies); retail emits them out of line.
    tUnknownMusicStream* MUSIC_Current();
    int MUSIC_GetNumSongs();
    int MUSIC_GetNumActiveSongs();
    int MUSIC_GetNumFESongs();
    int MUSIC_GetCurrentSongNum();
    int IsSongPlaying();
    unsigned long MUSIC_GetDefaultActiveMap();
    void ClearSongPlaying(); // clears Unknown418 (what IsSongPlaying returns)

    void MUSIC_Pause(); // descriptive name
    // The body of vtable slot 2 (unknownSlot2): starts a song under its own play-options level with the volume control.
    void MUSIC_Play(const char* name, int bank, float* volControl, int load); // descriptive name
    void MUSIC_Start(const char* name, int bank, int load); // descriptive name
    void MUSIC_Event(int value);
    int func_002B3BC0(int value); // calls unknownSlot3 when the value changes
    void SetControl(int unused); // callers pass 0x7F
    void MUSIC_Stop(); // descriptive name
    void SetLatency(int value);
    void MUSIC_SetVolume(signed char value); // descriptive name
    void MUSIC_SetLoopEnabled(int value);
    void MUSIC_SetLowpass(int value);
    void MUSIC_SetLoopVolume(signed char value);
    void MUSIC_FadeOut(float seconds); // descriptive name
    // Fades the stream volume to value over the given time.
    void MUSIC_FadeVolume(signed char value, float seconds); // descriptive name
    int MUSIC_FadeVolumeCallback(cController& controller, cMonitorInstance* instance); // the fade's monitor callback
    void MUSIC_ClearActiveSongs(); // clears the played-song counts
    void MUSIC_AddActiveSongByName(const char* song); // descriptive name
    void MUSIC_SetActiveMap(unsigned long songs); // marks each song in the mask as played
    void MUSIC_PrevSong(int a, int group); // steps CurrentSong back
    void MUSIC_LoadLoopBank();
    void MUSIC_StartBeatMonitor();
    void MUSIC_StopBeatMonitor();
    void MUSIC_QueueBeat(tUnknownMusicStream* stream);
    int MUSIC_BeatMonitorCallback(cController& controller, cMonitorInstance* instance); // monitor callback
    int MUSIC_LoopBankFreeCallback(cController& controller, cMonitorInstance* instance); // monitor callback
    void MUSIC_LoadFile(const char* name, int sync); // loads a file into the buffer
    void MUSIC_AddActiveSong(int song); // counts a played song
    void func_002B4060(); // empty
    long MUSIC_GetActiveMap(); // the mask of played songs
    char* GetSongName(int song); // the display title (song < 0: the current one)
    char* GetSongArtist(int song); // the display artist
    char* GetSongAlbum(int song); // the display album
    void MUSIC_SelectSong(int count); // descriptive name
    void MUSIC_NextSong(int a, int b); // descriptive name
    void MUSIC_Update();
    int MUSIC_BeatCallback(cController& controller, cMonitorInstance* instance); // monitor callback
    int MUSIC_StartLoopBank();
    void MUSIC_RequestLoopBank();
    int MUSIC_IsTransitioning(); // descriptive name
    void MUSIC_ClearBeatMonitor();
    int MUSIC_GetVolume(); // descriptive name
    int MUSIC_GetDuckToLoops(); // descriptive name
    int MUSIC_GetSEDValue(); // descriptive name
    int MUSIC_GetSongSEDValue(); // the current song's Unknown98
    float MUSIC_GetTimeToNextBeat(); // the time left in the current beat, or 0
    void SetStreamVolume(int value);
    int MUSIC_GetState();
    unsigned long MUSIC_IsCurrentSongActive(); // true when the current song is marked in PlayedSongMask
    void MUSIC_SetState(int value);
    int MUSIC_IsFileLoaded(int force); // 1 when forced or the file load has finished
    int MUSIC_GetFileIndex();

    // The slots at vtable +0x8 and +0x18 that cMusicSys calls on itself; their names aren't known. Slot 1 is pure in
    // retail (_vt$9cMusicSys, 0x4838F8); slots 2-4 are MUSIC_Play, MUSIC_Event and func_002B3BC0.
    virtual int unknownSlot1(cController& controller) = 0;
    virtual void unknownSlot2(const char* name, int unknown1, float* volume, int unknown2);
    virtual void unknownSlot3(int value);
    virtual int unknownSlot4(int value);

    // virtual base pointer (cStreamSys) at 0x000
    /* 0x004 */ cSongConfiguration* mSongConfigurations[64];
    /* 0x104 */ char mBasePath[0x20];
    /* 0x124 */ char SongNames[64][11];
    /* 0x3E4 */ int mNumSongs; // the number of songs stepped through
    /* 0x3E8 */ int mNumActiveSongs;
    /* 0x3EC */ int mNumFESongs; // the ADDTOFE songs; name inferred from the MUSIC_GetNumFESongs linkonce, not an assert
    /* 0x3F0 */ int CurrentSong;
    /* 0x3F4 */ char Unknown3F4[0x4];
    /* 0x3F8 */ unsigned long PlayedSongMask;
    /* 0x400 */ unsigned long Unknown400; // a copy of PlayedSongMask (cSSXAudio::SetActivePlayList)
    /* 0x408 */ tUnknownMusicStream* Unknown408;
    /* 0x40C */ float Unknown40C; // volume fade: step per call,
    /* 0x410 */ float Unknown410; // current volume
    /* 0x414 */ int Unknown414;   // and target
    /* 0x418 */ int Unknown418;
    /* 0x41C */ int Unknown41C;
    /* 0x420 */ int SongGroups[64][5];
    /* 0x920 */ int GroupPlayCounts[5];
    /* 0x934 */ char mDisplaySongName[64][100];
    /* 0x2234 */ char mDisplaySongArtist[64][100];
    /* 0x3B34 */ char mDisplaySongAlbum[64][100];
    /* 0x5434 */ int Unknown5434;
    /* 0x5438 */ int FileHandle;
    /* 0x543C */ int Unknown543C;
    // vtable pointer at 0x5440
};

// The music system (the July 17 prototype's assert names it).
extern cMusicSys* gMusicSys;

// Unnamed (see docs/unnamed_symbols.md): creates music stream 2 in buffer under the play options opts and returns
// its handle. No callers.
int CreateMusicStream(SNDPLAYOPTS* opts, int requests, int priority, char* buffer, int size); // descriptive name

// Inline bodies (their out-of-line copies are in inline/musicsys_2BAC30).
inline void cMusicSys::ClearSongPlaying()
{
    Unknown418 = 0;
}

inline tUnknownMusicStream* cMusicSys::MUSIC_Current()
{
    return Unknown408;
}

// Inline bodies (their out-of-line copies are in inline/musicsys_2BACD8).
inline unsigned long cMusicSys::MUSIC_GetDefaultActiveMap()
{
    return Unknown400;
}

// Inline bodies (their out-of-line copies are in inline/musicsys_2BAC30).
inline int cMusicSys::MUSIC_GetStreamHandle()
{
    if (Unknown408) {
        return Unknown408->GetHandle(); // descriptive name
    }
    return -1;
}

inline int cMusicSys::MUSIC_GetNumSongs()
{
    return mNumSongs;
}

inline int cMusicSys::MUSIC_GetNumActiveSongs()
{
    return mNumActiveSongs;
}

inline int cMusicSys::MUSIC_GetNumFESongs()
{
    return mNumFESongs;
}

inline char* cMusicSys::MUSIC_SongName()
{
    return SongNames[CurrentSong];
}

inline int cMusicSys::MUSIC_GetCurrentSongNum()
{
    return CurrentSong;
}

inline void cMusicSys::MUSIC_SetDelay()
{
    Unknown408->ApplyDelay(this); // descriptive name
}

inline int cMusicSys::IsSongPlaying()
{
    return Unknown418;
}

inline void cMusicSys::MUSIC_StoreDefaultActiveMap() {
    Unknown400 = PlayedSongMask;
}

#endif /* SOUND_MUSICSYS_H */
