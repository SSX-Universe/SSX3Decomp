#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003DA418", func_003DA418);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

/* D_0045006C is D_0044FFF8.voices[0].data: one 0x60-byte voice per index. */
typedef struct {
    int words[24];
} UnkVoiceData;

extern UnkVoiceData D_0045006C[];

int func_003D9FB0(UnkVoiceData* v);

int func_003DA418(unsigned int index) {
    UnkVoiceData* v = &D_0045006C[index];
    int result = func_003D9FB0(v);

    if (result == 0 && D_0044FF90[4] != 0) {
        int i = 0;
        int status;
        do {
            status = ((int (*)(int, UnkVoiceData*))D_0044FF90[4])(i, v);
            if (status >= 0) {
                result = func_003D9FB0(v);
            }
            i++;
        } while (result == 0 && status > 0);
    }
    if (result > -1) {
        return result;
    }
    return 0;
}
#endif
