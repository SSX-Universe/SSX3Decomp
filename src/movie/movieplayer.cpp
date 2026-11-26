#include "common.h"
#include "movie/movieplayer.h"
#include "realmem.h"

INCLUDE_ASM("movie/movieplayer", purge__12cMoviePlayer);

INCLUDE_ASM("movie/movieplayer", startPlay__12cMoviePlayer);

INCLUDE_ASM("movie/movieplayer", syncPlay__12cMoviePlayer);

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

INCLUDE_ASM("movie/movieplayer", asyncUpdate__12cMoviePlayer);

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
    gRealMemFuncs.Alloc = SSXAllocMemFunc;
    gRealMemFuncs.Free = SSXFreeMemFunc;
    gRealMemFuncs.Unknown8 = 0x400;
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

INCLUDE_ASM("movie/movieplayer", func_00253B18);

INCLUDE_ASM("movie/movieplayer", func_00253B58);

INCLUDE_ASM("movie/movieplayer", func_00254330);
