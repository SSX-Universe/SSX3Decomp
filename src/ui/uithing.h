#ifndef UI_UITHING_H
#define UI_UITHING_H

#include "common.h"

class cUIRenderContext;

class cUIThing {
public:
    void render2D(float, float);
    void render3D(cUIRenderContext *);
    void updateLocale();
    cUIThing* getObjectByHashName(unsigned int hashName);

    // The PSP build has mHashName at 0x3C.
    /* 0x00 */ char Unknown00[0x38];
    /* 0x38 */ unsigned int mHashName;
};

#endif /* UI_UITHING_H */
