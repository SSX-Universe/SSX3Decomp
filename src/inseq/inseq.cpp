#include "common.h"
#include "inseq/inseq.h"
#include "inseq/scriptplayermain.h"

INCLUDE_ASM("inseq/inseq", func_002722E0);

INCLUDE_ASM("inseq/inseq", func_00272308);

INCLUDE_ASM("inseq/inseq", func_002723A8);

INCLUDE_ASM("inseq/inseq", func_00272488);

INCLUDE_ASM("inseq/inseq", func_002724C8);

INCLUDE_ASM("inseq/inseq", func_002724E8);

INCLUDE_ASM("inseq/inseq", func_00272510);

INCLUDE_ASM("inseq/inseq", func_00272530);

INCLUDE_ASM("inseq/inseq", func_00272550);

INCLUDE_ASM("inseq/inseq", func_00272570);

INCLUDE_ASM("inseq/inseq", func_002725B8);

INCLUDE_ASM("inseq/inseq", func_002725F0);

INCLUDE_ASM("inseq/inseq", func_00272680);

INCLUDE_ASM("inseq/inseq", func_002726A8);

INCLUDE_ASM("inseq/inseq", __6cInSeqPcUiiP10cInSeqComm);

INCLUDE_ASM("inseq/inseq", func_002728D0);

INCLUDE_ASM("inseq/inseq", func_002728F8);

INCLUDE_ASM("inseq/inseq", func_00272938);

INCLUDE_ASM("inseq/inseq", func_002729A8);

INCLUDE_ASM("inseq/inseq", func_00272A50);

INCLUDE_ASM("inseq/inseq", func_00272AA0);

INCLUDE_ASM("inseq/inseq", Play__6cInSeqib);
#ifdef SKIP_ASM
void cInSeq::Play(int playerID, bool loopScript)
{
    GetPlayer(playerID)->Play(loopScript);
}
#endif

INCLUDE_ASM("inseq/inseq", func_00272B00);

INCLUDE_ASM("inseq/inseq", Stop__6cInSeqi);
#ifdef SKIP_ASM
void cInSeq::Stop(int playerID)
{
    GetPlayer(playerID)->Stop();
}
#endif

INCLUDE_ASM("inseq/inseq", func_00272B80);

INCLUDE_ASM("inseq/inseq", func_00272BD0);

INCLUDE_ASM("inseq/inseq", func_00272BF8);

INCLUDE_ASM("inseq/inseq", func_00272C48);

INCLUDE_ASM("inseq/inseq", func_00272C70);

INCLUDE_ASM("inseq/inseq", GetPlayer__6cInSeqi);
#ifdef SKIP_ASM
// A slot with no script data has no player.
cScriptPlayerMain* cInSeq::GetPlayer(int playerID)
{
    tScriptMainNode* node = &mpScriptHeap[playerID];
    return node->script.mpData != 0 ? &node->script : 0;
}
#endif

INCLUDE_ASM("inseq/inseq", func_00272CE0);

INCLUDE_ASM("inseq/inseq", func_00272D00);

INCLUDE_ASM("inseq/inseq", func_00272D20);

INCLUDE_ASM("inseq/inseq", func_00272D40);

INCLUDE_ASM("inseq/inseq", func_00272D68);

INCLUDE_ASM("inseq/inseq", func_00272DA0);

INCLUDE_ASM("inseq/inseq", func_00272DF0);

INCLUDE_ASM("inseq/inseq", func_00272EC0);

INCLUDE_ASM("inseq/inseq", func_00272F28);

INCLUDE_ASM("inseq/inseq", func_00273040);

INCLUDE_ASM("inseq/inseq", func_002730C0);

INCLUDE_ASM("inseq/inseq", func_00273140);

INCLUDE_ASM("inseq/inseq", func_00273180);

INCLUDE_ASM("inseq/inseq", func_002731B8);

INCLUDE_ASM("inseq/inseq", func_00273208);

INCLUDE_ASM("inseq/inseq", func_002732C8);

INCLUDE_ASM("inseq/inseq", func_00273330);

INCLUDE_ASM("inseq/inseq", func_002733E0);

INCLUDE_ASM("inseq/inseq", func_00273418);

INCLUDE_ASM("inseq/inseq", func_00273468);

INCLUDE_ASM("inseq/inseq", func_002734A8);

INCLUDE_ASM("inseq/inseq", func_002734E0);

INCLUDE_ASM("inseq/inseq", func_00273530);

INCLUDE_ASM("inseq/inseq", func_00273630);

INCLUDE_ASM("inseq/inseq", func_00273698);

INCLUDE_ASM("inseq/inseq", func_002737E0);

INCLUDE_ASM("inseq/inseq", func_00273860);

INCLUDE_ASM("inseq/inseq", func_002738F8);

INCLUDE_ASM("inseq/inseq", func_00273938);

INCLUDE_ASM("inseq/inseq", func_00273970);

INCLUDE_ASM("inseq/inseq", func_002739B8);

INCLUDE_ASM("inseq/inseq", func_00273A00);

INCLUDE_ASM("inseq/inseq", func_00273A60);

INCLUDE_ASM("inseq/inseq", func_00273AA8);

INCLUDE_ASM("inseq/inseq", func_00273D20);

INCLUDE_ASM("inseq/inseq", func_00273DC0);

INCLUDE_ASM("inseq/inseq", func_00273F68);

INCLUDE_ASM("inseq/inseq", func_00274100);

INCLUDE_ASM("inseq/inseq", func_00274230);

INCLUDE_ASM("inseq/inseq", SetEntityComm__19cScriptPlayerEntityP16cInSeqCommEntity);

INCLUDE_ASM("inseq/inseq", func_002742C8);

INCLUDE_ASM("inseq/inseq", func_002742E0);

INCLUDE_ASM("inseq/inseq", func_00274318);

INCLUDE_ASM("inseq/inseq", func_00274348);

INCLUDE_ASM("inseq/inseq", func_00274358);

INCLUDE_ASM("inseq/inseq", func_00274380);

INCLUDE_ASM("inseq/inseq", func_00274388);

INCLUDE_ASM("inseq/inseq", func_00274398);

INCLUDE_ASM("inseq/inseq", func_002743A0);

INCLUDE_ASM("inseq/inseq", func_002743B0);

INCLUDE_ASM("inseq/inseq", func_002743C0);

INCLUDE_ASM("inseq/inseq", func_002743C8);

INCLUDE_ASM("inseq/inseq", func_002743D8);

INCLUDE_ASM("inseq/inseq", func_002743E8);

INCLUDE_ASM("inseq/inseq", func_00274518);

INCLUDE_ASM("inseq/inseq", func_00274578);

INCLUDE_ASM("inseq/inseq", func_002745C0);

INCLUDE_ASM("inseq/inseq", func_002746F8);

INCLUDE_ASM("inseq/inseq", func_00274808);

INCLUDE_ASM("inseq/inseq", func_00274810);

INCLUDE_ASM("inseq/inseq", Play__17cScriptPlayerMainb);
#ifdef SKIP_ASM
void cScriptPlayerMain::Play(bool loopScript)
{
    if (IsPlaying()) {
        if (mEntityUpdateInProgress) {
            mDoStopInEntityUpdate = false;
        }
        return;
    }
    mPlayState = 1;
    mLoopScript = loopScript;
}
#endif

INCLUDE_ASM("inseq/inseq", func_00274860);

INCLUDE_ASM("inseq/inseq", func_00274868);

INCLUDE_ASM("inseq/inseq", func_002748F8);

INCLUDE_ASM("inseq/inseq", func_00274908);

INCLUDE_ASM("inseq/inseq", Stop__17cScriptPlayerMain);

INCLUDE_ASM("inseq/inseq", Pause__17cScriptPlayerMain);
#ifdef SKIP_ASM
// Pauses are counted, so each Pause needs a matching Resume.
void cScriptPlayerMain::Pause()
{
    if (mPlayState != 0) {
        mNumPaused++;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Resume__17cScriptPlayerMain);
#ifdef SKIP_ASM
void cScriptPlayerMain::Resume()
{
    if (mPlayState != 0) {
        mNumPaused--;
        if (mNumPaused < 0) {
            mNumPaused = 0;
        }
    }
}
#endif

INCLUDE_ASM("inseq/inseq", UpdateFrame__17cScriptPlayerMain);

INCLUDE_ASM("inseq/inseq", func_00274C10);

INCLUDE_ASM("inseq/inseq", func_00274C20);

INCLUDE_ASM("inseq/inseq", GetHeader__17cScriptPlayerMainPCc);
#ifdef SKIP_ASM
const char* cScriptPlayerMain::GetHeader(const char* pData)
{
    const tInSeqScriptHeader* header = reinterpret_cast<const tInSeqScriptHeader*>(pData);
    if (header->headerSize >= 13) {
        return &header->nextSectionStart;
    }
    return 0;
}
#endif

INCLUDE_ASM("inseq/inseq", func_00274C58);

INCLUDE_ASM("inseq/inseq", func_00274C60);

INCLUDE_ASM("inseq/inseq", func_00274C68);

INCLUDE_ASM("inseq/inseq", func_00274C70);

INCLUDE_ASM("inseq/inseq", GetNumUpdatesToEndLeft__17cScriptPlayerMain);

INCLUDE_ASM("inseq/inseq", func_00274D70);

INCLUDE_ASM("inseq/inseq", func_00274D90);

INCLUDE_ASM("inseq/inseq", func_00274DE0);

INCLUDE_ASM("inseq/inseq", func_002751A0);

INCLUDE_RODATA("inseq/inseq", D_004818F0);

INCLUDE_RODATA("inseq/inseq", D_00481950);

INCLUDE_RODATA("inseq/inseq", D_004819B0);

INCLUDE_RODATA("inseq/inseq", D_00481A10);

