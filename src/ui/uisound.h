#ifndef UI_UISOUND_H
#define UI_UISOUND_H

#pragma interface

#include "common.h"

// How the UI plays its sounds. Virtual order from the PSP build; no data.
class cUISoundInterface {
public:
    cUISoundInterface();
    virtual ~cUISoundInterface() {}
    virtual void playSound(int sound) {}
    virtual void soundInitialize() {}
    virtual void soundShutdown() {}
};

// The silent default sound interface (ui/uivector).
extern cUISoundInterface gUISoundNull;

#endif /* UI_UISOUND_H */
