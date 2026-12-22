#include "common.h"
#include "movie/movieplayer.h"
#include "realmem.h"
#include "render/graphicsman.h"
#include "synctask.h"
#include "thread.h"
#include "confman/cfm_sav.h"

// The empty allocation name of the header's inline allocator (an array, so its code addresses it absolutely).
char D_004A2E98[] = "";
#ifdef SKIP_ASM
// The asm build leaves it to the linker (retail's word here is 0).
int cMoviePlayer::m_isPlaying = 0;
#endif
#ifndef VERSION_US
// PAL's startPlay passes -0.0f (with two 0.0f) to the video driver's first virtual; its .sdata word follows
// m_isPlaying (0x004A27FC in PAL v1.00), which the asm build leaves to the linker.
float D_EU_004A2800 __attribute__((aligned(8))) = -0.0f;
#endif

INCLUDE_ASM("movie/movieplayer", SetDefaults__17tMoviePlayOptions);
#ifdef SKIP_ASM
void tMoviePlayOptions::SetDefaults()
{
    sVideoFileName = 0;
    sAudioFileName = 0;
    bFullScreen = false;
    bSoundOn = false;
    bPreLoad = false;
    bSoftware = false;
    fPlaySpeed = 1.0f;
    iDrawLayer = GM_DRAWLAYER_OVERLAY16;
    iMemType = 0;
}
#endif

INCLUDE_ASM("movie/movieplayer", __12cMoviePlayer);
#ifdef SKIP_ASM
cMoviePlayer::cMoviePlayer()
{
    SetSSXREALDefaults();
    m_PlayOp.SetDefaults();
    m_pPlayer = 0;
    m_pVd = 0;
    m_fSpeed = m_PlayOp.fPlaySpeed;
    mpCurrFrame = 0;
    mbNewFrame = false;
    mbPaused = false;
}
#endif

INCLUDE_ASM("movie/movieplayer", _$_12cMoviePlayer);
#ifdef SKIP_ASM
cMoviePlayer::~cMoviePlayer()
{
    purge();
}
#endif

INCLUDE_ASM("movie/movieplayer", init__12cMoviePlayerPCc);
#ifdef SKIP_ASM
bool cMoviePlayer::init(const char* videoFile)
{
    purge();
    tMoviePlayOptions options;
    options.SetDefaults();
    options.sVideoFileName = videoFile;
    return init(options);
}
#endif

INCLUDE_ASM("movie/movieplayer", init__12cMoviePlayerR17tMoviePlayOptions);
#ifdef SKIP_ASM
bool cMoviePlayer::init(tMoviePlayOptions& playOp)
{
    purge();
    m_PlayOp = playOp;
    bool preload = false;
    bool noSound = true;
    if (m_PlayOp.bPreLoad) {
        preload = true;
    }
    if (m_PlayOp.bSoundOn) {
        noSound = false;
    }
    m_fSpeed = m_PlayOp.fPlaySpeed;
    if (m_PlayOp.sAudioFileName && *m_PlayOp.sAudioFileName) {
        m_pPlayer = new RCMP::Ps2AvPlayer(m_PlayOp.sVideoFileName, 0x60000, m_PlayOp.sAudioFileName, 0x20000,
                                          preload, noSound);
    } else {
        m_pPlayer = new RCMP::Ps2AvPlayer(m_PlayOp.sVideoFileName, 0x80000, preload, noSound);
    }
    return true;
}
#endif

INCLUDE_ASM("movie/movieplayer", purge__12cMoviePlayer);
#ifdef SKIP_ASM
// Closes the movie: hands back the frame, then frees the video driver and the AV player.
void cMoviePlayer::purge()
{
    if (m_pPlayer != 0 && m_pVd != 0) {
        GrMan->FlushRenderer();
    }
    if (mbNewFrame && mpCurrFrame != 0) {
        m_pPlayer->GetDecoder()->ReleaseFrame(mpCurrFrame);
    }
    if (m_pVd != 0) {
        delete m_pVd;
        m_pVd = 0;
        m_isPlaying--;
    }
    if (m_pPlayer != 0) {
        delete m_pPlayer;
        m_pPlayer = 0;
    }
    mbMovieFinished = false;
    mbReDraw = false;
    mbPaused = false;
    mpCurrFrame = 0;
    mbNewFrame = false;
}
#endif

INCLUDE_ASM("movie/movieplayer", startPlay__12cMoviePlayer);
#ifdef SKIP_ASM
// Fetches the first frame and creates the video driver for it, with playback paused meanwhile.
void cMoviePlayer::startPlay()
{
    mbMovieFinished = false;
    mbReDraw = false;
    mpCurrFrame = 0;
    mpCurrFrame = m_pPlayer->GetFirstFrame(1, 33);
    mbNewFrame = true;
    m_pPlayer->Pause();
    m_pVd = RCMP::SSX_VD_create(m_pPlayer->GetDecoder(), mpCurrFrame, GrMan,
                                static_cast<eGMDrawLayer>(m_PlayOp.iDrawLayer));
    m_pPlayer->UnPause();
    m_isPlaying++;
}
#endif

INCLUDE_ASM("movie/movieplayer", syncPlay__12cMoviePlayer);
#ifdef SKIP_ASM
// Plays the whole movie, returning once it has finished.
void cMoviePlayer::syncPlay()
{
    if (m_pPlayer == 0) {
        return;
    }
    startPlay();
    do {
        if (mbReDraw) {
            m_pVd->ReDraw();
        } else {
            m_pVd->Draw(mpCurrFrame);
        }
        GrMan->DrawFrame();
        SYNCTASK_run(0);
        THREAD_yield(0);
        if (m_pPlayer->IsTimeForDecode()) {
            m_pVd->CompleteDraw();
            mpCurrFrame = m_pPlayer->GetFrame(m_pPlayer->GetGoalFrame());
            mbReDraw = false;
        } else {
            mbReDraw = true;
        }
        if (mpCurrFrame == 0) {
            mbReDraw = true;
            mbMovieFinished = m_pPlayer->IsAudioFinished();
        }
    } while (!mbMovieFinished);
    mbNewFrame = false;
}
#endif

INCLUDE_ASM("movie/movieplayer", asyncPlay__12cMoviePlayer);
#ifdef SKIP_ASM
// Starts playback if a movie is open.
bool cMoviePlayer::asyncPlay()
{
    if (m_pPlayer == 0) {
        return false;
    }
    startPlay();
    return true;
}
#endif

INCLUDE_ASM("movie/movieplayer", asyncRender__12cMoviePlayerb);
#ifdef SKIP_ASM
// Draws the current frame if there is a new one to show; otherwise redraws.
void cMoviePlayer::asyncRender(bool redraw)
{
    if (m_pPlayer != 0 && m_pVd != 0) {
        if (redraw || mbPaused || (!mbNewFrame && mbReDraw) || mbMovieFinished) {
            m_pVd->ReDraw();
        } else {
            m_pVd->Draw(mpCurrFrame);
            mbNewFrame = false;
        }
    }
}
#endif

INCLUDE_ASM("movie/movieplayer", asyncUpdate__12cMoviePlayer);
#ifdef SKIP_ASM
// Decodes the next frame when it's due. With no frame left, the movie ends once the audio has.
void cMoviePlayer::asyncUpdate()
{
    if (!mbNewFrame && m_pPlayer->IsTimeForDecode()) {
        m_pVd->CompleteDraw();
        mpCurrFrame = m_pPlayer->GetFrame(m_pPlayer->GetGoalFrame());
        mbNewFrame = true;
        mbReDraw = false;
    } else {
        mbReDraw = true;
    }
    if (mpCurrFrame == 0 && !mbMovieFinished) {
        mbNewFrame = false;
        mbReDraw = true;
        mbMovieFinished = m_pPlayer->IsAudioFinished();
    }
}
#endif

INCLUDE_ASM("movie/movieplayer", asyncPause__12cMoviePlayer);
#ifdef SKIP_ASM
void cMoviePlayer::asyncPause()
{
    if (m_pPlayer != 0 && m_pVd != 0 && !mbMovieFinished && !mbPaused) {
        m_pPlayer->Pause();
        mbPaused = true;
    }
}
#endif

INCLUDE_ASM("movie/movieplayer", asyncResume__12cMoviePlayer);
#ifdef SKIP_ASM
void cMoviePlayer::asyncResume()
{
    if (m_pPlayer != 0 && m_pVd != 0 && !mbMovieFinished && mbPaused) {
        m_pPlayer->UnPause();
        mbPaused = false;
    }
}
#endif

INCLUDE_ASM("movie/movieplayer", SetSSXREALDefaults__12cMoviePlayer);
#ifdef SKIP_ASM
// Points the movie library's memory hooks at the player's allocators.
void cMoviePlayer::SetSSXREALDefaults()
{
    RCMP::rcmp_sys.Alloc = SSXAllocMemFunc;
    // The hook returns bool (On Tour's DWARF); this build's callback returns what MEM_free leaves in v0.
    RCMP::rcmp_sys.Free = reinterpret_cast<bool (*)(void*)>(SSXFreeMemFunc);
    RCMP::rcmp_sys.m_DefaultMemDir = 0x400;
}
#endif

INCLUDE_ASM("movie/movieplayer", SSXAllocMemFunc__12cMoviePlayerPCciiii);
#ifdef SKIP_ASM
// The movie library's allocation callback. Blocks are aligned to at least 64 bytes.
void* cMoviePlayer::SSXAllocMemFunc(const char* name, int size, int align, int offset, int flags)
{
    if (align < 64) {
        align = 64;
    }
    return MEM_allocalign(name, size, align, offset, flags);
}
#endif

INCLUDE_ASM("movie/movieplayer", SSXFreeMemFunc__12cMoviePlayerPv);
#ifdef SKIP_ASM
// The movie library's free callback.
void cMoviePlayer::SSXFreeMemFunc(void* ptr)
{
    MEM_free(ptr);
}
#endif

INCLUDE_ASM("movie/movieplayer", func_00253B18__FPCce);
#ifdef SKIP_ASM
// A varargs function that only returns its first argument (probably a compiled-out log call).
const char* func_00253B18(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("movie/movieplayer", func_00253B58);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours. Its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("movie/movieplayer", func_00254330);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif
