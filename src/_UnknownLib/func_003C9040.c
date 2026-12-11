#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9040", SFILTER_releasegraph);
#ifdef SKIP_ASM
typedef struct tUnknown003C9040 {
    char Unknown00[4];
    void (*Unknown04)(struct tUnknown003C9040* node);
    struct tUnknown003C9040* Unknown08;
    struct tUnknown003C9040* Unknown0C;
    char Unknown10[0xB];
    unsigned char Unknown1B; // set once visited
} tUnknown003C9040;

// Calls each node's function after those of its two children.
void SFILTER_releasegraph(tUnknown003C9040* node)
{
    if (node->Unknown08 && !node->Unknown08->Unknown1B) {
        SFILTER_releasegraph(node->Unknown08);
    }
    if (node->Unknown0C && !node->Unknown0C->Unknown1B) {
        SFILTER_releasegraph(node->Unknown0C);
    }
    if (node->Unknown04) {
        node->Unknown04(node);
    }
    node->Unknown1B = 1;
}
#endif
