#include "common.h"
#include "fe/felocale.h"
#include "util/localefile.h"
#include "util/bxustr.h"

INCLUDE_ASM("_Unknown/func_00195EB8", getStringByHash__9cFELocaleUi);
#ifdef SKIP_ASM
// The string with this hash from the current language's loaded files; failing that (or in a display mode other
// than 0) a single space.
unsigned short* cFELocale::getStringByHash(unsigned int hash)
{
    if (mDisplayMode == 0) {
        for (char i = 0; i < 20; i++) {
            if (mpLocaleFile[i] != 0 && mpLocaleFile[i]->mLanguage == mLanguage) {
                unsigned short* string = mpLocaleFile[i]->getStringByHash(hash);
                if (string != 0) {
                    return string;
                }
            }
        }
    }
    sprintf(TempString, " ");
    return TempString;
}
#endif
