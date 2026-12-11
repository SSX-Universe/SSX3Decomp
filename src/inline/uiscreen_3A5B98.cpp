// Out-of-line copies of the inlines in uiscreen.h (see src/inline/README.md). In retail they follow
// inline/uithread_3A5B48. func_003A5CA8 is a second copy of the tAttrScreen constructor (see __11tAttrScreen);
// config/copy_names.txt gives it the retail placeholder name.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uiscreen.h"
#endif
#include "ui/uiscreen.h"

INCLUDE_ASM("inline/uiscreen_3A5B98", __9cUIScreen);

INCLUDE_ASM("inline/uiscreen_3A5B98", __9cUIScreenP8cUIState);

INCLUDE_ASM("inline/uiscreen_3A5B98", getHashName__C9cUIScreen);

INCLUDE_ASM("inline/uiscreen_3A5B98", func_003A5CA8);

INCLUDE_ASM("inline/uiscreen_3A5B98", hasFocus__C9cUIScreen);

INCLUDE_ASM("inline/uiscreen_3A5B98", setFocus__9cUIScreenb);

INCLUDE_ASM("inline/uiscreen_3A5B98", rootGroupPushBack__9cUIScreenP8cUIThing);

INCLUDE_ASM("inline/uiscreen_3A5B98", getRootGroup__9cUIScreen);

INCLUDE_ASM("inline/uiscreen_3A5B98", setVisible__9cUIScreenb);

INCLUDE_ASM("inline/uiscreen_3A5B98", isVisible__C9cUIScreen);

INCLUDE_ASM("inline/uiscreen_3A5B98", getEngine__9cUIScreen);

INCLUDE_ASM("inline/uiscreen_3A5B98", getParentState__9cUIScreen);
