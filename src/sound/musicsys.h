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

struct tPathPlayer;
// Returns the gMusicStreamSlots entry for a PATH_getplayer result (sound/soundsys; sound/pathxsnd.h has the type).
tPathPlayer* getMusicStreamSlot(int index);

// Removes an owner's music bank (unnamed; sound/soundsys). It is a C function: a .c unit calls it too.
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

// The object cMusicSys keeps at 0x408 (mSongInstance; the allocation tag is "SongInstance").
struct cMusicStream {
    cMusicStream(const char* path, const char* name, cSongConfiguration* song, cMonitor* monitor,
                        signed char volume, float* volControl, int bank, int load);
    ~cMusicStream();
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
    int GetRandomBank(); // a random number below Song->mNumBankData
    int GetRandomPhraseOffset(); // descriptive name
    int GetPosition();
    int GetStatus(SNDSTREAMSTATUS* overhead); // descriptive name
    void GetRequestStatus(SNDREQUESTSTATUS* status); // descriptive name
    float GetCurrentTime(); // the request's current time, or 0
    float GetTimeToEnd(); // the request's time to end, or GetBarLength()
    float GetBeatLength(); // the length of a beat in ms
    float GetBarLength(); // GetBeatLength() times the song's mBeatsPerMeasure and mMeasuresPerBar
    float GetTimeRemaining(); // descriptive name
    float GetTimeToNextBeat(); // the time left in the current beat
    int GetCurrentBeat(); // the current beat number
    // Copies the system's delay settings into the stream (sound/musicsys).
    void ApplyDelay(cMusicSys* sys); // descriptive name
    void SetVolume(signed char value) { mVolume = value; } // descriptive name
    int GetDuckToLoops(); // Song->Unknown94
    int GetSEDValue(); // Song->mSEDValue

    /* 0x00 */ cSongConfiguration* Song;
    /* 0x04 */ SNDPLAYOPTS mPlayOpts; // the bank manager's play options when constructed, passed to both streams; descriptive name
    /* 0x1C */ int mHandle;           // the MUSDATA stream (July 17 assert name)
    /* 0x20 */ int mLoopHandle;         // the LOOPDATA stream; descriptive name
    /* 0x24 */ char* mpStreamBuffer; // descriptive name
    /* 0x28 */ char* mpOverlayBuffer; // descriptive name
    /* 0x2C */ int mStreamsCreated; // set once Start has created the streams; descriptive name
    /* 0x30 */ int mPendingEvent; // SendEvent's event until the streams exist, or -1; descriptive name
    /* 0x34 */ int mBank; // the stream's bank; descriptive name
    /* 0x38 */ int mLoopBankState; // 1 while the loop bank loads (MUSIC_LoadLoopBank), 2 once in the loop stream; descriptive name
    /* 0x3C */ float* mpVolControl; // descriptive name
    /* 0x40 */ signed char mVolume; // descriptive name
    /* 0x41 */ char Unknown41[0x3];
    /* 0x44 */ int mLowpass; // descriptive name
    /* 0x48 */ int mFadingOut; // descriptive name
    /* 0x4C */ int mTransitioning; // what MUSIC_IsTransitioning returns; descriptive name
    /* 0x50 */ int mLoopBankRequested; // descriptive name
    /* 0x54 */ int mLoopEnabled; // descriptive name
    /* 0x58 */ int mState; // what MUSIC_GetState returns (SetStreamVolume sets it); descriptive name
    /* 0x5C */ int mHoldEvents; // while set, SendEvent drops events that aren't forced (MUSIC_SetState); descriptive name
    /* 0x60 */ char mBigPath[0x64]; // the music .big's path plus the song's folder; descriptive name
};

// Allocates a stream and constructs it (sound/musicsys).
cMusicStream* NewSongInstance(const char* path, const char* name, cSongConfiguration* song, cMonitor* monitor, // descriptive name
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
    void MUSIC_StoreDefaultActiveMap(); // saves PlayedSongMask into mDefaultActiveMap
    int MUSIC_GetStreamHandle(); // -1 without a stream
    // Inline in the original (July 17 .gnu.linkonce.t copies); retail emits them out of line.
    cMusicStream* MUSIC_Current();
    int MUSIC_GetNumSongs();
    int MUSIC_GetNumActiveSongs();
    int MUSIC_GetNumFESongs();
    int MUSIC_GetCurrentSongNum();
    int IsSongPlaying();
    unsigned long MUSIC_GetDefaultActiveMap();
    void ClearSongPlaying(); // clears mSongPlaying (what IsSongPlaying returns)

    void MUSIC_Pause(); // descriptive name
    void MUSIC_Start(const char* name, int bank, int load); // descriptive name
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
    void MUSIC_QueueBeat(cMusicStream* stream);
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
    // Monitor callback. On the PS2 the monitor passes only the instance (cMonitorInstance::Update; the PSP's callback
    // type also has a cController&); it goes on to slot 1.
    int MUSIC_BeatCallback(cMonitorInstance* instance);
    int MUSIC_StartLoopBank();
    void MUSIC_RequestLoopBank();
    int MUSIC_IsTransitioning(); // descriptive name
    void MUSIC_ClearBeatMonitor();
    int MUSIC_GetVolume(); // descriptive name
    int MUSIC_GetDuckToLoops(); // descriptive name
    int MUSIC_GetSEDValue(); // descriptive name
    int MUSIC_GetSongSEDValue(); // the current song's mSEDValue
    float MUSIC_GetTimeToNextBeat(); // the time left in the current beat, or 0
    void SetStreamVolume(int value);
    int MUSIC_GetState();
    unsigned long MUSIC_IsCurrentSongActive(); // true when the current song is marked in PlayedSongMask
    void MUSIC_SetState(int value);
    int MUSIC_IsFileLoaded(int force); // 1 when forced or the file load has finished
    // July 17 name (assert gMusicSys->GetMPFFile() != NULL; the July 17 copy sits after MUSIC_IsFileLoaded too).
    int GetMPFFile();

    // Slot 1 is pure in retail (_vt$9cMusicSys, 0x4838F8); cSSXAudio fills it (descriptive name).
    virtual int MusicBeatCallback(cMonitorInstance* cue) = 0;
    // Starts a song under its own play-options level with the volume control (descriptive name).
    virtual void MUSIC_Play(const char* name, int bank, float* volControl, int load);
    virtual void MUSIC_Event(int value);
    virtual int MUSIC_EventIfChanged(int value); // descriptive name: calls MUSIC_Event when the value changes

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
    // descriptive name, from the July 17 MUSIC_GetDefaultActiveMap/MUSIC_StoreDefaultActiveMap
    /* 0x400 */ unsigned long mDefaultActiveMap; // a copy of PlayedSongMask (cSSXAudio::SetActivePlayList)
    /* 0x408 */ cMusicStream* mSongInstance; // July 17 assert name
    /* 0x40C */ float mFadeStep; // volume fade: step per call; descriptive name
    /* 0x410 */ float mFadeVolume; // current volume; descriptive name
    /* 0x414 */ int mFadeTarget;   // and target; descriptive name
    /* 0x418 */ int mSongPlaying; // descriptive name, from the July 17 IsSongPlaying
    /* 0x41C */ int mLastEvent; // descriptive name
    /* 0x420 */ int SongGroups[64][5];
    /* 0x920 */ int GroupPlayCounts[5];
    /* 0x934 */ char mDisplaySongName[64][100];
    /* 0x2234 */ char mDisplaySongArtist[64][100];
    /* 0x3B34 */ char mDisplaySongAlbum[64][100];
    /* 0x5434 */ int mMPFFile; // the "MPF data file" buffer (descriptive name, from GetMPFFile)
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
    mSongPlaying = 0;
}

inline cMusicStream* cMusicSys::MUSIC_Current()
{
    return mSongInstance;
}

// Inline bodies (their out-of-line copies are in inline/musicsys_2BACD8).
inline unsigned long cMusicSys::MUSIC_GetDefaultActiveMap()
{
    return mDefaultActiveMap;
}

// Inline bodies (their out-of-line copies are in inline/musicsys_2BAC30).
inline int cMusicSys::MUSIC_GetStreamHandle()
{
    if (mSongInstance) {
        return mSongInstance->GetHandle(); // descriptive name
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
    mSongInstance->ApplyDelay(this); // descriptive name
}

inline int cMusicSys::IsSongPlaying()
{
    return mSongPlaying;
}

inline void cMusicSys::MUSIC_StoreDefaultActiveMap() {
    mDefaultActiveMap = PlayedSongMask;
}

// The trigger settings file's path (sound/musicsys; see docs/unnamed_symbols.md).
extern const char* kpTriggerInfoFilename;

#endif /* SOUND_MUSICSYS_H */
