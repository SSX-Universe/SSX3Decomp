#ifndef UI_UITHING_H
#define UI_UITHING_H

#include "common.h"

class cUIRenderContext;

class cUIThing {
public:
    void render2D(float, float);
    void render3D(cUIRenderContext *);
    void updateLocale();
};

#endif /* UI_UITHING_H */
