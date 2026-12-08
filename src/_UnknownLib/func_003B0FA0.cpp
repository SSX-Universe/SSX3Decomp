#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B0FA0", GetCurrentFrameNumber__23PS2_SONY_CODEC_INTERNAL);
#ifdef SKIP_ASM
// Layout only partly known; the vtable pointer and the other members are not placed yet.
class PS2_SONY_CODEC_INTERNAL {
public:
    unsigned int GetCurrentFrameNumber();

    unsigned char Unknown00[0x10];
    unsigned int mCurrentFrame; // 0x10, PSP: PspSonyCodec::GetCurrentFrameNumber returns it
};

unsigned int PS2_SONY_CODEC_INTERNAL::GetCurrentFrameNumber() {
    return mCurrentFrame;
}
#endif
