#include "common.h"
#include "render/screentint.h"

INCLUDE_ASM("_Unknown/func_00396FE0", Colour__11cScreenTint);
#ifdef SKIP_ASM
// The tint colour as opaque 0xAARRGGBB.
unsigned int cScreenTint::Colour()
{
    int r = (int)(m_ColourR * 255.0f);
    int g = (int)(m_ColourG * 255.0f);
    int b = (int)(m_ColourB * 255.0f);
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}
#endif
