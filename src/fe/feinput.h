#ifndef FE_FEINPUT_H
#define FE_FEINPUT_H

#include "common.h"
#include "ui/uiinput.h"

class cInput;

// The front end's UI input, read from a cInput (PSP name and members; July 17 has _vt$8cFEInput). Size 0x1C.
// Only what decompiled code uses is declared.
class cFEInput : public cUIInput {
public:
    cFEInput()
    {
        mpInput = 0;
        mbKeyReady = false;
        miVKey = 0;
        miAsciiKey = 0;
    }
    virtual ~cFEInput();

    /* 0x0C */ bool mbKeyReady;
    /* 0x10 */ int miVKey;
    /* 0x14 */ int miAsciiKey;
    /* 0x18 */ cInput* mpInput;
};

#endif /* FE_FEINPUT_H */
