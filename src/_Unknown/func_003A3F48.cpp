#include "common.h"
#include "cfm_sav.h"
#include "ui/uisound.h"
#include "vector.h"

#ifdef SKIP_ASM
// The UI globals this initialiser sets up after cfm_sav.h colours (DevvyDont: the end of all_in_one_ui). No
// source names; the placeholders are the ones the ui units already declare.
cUISoundInterface gUISoundNull;       // the silent default sound interface
t2Vector gTextShadowOffset(2.0f, 2.0f);    // the text shadow offset (cUIText::render2D)
#endif

INCLUDE_ASM("_Unknown/func_003A3F48", func_003A3F48__Fii);
#ifdef SKIP_ASM
// The static initialiser and destructor, which GCC builds from the colours and the globals above. Its symbol gets
// this name through config/static_inits.txt (scripts/rename_static_init.py); its stubs func_003A6648 and
// func_003A6668 are other _Unknown files.
#endif
