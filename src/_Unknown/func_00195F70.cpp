#include "common.h"
#include "fe/felocale.h"
#include "util/localefile.h"

INCLUDE_ASM("_Unknown/func_00195F70", getStringByIndex__9cFELocaleUi);
#ifdef SKIP_ASM
// The string at index from the first loaded locale file that has it, or 0.
unsigned short* cFELocale::getStringByIndex(unsigned int index)
{
    for (char i = 0; i < 20; i++) {
        if (mpLocaleFile[i] != 0) {
            unsigned short* string = mpLocaleFile[i]->getStringByIndex(index);
            if (string != 0) {
                return string;
            }
        }
    }
    return 0;
}
#endif
