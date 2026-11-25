#include "common.h"
#include "be/beintscore.h"
#include "be/belibrary.h"

INCLUDE_ASM("be/beintscore", cBEScoreInterface_getThis);

INCLUDE_ASM("be/beintscore", __17cBEScoreInterface);
#ifdef SKIP_ASM
cBEScoreInterface::cBEScoreInterface()
{
    discard();
}
#endif

INCLUDE_ASM("be/beintscore", func_001549E0__Fv);
#ifdef SKIP_ASM
void func_001549E0() {}
#endif

INCLUDE_ASM("be/beintscore", discard__17cBEScoreInterface);

INCLUDE_ASM("be/beintscore", processRiderStats__17cBEScoreInterfaceiPC11tRiderStats);

INCLUDE_ASM("be/beintscore", func_00154AB8);

INCLUDE_ASM("be/beintscore", func_00154EE8);

INCLUDE_ASM("be/beintscore", func_001550E8);

INCLUDE_ASM("be/beintscore", func_00155130);

INCLUDE_ASM("be/beintscore", func_00155190);

INCLUDE_ASM("be/beintscore", func_00155208);

INCLUDE_ASM("be/beintscore", func_00155270);

INCLUDE_ASM("be/beintscore", func_00155288);

INCLUDE_ASM("be/beintscore", getCurrentHighlightLevel__17cBEScoreInterfacei);
#ifdef SKIP_ASM
// The level reached in one career highlight (0-7) by the character of rider 0.
int cBEScoreInterface::getCurrentHighlightLevel(int highlight)
{
    int characterID = cBELibrary::getCharacterID(0);
    return cBELibrary::profileLib[0][characterID].mCareerHighlights[highlight];
}
#endif

INCLUDE_ASM("be/beintscore", func_001552F8);

INCLUDE_ASM("be/beintscore", func_00155328);

INCLUDE_ASM("be/beintscore", writeToReplayFrame__17cBEScoreInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBEScoreInterface::writeToReplayFrame(cReplayFramePtr *) {}
#endif

INCLUDE_ASM("be/beintscore", readFromReplayFrame__17cBEScoreInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
void cBEScoreInterface::readFromReplayFrame(cReplayFramePtr *) {}
#endif

INCLUDE_ASM("be/beintscore", func_00155390);

INCLUDE_ASM("be/beintscore", func_00155420);

INCLUDE_ASM("be/beintscore", func_001557E0);

