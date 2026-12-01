#include "common.h"
#include "visualfx/angerfx.h"
#include "bx/memman.h"

INCLUDE_ASM("visualfx/angerfx", __8cAngerFXi);
#ifdef SKIP_ASM
cAngerFX::cAngerFX()
{
    Unknown04 = new ("cAngerFX", 0, 0) tUnknownAngerStreamer[2];
    func_002D4BE0();
}
#endif

INCLUDE_ASM("visualfx/angerfx", _$_8cAngerFX);
#ifdef SKIP_ASM
cAngerFX::~cAngerFX()
{
    if (Unknown04) {
        delete[] Unknown04;
    }
}
#endif

INCLUDE_ASM("visualfx/angerfx", func_002D4BE0__8cAngerFX);

INCLUDE_ASM("visualfx/angerfx", func_002D4C08__8cAngerFX);

INCLUDE_ASM("visualfx/angerfx", func_002D5048__8cAngerFX);

