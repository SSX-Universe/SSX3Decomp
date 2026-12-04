#include "common.h"
#include "intersect/riderspheretree.h"

INCLUDE_ASM("intersect/worldrider", ApplyTransform__16cRiderSphereTreeRC8t4Matrixf);
#ifdef SKIP_ASM
// Moves the bounding sphere and every collision sphere by a matrix, then scales the centres' x, y and z and the
// radii (PSP name; retail has it in this file).
void cRiderSphereTree::ApplyTransform(const t4Matrix& m, float scale)
{
    t4Vector s(scale, scale, scale, 1.0f);
    boundCen = (m * boundCen).scale(s);
    boundRad *= scale;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen = (m * sphList[i].cen).scale(s);
        sphList[i].rad *= scale;
    }
}
#endif

