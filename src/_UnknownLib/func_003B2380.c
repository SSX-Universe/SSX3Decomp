#include "common.h"

int next_start_code(); // signature not known yet

INCLUDE_ASM("_UnknownLib/func_003B2380", user_data);
#ifdef SKIP_ASM
int user_data(void)
{
    return next_start_code();
}
#endif
