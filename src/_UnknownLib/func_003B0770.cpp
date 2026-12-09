#include "common.h"
#include "movie/movieplayer.h"

INCLUDE_ASM("_UnknownLib/func_003B0770", func_003B0770__Fii);
#ifdef SKIP_ASM
// The compiler-generated static initialization and destruction of RCMP::rcmp_sys, run at priority 0xFFFF.
// The destructor is empty; redefined inline here so the static destruction inlines it as the original did.
inline RCMP::RCMP_SYSTEM::~RCMP_SYSTEM() {}
inline void* operator new(unsigned int, void* where) { return where; }

void func_003B0770(int initialize, int priority)
{
    if (priority == 0xFFFF) {
        if (initialize) {
            ::new (static_cast<void*>(&RCMP::rcmp_sys)) RCMP::RCMP_SYSTEM;
        } else {
            reinterpret_cast<RCMP::RCMP_SYSTEM*>(&RCMP::rcmp_sys)->RCMP::RCMP_SYSTEM::~RCMP_SYSTEM();
        }
    }
}
#endif
