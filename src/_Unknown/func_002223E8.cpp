#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "font.h"
#endif
#include "render/font.h"

// A second out-of-line copy of the inline cFont::centertextf (the first is in inline/font_1DC990);
// config/copy_names.txt gives the compiled copy this address's name.
INCLUDE_ASM("_Unknown/func_002223E8", func_002223E8);
