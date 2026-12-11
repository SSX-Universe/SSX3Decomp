#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B6788", SNDBANKI_resolvepatch);
#ifdef SKIP_ASM
// One timbre of a patch as SNDI_parsetimbre unpacks it (SNDIPATCHHEADER in snd.h, which is C++ only).
typedef struct {
    char Unknown00[0x18];
    unsigned short rendermode; // which kinds of sample the timbre needs (0x100 or 8)
    char Unknown1A[0xCC - 0x1A];
} tUnknownTimbre;

// The sound library's C++ functions, by their mangled names.
int SNDI_parsetimbre__FPPvP15SNDIPATCHHEADER(void** cursor, tUnknownTimbre* timbre);
void SNDBANKI_userdatacallback__FP15SNDIPATCHHEADERi(tUnknownTimbre* timbre, int event);
void SNDPLATFORM_asyncresolvetimbre(tUnknownTimbre* timbre, char* samples, int* state); // resolves the timbre's samples

// Resolves a patch's sample addresses against the uploaded sample data and sends its user data (SNDBANKI_resolve-
// PatchSamples in DevvyDont's decomp; name kept func_). Returns 0.
int SNDBANKI_resolvepatch(int type, void* patch, char* mem, int* state)
{
    tUnknownTimbre timbre;
    void* cursor;
    int more;

    cursor = (char*)patch + 4;
    do {
        more = SNDI_parsetimbre__FPPvP15SNDIPATCHHEADER(&cursor, &timbre);
        if (timbre.rendermode & type) {
            SNDPLATFORM_asyncresolvetimbre(&timbre, mem, state);
            SNDBANKI_userdatacallback__FP15SNDIPATCHHEADERi(&timbre, 0);
        }
    } while (more != 0);
    return 0;
}
#endif
