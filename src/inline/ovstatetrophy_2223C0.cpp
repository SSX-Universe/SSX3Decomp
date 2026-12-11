// Out-of-line copies of the inlines in ovstatetrophy.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/ovstateautosave_222218. A second copy of font.h's cFont::centertextf ends the run.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "ovstatetrophy.h"
#pragma implementation "font.h"
#endif
#include "fe/ovstatetrophy.h"
#include "render/font.h"

INCLUDE_ASM("inline/ovstatetrophy_2223C0", _$_14cOVStateTrophy);

// A second out-of-line copy of the inline cFont::centertextf (the first is in inline/font_1DC990);
// config/copy_names.txt gives the compiled copy this address's name.
INCLUDE_ASM("inline/ovstatetrophy_2223C0", func_002223E8);
