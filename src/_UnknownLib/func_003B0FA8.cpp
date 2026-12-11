#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B0FA8", GetFrameRate__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
extern float frame_rate;

class PS2_SONY_CODEC_INTERNAL {
public:
    float GetFrameRate();
};

float PS2_SONY_CODEC_INTERNAL::GetFrameRate() {
    return frame_rate;
}
#endif
