#include "common.h"
#include "movie/movieplayer.h"
#include "shape.h"

// A decoded frame as the PS2 Sony codec keeps it (see func_003B1140): the image at 0x4 and the list node at 0x8.
struct tUnknownSonyFrame {
    /* 0x0 */ char Unknown00[4];
    /* 0x4 */ SHAPE* mShape;
    /* 0x8 */ int mNext;
    /* 0xC */ int mPrev;
};

INCLUDE_ASM("_UnknownLib/func_003B08E0", func_003B08E0__FPvi);
#ifdef SKIP_ASM
// The frame's destructor (the PSP's PspSonyFrame): destroys the image, unlinks the node (both ends 7) and frees the
// frame itself when the delete flag is set.
void func_003B08E0(void* frame, int flags)
{
    tUnknownSonyFrame* self = static_cast<tUnknownSonyFrame*>(frame);
    if (self->mShape) {
        SHAPE_destroy(self->mShape);
        self->mShape = 0;
    }
    self->mNext = 7;
    self->mPrev = 7;
    if (flags & 1) {
        RCMP::rcmp_sys.Free(self);
    }
}
#endif
