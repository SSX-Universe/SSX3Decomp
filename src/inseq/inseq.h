#ifndef INSEQ_INSEQ_H
#define INSEQ_INSEQ_H

#include "common.h"

class cScriptPlayerMain;

// The in-game sequencer that runs script players. Only what decompiled code uses is declared.
class cInSeq {
public:
    void Stop(int playerID);
    cScriptPlayerMain* GetPlayer(int playerID);
};

#endif /* INSEQ_INSEQ_H */
