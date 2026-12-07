#include "common.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

// An on-screen keyboard (retail only: neither the PSP nor July 17 has the class). Only what decompiled code uses
// is declared.
class cScreenKeyboard {
public:
    void initScreenKeyboard(cUIScreen* screen);

    /* 0x00 */ char Unknown00[0xEC];
    /* 0xEC */ char mProfileName[1]; // the length is unknown
};

// Unnamed members of cScreenKeyboard (this is the first argument).
extern "C" {
void func_001805D8(cScreenKeyboard* keyboard, const char* name);
void func_001809B0(cScreenKeyboard* keyboard, int key, char* name); // a key's text widget name
void func_00180A90(cScreenKeyboard* keyboard, int key, char* name); // a key's other widget name (hidden here)
}

INCLUDE_ASM("_Unknown/cScreenKeyboard_initScreenKeyboard", initScreenKeyboard__15cScreenKeyboardP9cUIScreen);
#ifdef SKIP_ASM
// Labels the arrow and end keys, the 26 letters (keys 10 to 35) and the 10 digits, hides the cursors and shows
// the profile name.
void cScreenKeyboard::initScreenKeyboard(cUIScreen* screen)
{
    cUIThing* thing;

    thing = screen->getObjectByHashName(GetHashValue32("keyboard_arrLeft"));
    if (thing) {
        thing->setVisible(true);
        static_cast<cUIText*>(thing)->setAsciiString("<-");
    }
    thing = screen->getObjectByHashName(GetHashValue32("keyboard_arrRight"));
    if (thing) {
        thing->setVisible(true);
        static_cast<cUIText*>(thing)->setAsciiString("->");
    }
    thing = screen->getObjectByHashName(GetHashValue32("keyboard_end"));
    if (thing) {
        thing->setVisible(true);
        static_cast<cUIText*>(thing)->setAsciiString("END");
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_arrLeft"));
    if (thing) {
        thing->setVisible(false);
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_arrRight"));
    if (thing) {
        thing->setVisible(false);
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_end"));
    if (thing) {
        thing->setVisible(false);
    }

    char name[32];
    char label[2];

    label[0] = 'A';
    label[1] = '\0';
    for (int i = 0; i < 26; i++) {
        func_001809B0(this, i + 10, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            static_cast<cUIText*>(thing)->setAsciiString(label);
        }
        func_00180A90(this, i + 10, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            thing->setVisible(false);
        }
        label[0]++;
    }
    label[0] = '0';
    for (int i = 0; i < 10; i++) {
        func_001809B0(this, i, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            static_cast<cUIText*>(thing)->setAsciiString(label);
        }
        func_00180A90(this, i, name);
        thing = screen->getObjectByHashName(GetHashValue32(name));
        if (thing) {
            thing->setVisible(false);
        }
        label[0]++;
    }
    thing = screen->getObjectByHashName(GetHashValue32("cursor_A"));
    if (thing) {
        thing->setVisible(true);
    }
    func_001805D8(this, "mypro1");
    thing = screen->getObjectByHashName(GetHashValue32("profilename"));
    if (thing) {
        static_cast<cUIText*>(thing)->setAsciiString(mProfileName);
    }
}
#endif
