#include "common.h"
#include "movie/ps2sonycodec.h"
#include "shape.h"

INCLUDE_ASM("_UnknownLib/func_003B08E0", DestroyFrame__FPvi);
#ifdef SKIP_ASM
// The frame's destructor (the PSP's ~PspSonyFrame): destroys the image, poisons the node (both links 7, as
// ~DLNode) and frees the frame itself when the delete flag is set.
void DestroyFrame(void* frame, int flags)
{
    RCMP::Ps2SonyFrame* self = static_cast<RCMP::Ps2SonyFrame*>(frame);
    if (self->m_Shp) {
        SHAPE_destroy(self->m_Shp);
        self->m_Shp = 0;
    }
    self->mNode.Next = reinterpret_cast<RCON::DLNode*>(7);
    self->mNode.Prev = reinterpret_cast<RCON::DLNode*>(7);
    if (flags & 1) {
        RCMP::rcmp_sys.Free(self);
    }
}
#endif
