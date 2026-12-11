#include "common.h"
#include "_UnknownLib/avsubtitle.h"

INCLUDE_ASM("_UnknownLib/func_003AF670", FindFirstCommand__FPPcPUiT0T1UiT1);
#ifdef SKIP_ASM
// Finds the first of several keywords in a text span and moves past it (PSP name): skips leading white space, then for each position tries every keyword in order; on the first match it
// sets the text pointer just after it, shortens the length and reports the keyword index. Without a match (or without
// text) it clears pointer and length and reports 0xFFFFFFFF. The subtitle-file parser uses it.
void FindFirstCommand(char** ps, unsigned int* plen, char** words, unsigned int* lens, unsigned int nwords, unsigned int* outIdx)
{
    char* text = *ps;
    if (text == 0) {
        *ps = 0;
        *plen = 0;
        *outIdx = 0xFFFFFFFF;
        return;
    }
    SkipWhiteSpace(&text, plen);
    for (unsigned int i = 0; i < *plen; i++) {
        for (unsigned int k = 0; k < nwords; k++) {
            unsigned int j;
            for (j = 0; j < lens[k] && i + j < *plen && words[k][j] == text[i + j]; j++) {
            }
            if (j == lens[k]) {
                unsigned int consumed = i + j;
                *ps = text + consumed;
                *plen -= consumed;
                *outIdx = k;
                return;
            }
        }
    }
    *ps = 0;
    *plen = 0;
    *outIdx = 0xFFFFFFFF;
}
#endif
