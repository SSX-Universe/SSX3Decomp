#include "common.h"
#include "fe/festatenethelppopup.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "bx/memman.h"
#include "ui/uitext.h"
#include "ustr.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_001DA110", createAndSetDescriptionString__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
// Joins the (up to three) description strings into one buffer for the description text.
void cFEStateNetHelpPopup::createAndSetDescriptionString()
{
    unsigned short* strings[3];
    int numStrings = 0;
    int length = 0;
    unsigned short* description = 0;
    int i = 0;
    do {
        unsigned int hash = muiDescription[i];
        if (hash == 0) {
            break;
        }
        numStrings++;
        strings[i] = SSXApp->FELocale->getStringByHash(hash);
        length += USTR_length(strings[i]) + 1;
        i++;
    } while (i < 3);
    if (length > 0) {
        description = new ("cFEStateNetHelpPopup", 0x100, 0) unsigned short[length];
        description[0] = 0;
        for (int i = 0; i < numStrings; i++) {
            func_002C2688(description, strings[i]);
        }
    }
    mpDescription->setUnicodeStringWrap(description);
    if (description) {
        delete[] description;
    }
}
#endif
