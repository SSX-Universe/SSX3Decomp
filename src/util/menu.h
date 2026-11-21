#ifndef UTIL_MENU_H
#define UTIL_MENU_H

#include "common.h"

// Debug menu system (the in-game developer menus).
// Layouts and names come from the SSX On Tour (PSP) debug info and were checked against the
// PS2 code: field offsets are noted next to each member. The one-line inline accessors are the
// ones the PSP debug build emits as separate inline functions.

class cFont;
class cInput;
class cMenu;
class cMenuSys;
struct tARGB;

struct tRect {
    float X;
    float Y;
    float W;
    float H;
};

// Result of cMenuItem::input / cMenu::input.
enum tMIR {
    MIR_Null = 0,
    MIR_PopMenu = 1,
    MIR_ExitMenu = 2,
    MIR_NextItem = 3,
    MIR_PrevItem = 4,
};

// Where the focus came from when an item gains it.
enum tMIGainFocus {
    MIGF_FromAbove = 0,
    MIGF_FromBelow = 1,
    MIGF_FromOutside = 2,
};

enum tMenuKeys {
    kMenuKeyUp = 0,
    kMenuKeyDown = 1,
    kMenuKeyLeft = 2,
    kMenuKeyRight = 3,
    kMenuKeyLeftShift = 4,
    kMenuKeyRightShift = 5,
    kMenuKeySelect = 6,
    kMenuKeyCancel = 7,
    kMenuKeyBack = 8,
    kMenuKeyOpt1 = 9,
    kMenuKeyOpt2 = 10,
    kMenuKeyNull = 11,
};

// One line of a menu. Size 0x14; the vtable pointer sits after the members (GCC 2.x layout).
// Virtual order is confirmed by the PS2 calls: canHaveFocus at vtable+0x18,
// gainFocus at +0x30, loseFocus at +0x38.
class cMenuItem {
public:
    cMenuItem(int flags);
    virtual ~cMenuItem();
    virtual tMIR input();
    virtual int canHaveFocus();
    virtual tRect preRender();
    virtual void render(const tRect& rect);
    virtual void gainFocus(tMIGainFocus from);
    virtual void loseFocus();
    virtual void zeroValue();

    tRect textPreRender(const char* caption, const char* value, const char* widest);
    void textRender(const tRect& rect, const char* caption, const char* value, const char* widest);
    void textRender(const tRect& rect, const char* caption, const char* value, const char* widest,
                    const tARGB& captionColour, const tARGB& valueColour);

    tMenuKeys getKey();
    float getLeft();
    float getRight();
    bool getLeftShift();
    bool getRightShift();
    cFont& getFont();

    int getID() { return ID; }

    /* 0x00 */ cMenu* Menu;
    /* 0x04 */ int Flags;
    /* 0x08 */ int ID;
    /* 0x0C */ void* Arg;
    /* 0x10 */ // vtable pointer
};

// A page of menu items. Size 0x130; the vtable pointer is at 0x12C.
// Only the first virtuals are known so far (onCommand is overridden by the debug lobby menus).
class cMenu {
public:
    cMenu();
    virtual ~cMenu();
    virtual tMIR input();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);

    void addItem(cMenuItem* item, int position);
    void remAllItems();
    void setFocus(int item);
    int getFocus();
    cMenuItem* getFocusItem();
    void onGainFocus(cMenuSys* menuSys);
    void onLoseFocus();
    void checkFocus();
    void nextFocus();
    void prevFocus();

    cMenuSys* getMenuSys() { return MenuSys; }

    /* 0x000 */ int NumItems;
    /* 0x004 */ int FocusItem;
    /* 0x008 */ int TopItem;
    /* 0x00C */ cMenuItem* Items[70];
    /* 0x124 */ cMenuSys* MenuSys;
    /* 0x128 */ int DrawLayer;
    /* 0x12C */ // vtable pointer
};

// Owns the stack of open menus and turns pad input into menu keys. Size 0x68, no virtuals.
class cMenuSys {
public:
    cMenuSys();
    ~cMenuSys();

    void init();
    bool isActive();
    void activate(int active);
    void input();
    void render();

    tMenuKeys getKey();
    int getVKey();
    int getAsciiKey();
    float getLeft();
    float getRight();
    float getUp();
    float getDown();
    bool getLeftShift();
    bool getRightShift();

    void pushMenu(cMenu* menu);
    void popMenu();

    void setFont(cFont* font) { Font = font; }
    void setInput(cInput* input) { Input = input; }
    void setBoxTexture(int texture) { BoxTexture = texture; }
    int getBoxTexture() { return BoxTexture; }
    void setMenuYOffset(int offset) { MenuYOffset = offset; }
    int getMenuYOffset() { return MenuYOffset; }

    /* 0x00 */ int MenuDepth;
    /* 0x04 */ cMenu* MenuStack[16];
    /* 0x44 */ int Owner;
    /* 0x48 */ tMenuKeys Key;
    /* 0x4C */ int VKey;
    /* 0x50 */ int AsciiKey;
    /* 0x54 */ int Active;
    /* 0x58 */ cFont* Font;
    /* 0x5C */ cInput* Input;
    /* 0x60 */ int BoxTexture;
    /* 0x64 */ int MenuYOffset;
};

#endif /* UTIL_MENU_H */
