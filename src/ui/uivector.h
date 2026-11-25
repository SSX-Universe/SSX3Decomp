#ifndef UI_UIVECTOR_H
#define UI_UIVECTOR_H

#include "common.h"

#include "ui/uithing.h"
#include "ui/uianimation.h"

// A vector-drawn UI element. Only what decompiled code uses is declared.
class cUIVector : public cUIThing {
public:
    ~cUIVector();
    void update(unsigned short ev);
};

#endif /* UI_UIVECTOR_H */
