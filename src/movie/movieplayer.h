#ifndef MOVIE_MOVIEPLAYER_H
#define MOVIE_MOVIEPLAYER_H

#pragma interface

#include "common.h"
#include "render/graphicsman.h"
#include "shape.h"

namespace RCMP {
struct DECODER;

// The movie library's memory interface (PSP DWARF names; size 0x10). The destructor is its only virtual (the PS2
// and July 17 vtables have one slot), so the vtable pointer follows the members.
struct RCMP_SYSTEM {
    RCMP_SYSTEM();
    virtual ~RCMP_SYSTEM();

    /* 0x0 */ void* AllocMemFunc; // function pointers whose types aren't known
    /* 0x4 */ void* FreeMemFunc;
    /* 0x8 */ int m_DefaultMemDir;
    /* 0xC */ // vtable pointer
};

// A decoded frame (PSP DWARF names; size 0xC).
struct FRAME {
    /* 0x0 */ int m_FrameType; // FRAME_TYPE_ENUM, not defined yet
    /* 0x4 */ SHAPE* m_Shp;    // the frame's image
    /* 0x8 */ char Unknown8[0x4];
};

// The movie library's video driver (the July 17 prototype's name and vtable: slots 2-5 are pure, slot 6 is
// CompleteDraw). SetPosition, SetScale, Draw and ReDraw are the PSP driver's names.
struct VIDEO_DRIVER {
    /* 0x0 */ DECODER* mDecoder;
    /* 0x4 */ // vtable pointer
    virtual ~VIDEO_DRIVER() {} // inline: SSX_VD_PS2_SINGLE_BUFFERD destructor inlines it
    virtual void SetPosition(float x, float y, float z) = 0;
    virtual void SetScale(float x, float y) = 0;
    virtual void Draw(FRAME* frame) = 0; // cMoviePlayer::asyncRender passes the new frame
    virtual void ReDraw() = 0;
    virtual void CompleteDraw();
};
}

class cGraphicsMan;

// EA's movie library. The PSP build's player classes are PspAvPlayer, PspAudioPlayer and PspSonyFrame; no PS2 build
// has their names, so they are named Ps2... here (descriptive).
namespace RCMP {
struct FRAME;
struct DECODER;

// One of the movie stream's chunks (PSP DWARF name; fields not known yet).
struct CHUNK {
    CHUNK();
    /* 0x0 */ int m_UserChunkData;
    /* 0x4 */ int m_DataToDecode;
    /* 0x8 */ int m_DataToDecodeSize;
};
struct STREAMER;

// A video codec's interface (PSP DWARF names; size 0x4, the vtable pointer only). The PS2 vtable has the destructor
// and five pure slots, in the PSP's order Init, GetFrame, GetCurrentFrameNumber, GetFrameRate and ReleaseFrame. Their
// parameters aren't known except ReleaseFrame's, so the others are declared without any.
struct CODEC {
    // Frees through the movie library memory callbacks (inline here; defined after tRealMemFuncs below).
    static void operator delete(void* ptr);

    virtual ~CODEC(); // inline in retail too (defined below, after operator delete)
    virtual int Init(DECODER* decoder, CHUNK* chunk) = 0; // the decoder passes itself and its first chunk
    virtual FRAME* GetFrame(unsigned int frameNumber) = 0;
    virtual unsigned int GetCurrentFrameNumber() = 0;
    virtual float GetFrameRate() = 0;
    virtual void ReleaseFrame(FRAME* frame) = 0;
};

// How a codec reads its input (PSP DWARF names; size 0x10).
typedef void (*GetDataFunc)(DECODER*, STREAMER*, CHUNK**);    // typedef names are made up; the signatures are in
typedef void (*ReleaseDataFunc)(DECODER*, STREAMER*, CHUNK*); // the PS2 constructor's mangled name
struct CODEC_IDATA {
    CODEC_IDATA();
    CODEC_IDATA(STREAMER* streamer, GetDataFunc getData, ReleaseDataFunc releaseData, unsigned int maxFramesOutstanding);
    /* 0x0 */ STREAMER* m_Streamer;
    /* 0x4 */ GetDataFunc m_GetDataFunc;
    /* 0x8 */ ReleaseDataFunc m_ReleaseDataFunc;
    /* 0xC */ unsigned int m_MaxFramesOutstanding;
};

// PSP DWARF names and layout (size 0x1C there; only the members up to m_codec are known).
struct DECODER {
    // Allocation through the movie library memory callbacks (RCMP::rcmp_sys); out of line in the library.
    static void* operator new(unsigned int size);
    static void* operator new[](unsigned int size);
    static void* operator new(unsigned int size, const char* name, int align, int offset, int flags);
    static void* operator new[](unsigned int size, const char* name, int align, int offset, int flags);
    static void* operator new(unsigned int size, void* ptr);
    static void* operator new[](unsigned int size, void* ptr);
    static void operator delete(void* ptr);
    static void operator delete[](void* ptr);

    DECODER(const CODEC_IDATA* idata);
    virtual ~DECODER();
    void FreeChosenCodec(); // frees m_codec
    void ReleaseFrame(FRAME* frame);
    // Wrappers around the codec's slots of the same names (unnamed on the PS2; named by those slots).
    FRAME* GetFrame(unsigned int frameNumber);
    unsigned int GetCurrentFrameNumber();
    void ReleaseChunk(CHUNK* chunk); // hands the chunk back through m_IData's release callback
    CHUNK* GetChunk(); // the chunk read ahead, or the next one from the data callback
    CODEC_IDATA* GetCodecIData();
    bool HasCodec(); // whether m_codec is set
    // Sets the codec and the first chunk it reads, then starts the codec on this decoder.
    int ChooseCodec(CODEC* codec, CHUNK* chunk);

    /* 0x00 */ CHUNK* m_FirstChunk;
    /* 0x04 */ CODEC_IDATA m_IData;
    /* 0x14 */ CODEC* m_codec;
    /* 0x18 */ // vtable pointer
};

// A millisecond timer the player allocates (PSP DWARF: PspMsTimer, 0x18 bytes; the PS2 name is from the symbol of
// Update). Fields by offset.
struct AV_MS_TIMER {
    void Update();
    /* 0x00 */ unsigned int Unknown0; // TIMER_gettick at start-up
    /* 0x04 */ char Unknown4[0x4];
    /* 0x08 */ unsigned long Unknown8; // elapsed ticks (64-bit: long on the EE)
    /* 0x10 */ unsigned int Unknown10; // the speed (0x1000 is normal)
    /* 0x14 */ char Unknown14[0x4];
};

// The movie's audio player (the PSP build calls it PspAudioPlayer; the PS2 name isn't known). The PS2 build plays it through
// an SND tap stream, so its layout is its own (size 0x14; the PSP's is 0xB0). CreateAudio builds one and
// DestroyAudio is its destructor.
class Ps2AudioPlayer {
public:
    bool IsAudioFinished();

    /* 0x00 */ float mSpeed;          // 1.0 from CreateAudio (the PSP's member at 0 is mSpeed too)
    /* 0x04 */ void* mSoundBuffer;    // the stream's buffer, freed through rcmp_sys
    /* 0x08 */ char Unknown08[0x4];
    /* 0x0C */ int Stream;            // the SND stream
    /* 0x10 */ int Request;           // the stream request queued by CreateAudio
};

class AV_SUBTITLE;
class AV_SUBTITLE_ARRAY;

// The movie player (the PSP build calls it PspAvPlayer; the PS2 name isn't known).
class Ps2AvPlayer {
public:
    // Allocates through the movie library's memory callbacks (inline in the PSP build too).
    static void* operator new(unsigned int size);
    // The PSP build's last two arguments are nested enums whose names aren't known. The PS2 build has a
    // second constructor for a movie with its own audio file.
    Ps2AvPlayer(const char* videoFile, int videoBufferSize, int preload, int noSound);
    Ps2AvPlayer(const char* videoFile, int videoBufferSize, const char* audioFile, int audioBufferSize,
                int preload, int noSound);
    // The PS2 also has constructors that take the extra arguments Init does (the two unknowns the other
    // constructors pass as 0); the second defaults preload to 2.
    Ps2AvPlayer(const char* videoFile, int unknown1, int videoBufferSize, const char* audioFile, int unknown2,
                int audioBufferSize, int preload, int noSound);
    Ps2AvPlayer(const char* videoFile, int unknown1, int videoBufferSize, const char* audioFile, int unknown2,
                int audioBufferSize, int noSound);
    ~Ps2AvPlayer();
    static void operator delete(void* ptr);
    FRAME* GetFirstFrame(unsigned int flags, int timeout);
    DECODER* GetDecoder() const { return mDecoder; }
    int Pause();
    int UnPause();
    // Sets the playback speed (0x1000 is normal, capped at 0x4000); unnamed on the PS2, named by the PSP.
    int SetSpeed(unsigned int speed);
    bool IsTimeForDecode();
    bool IsAudioFinished();
    // The playback time in ms, kept in step with the audio stream (PSP name).
    unsigned int SyncedAudioTime();
    // Unnamed (SetVolume): sets the audio stream's volume; 0 when the movie has no audio.
    int SetVolume(int volume);
    float GetGoalFrame() const { return mGoalFrame; }
    FRAME* GetFrame(float frame);
    void SetSubtitle(AV_SUBTITLE_ARRAY* SubtitleArray);
    // The subtitle for the current frame (the goal frame before the first decode); 0 without subtitles.
    AV_SUBTITLE* GetSubtitle();
    // Unnamed (Init): the PSP's Init(video, size, preload, noSound) with extra arguments the constructors
    // pass as 0 (a second file and buffer for the audio).
    void Init(const char* videoFile, int unknown1, int videoBufferSize, const char* audioFile, int unknown2,
                       int audioBufferSize, int preload, int noSound);

    /* 0x00 */ Ps2AudioPlayer* Unknown00; // the movie audio player (IsAudioFinished asks it whether it has finished)
    /* 0x04 */ void* Unknown04; // freed through rcmp_sys by the destructor
    /* 0x08 */ void* Unknown08; // likewise
    /* 0x0C */ const char* Unknown0C; // the video file (or data)
    /* 0x10 */ const char* Unknown10; // the audio file (or data)
    /* 0x14 */ int Unknown14; // non-zero when Unknown34 is a stream too
    /* 0x18 */ int Unknown18; // how the sources are read: 0 streamed, 1 loaded first, 2 from memory
    /* 0x1C */ int Unknown1C; // when zero, GetFirstFrame makes the audio stream
    /* 0x20 */ void* Unknown20; // a buffer the destructor frees through the memory callbacks FILESYS_getopts fills in
    /* 0x24 */ int Unknown24; // an async file handle; Unknown20 receives its data
    /* 0x28 */ void* Unknown28; // likewise
    /* 0x2C */ int Unknown2C; // likewise for Unknown28
    /* 0x30 */ int Unknown30; // a stream handle (STREAM_destroy)
    /* 0x34 */ int Unknown34; // likewise
    /* 0x38 */ int Unknown38; // what STREAM_queuemem returned for Unknown20
    /* 0x3C */ int Unknown3C; // likewise for Unknown28 (the first one's when Unknown14 is 0)
    /* 0x40 */ unsigned int Unknown40; // GetFirstFrame's timeout argument
    /* 0x44 */ unsigned int mCurrentFrame; // the decoder's current frame number after GetFrame (no source name)
    /* 0x48 */ float mGoalFrame;
    /* 0x4C */ unsigned int Unknown4C; // the timer's elapsed time, in milliseconds, at start-up
    /* 0x50 */ int Unknown50;
    /* 0x54 */ int Unknown54; // whether the audio stream was set up
    /* 0x58 */ int Unknown58;
    /* 0x5C */ AV_MS_TIMER* Unknown5C; // freed through rcmp_sys by the destructor
    /* 0x60 */ int Unknown60; // cleared by the constructors before the init call
    /* 0x64 */ DECODER* mDecoder;
    /* 0x68 */ char Unknown68[0x8];
    /* 0x70 */ AV_SUBTITLE_ARRAY* mSubtitleArray;
    /* 0x74 */ FRAME* mFrame; // the frame GetFrame decoded (no source name)
};

// Makes the Sony MPEG codec (named like the other platforms' MAD_CODEC_create and VP6_CODEC_create).
CODEC* PS2_SONY_CODEC_create();
VIDEO_DRIVER* SSX_VD_create(DECODER* decoder, FRAME* frame, cGraphicsMan* graphics, eGMDrawLayer layer);
}

// Builds the audio player in mem: a tap stream on the given source with one request queued (names descriptive).
RCMP::Ps2AudioPlayer* CreateAudio(RCMP::Ps2AudioPlayer* self, int tap, int requestId);
// The audio player's destructor: destroys the stream, frees the buffer, and frees the player when bit 0 of the
// flags is set (descriptive name).
void DestroyAudio(RCMP::Ps2AudioPlayer* self, int flags);

// How a movie is played (PSP layout; PS2 bools are 4 bytes). Size 0x24 on PS2.
struct tMoviePlayOptions {
    void SetDefaults();

    /* 0x00 */ const char* sVideoFileName;
    /* 0x04 */ const char* sAudioFileName;
    /* 0x08 */ bool bSoundOn;
    /* 0x0C */ bool bFullScreen;
    /* 0x10 */ bool bPreLoad;
    /* 0x14 */ bool bSoftware;
    /* 0x18 */ int iMemType;
    /* 0x1C */ int iDrawLayer;
    /* 0x20 */ float fPlaySpeed;
};

// The memory hooks the movie library allocates through. The PSP build has no name for the global.
struct tRealMemFuncs {
    /* 0x0 */ void* (*Alloc)(const char* name, int size, int align, int offset, int flags);
    /* 0x4 */ bool (*Free)(void* ptr); // bool in On Tour's DWARF (RCMP_SYSTEM::FreeMemFunc)
    /* 0x8 */ int Unknown8; // set to 0x400
};

// RCMP::rcmp_sys (NASCAR 2005 symbols): the library system object; its first 0xC bytes are the memory callbacks,
// the vtable pointer is at 0xC (RCMP_SYSTEM::RCMP_SYSTEM). Declared with the callback type only.
namespace RCMP {
extern tRealMemFuncs rcmp_sys;
}
extern char D_004A2E98[];  // the empty allocation name (an array: movieplayer.cpp defines it)

inline void RCMP::CODEC::operator delete(void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}

// Its one out-of-line copy follows the movie code (0x0042E278).
inline RCMP::CODEC::~CODEC()
{
}

inline void RCMP::Ps2AvPlayer::operator delete(void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}

inline void* RCMP::Ps2AvPlayer::operator new(unsigned int size)
{
    return RCMP::rcmp_sys.Alloc(D_004A2E98, size, 0, 0, RCMP::rcmp_sys.Unknown8);
}

// Plays an FMV. Only the members used by decompiled code are declared.
class cMoviePlayer {
public:
    cMoviePlayer();
    ~cMoviePlayer();
    // Opens the movie; false if it can't be played.
    bool init(tMoviePlayOptions& options);
    bool init(const char* videoFile); // with the default options
    void purge();
    static void* SSXAllocMemFunc(const char* name, int size, int align, int offset, int flags);
    static void SSXFreeMemFunc(void* ptr);
    void startPlay();
    void syncPlay();
    bool asyncPlay();
    void asyncUpdate();
    void asyncPause();
    void asyncResume();
    void asyncRender(bool skip);
    bool isAsyncPaused() const { return mbPaused; }
    void SetSSXREALDefaults();

    /* 0x00 */ bool mbMovieFinished;
    /* 0x04 */ bool mbReDraw;
    /* 0x08 */ bool mbPaused;
    /* 0x0C */ RCMP::FRAME* mpCurrFrame;
    /* 0x10 */ float m_fSpeed;
    /* 0x14 */ tMoviePlayOptions m_PlayOp;
    /* 0x38 */ RCMP::Ps2AvPlayer* m_pPlayer; // the AV player
    /* 0x3C */ RCMP::VIDEO_DRIVER* m_pVd;
    /* 0x40 */ bool mbNewFrame;

    static int m_isPlaying; // movies started
};

// Unnamed (src/decoder/cmn/rcmpbase): the decoder's codec's frame rate, 0 without a codec.
float GetFrameRate(RCMP::DECODER* decoder);

namespace RCMP {
// Whether a stream block's tag is one of the PS2 codec's chunks, "MPCh" or "MPCd"
// (decoder/ps2/rcmp_ps2_sony_codec_chunk_types).
int PS2_SONY_CODEC_is_chunk_for_codec(unsigned int tag);
}

extern "C" {
// The MPEG header reader (unnamed): points the bit buffer at data, and reads the headers up to the first picture.
void Initialize_Buffer(int data);
int Get_Hdr(void);
}

#endif /* MOVIE_MOVIEPLAYER_H */
