#ifndef UTIL_MENU_H
#define UTIL_MENU_H

// Inline methods have out-of-line copies in _Unknown units (#pragma implementation).
#pragma interface

#include "common.h"
#include "bx/bxstring.h"
#include "vector.h"
#include <string.h>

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
    tRect() {}
    tRect(float x, float y, float w, float h)
    {
        X = x;
        Y = y;
        W = w;
        H = h;
    }
    void set(float x, float y, float w, float h)
    {
        X = x;
        Y = y;
        W = w;
        H = h;
    }

    float X;
    float Y;
    float W;
    float H;
};

// A vertex of the menu's boxes and arrows: texture coordinates, an 8-bit colour and a screen position.
// (The real name isn't known.) Size 0x30.
struct tUnknownMenuVertex {
    /* 0x00 */ t3Vector Uv;
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ int R;
    /* 0x14 */ int G;
    /* 0x18 */ int B;
    /* 0x1C */ int A;
    /* 0x20 */ t4Vector Position;
};

// Draws a textured quad covering rect, with the texture coordinates of uv.
void func_002CB350(tUnknownMenuVertex* vertices, const tRect& rect, const tRect& uv);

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
    cMenuItem(int id);
    virtual ~cMenuItem();
    virtual tMIR input();
    virtual int canHaveFocus();
    virtual tRect preRender();
    virtual void render(const tRect& rect);
    virtual void gainFocus(tMIGainFocus from);
    virtual void loseFocus();
    virtual void zeroValue() {}

    tRect textPreRender(const char* caption, const char* value, const char* widest);
    void textRender(const tRect& rect, const char* caption, const char* value, const char* widest);
    void textRender(const tRect& rect, const char* caption, const char* value, const char* widest,
                    const tARGB& captionColour, const tARGB& valueColour);

    // Flags bit 0: active, bit 3: locked (input is ignored).
    int isActive();
    void activate(int active);
    int isLocked();
    void lock(int locked);

    // These forward to the menu system that owns this item's menu.
    tMenuKeys getKey();
    float getLeft();
    float getRight();
    float getUp();
    float getDown();
    bool getLeftShift();
    bool getRightShift();
    cFont& getFont();  // inline, defined at the end of this file

    void setID(int id) { ID = id; }
    int getID() { return ID; }
    void setArg(void* arg) { Arg = arg; }
    void* getArg() { return Arg; }
    cMenu& getMenu() { return *Menu; }

    /* 0x00 */ cMenu* Menu;
    /* 0x04 */ int Flags;
    /* 0x08 */ int ID;
    /* 0x0C */ void* Arg;
    /* 0x10 */ // vtable pointer
};

// A caption-only line. Size 0x1C.
class cNullMenuItem : public cMenuItem {
public:
    cNullMenuItem(const char* caption);
    int canHaveFocus();
    tRect preRender();
    void render(const tRect& rect);
    void setCaption(const char* caption) { Caption = caption; }  // PSP name
    void setStateText(const char* state) { State = state; }  // descriptive name

    /* 0x14 */ const char* Caption;
    /* 0x18 */ const char* State;
};

// Empty vertical space between items. Size 0x18.
class cSpaceMenuItem : public cMenuItem {
public:
    cSpaceMenuItem(int space);
    int canHaveFocus();
    tRect preRender();
    void render(const tRect& rect);

    /* 0x14 */ int Space;  // height in pixels
};

// Opens another menu when selected. Size 0x1C.
class cSubMenuItem : public cMenuItem {
public:
    cSubMenuItem(cMenu* sub, const char* caption);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    // Descriptive names (no PSP or prototype names); setEnum and setCaption follow cEnumMenuItem's PSP names.
    void setSubMenu(cMenu* sub) { Sub = sub; }
    cMenu* getSubMenu() { return Sub; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ cMenu* Sub;
};

// Closes the current menu when selected ("back"). Size 0x18.
class cPopMenuItem : public cMenuItem {
public:
    cPopMenuItem(const char* caption);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    void setCaption(const char* caption) { Caption = caption; }  // descriptive name

    /* 0x14 */ const char* Caption;
};

// Sends Arg to the menu's onCommand() when selected. Size 0x24.
class cCommandMenuItem : public cMenuItem {
public:
    cCommandMenuItem();
    cCommandMenuItem(int id);
    cCommandMenuItem(int id, const char* caption, int arg);
    void init(const char* caption, int arg);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);

    void setStateText(const char* state) { State = state; }
    void setCaption(const char* caption) { Caption = caption; }
    const char* getCaption() { return Caption; }
    void setData(void* data) { Data = data; }
    void* getData() { return Data; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ const char* State;  // optional text shown on the right
    /* 0x1C */ int Arg;
    /* 0x20 */ void* Data;
};

// Edits one channel of a tARGB colour. Size 0x24.
class cColorMenuItem : public cMenuItem {
public:
    enum tCMIColor {
        CMI_Alpha = 0,
        CMI_Red = 1,
        CMI_Green = 2,
        CMI_Blue = 3,
    };

    cColorMenuItem(tARGB* color, tCMIColor adjust);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);

    /* 0x14 */ tARGB* Color;
    /* 0x18 */ tCMIColor Adjust;
    /* 0x1C */ int AccelCount;
    /* 0x20 */ int AccelDir;
};

// A non-selectable line showing a colour swatch and caption. Size 0x1C.
class cRGBTitleMenuItem : public cMenuItem {
public:
    cRGBTitleMenuItem(const char* caption, tARGB* color);
    int canHaveFocus();
    tRect preRender();
    void render(const tRect& rect);
    void setCaption(const char* caption) { Caption = caption; }  // descriptive name

    /* 0x14 */ tARGB* Color;
    /* 0x18 */ const char* Caption;
};

struct t3Vector;

// A non-selectable line showing a vector's components and caption. Size 0x1C.
class cVectorTitleMenuItem : public cMenuItem {
public:
    cVectorTitleMenuItem(const char* caption, t3Vector* vector);
    int canHaveFocus();
    tRect preRender();
    void render(const tRect& rect);
    void setCaption(const char* caption) { Caption = caption; }  // descriptive name

    /* 0x14 */ t3Vector* Vector;
    /* 0x18 */ const char* Caption;
};

// Calls a function when selected. Size 0x1C.
class cCallbackMenuItem : public cMenuItem {
public:
    cCallbackMenuItem();
    cCallbackMenuItem(int id, const char* caption, void (*callback)());
    void init(const char* caption, void (*callback)());
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);

    void setCaption(const char* caption) { Caption = caption; }
    const char* getCaption() { return Caption; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ void (*Callback)();
};

// Edits a signed char between Min and Max. Size 0x2C.
class cCharMenuItem : public cMenuItem {
public:
    cCharMenuItem();
    cCharMenuItem(int id);
    cCharMenuItem(int id, char* value, char min, char max, const char* caption);
    void setMinMax(int min, int max);
    void zeroValue();
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    // Descriptive names (no PSP or prototype names); setEnum and setCaption follow cEnumMenuItem's PSP names.
    void setChar(char* value) { Value = value; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ char* Value;
    /* 0x1C */ char Min;
    /* 0x1D */ char Max;
    /* 0x20 */ int AccelCount;  // frames the stick has been held in one direction
    /* 0x24 */ int AccelDir;    // -1, 0 or 1
    /* 0x28 */ float Fraction;
};

// Edits an int between Min and Max. Size 0x30.
class cIntMenuItem : public cMenuItem {
public:
    cIntMenuItem();
    cIntMenuItem(int id);
    cIntMenuItem(int id, int* value, int min, int max, const char* caption);
    void setMinMax(int min, int max);
    void zeroValue();
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    // Descriptive names (no PSP or prototype names); setEnum and setCaption follow cEnumMenuItem's PSP names.
    void setInt(int* value) { Value = value; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ int* Value;
    /* 0x1C */ int Min;
    /* 0x20 */ int Max;
    /* 0x24 */ int AccelCount;
    /* 0x28 */ int AccelDir;
    /* 0x2C */ float Fraction;
};

// Edits a float between Min and Max; the shown value is Value * ValueScale + ValueOffset. Size 0x34.
class cFloatMenuItem : public cMenuItem {
public:
    cFloatMenuItem();
    cFloatMenuItem(int id, float* value, float min, float max, const char* caption);
    float getValue() { return ValueScale * *Value + ValueOffset; }
    void setValue(float value) { *Value = value; }
    void setValueScale(float scale, float offset) { ValueScale = scale; ValueOffset = offset; }
    void zeroValue();
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    // Descriptive names (no PSP or prototype names); setEnum and setCaption follow cEnumMenuItem's PSP names.
    void setFloat(float* value) { Value = value; }
    void setMinMax(float min, float max) { Min = min; Max = max; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ float* Value;
    /* 0x1C */ float Min;
    /* 0x20 */ float Max;
    /* 0x24 */ float ValueScale;
    /* 0x28 */ float ValueOffset;
    /* 0x2C */ int AccelCount;
    /* 0x30 */ int AccelDir;
};

// Edits an angle stored in radians, shown in degrees. Size 0x2C.
class cAngleMenuItem : public cMenuItem {
public:
    cAngleMenuItem(int id, float* value, float min, float max, const char* caption);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    // Descriptive names (no PSP or prototype names); setEnum and setCaption follow cEnumMenuItem's PSP names.
    void setAngle(float* value) { Value = value; }
    void setMinMax(float min, float max) { Min = min; Max = max; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ float* Value;
    /* 0x1C */ float Min;
    /* 0x20 */ float Max;
    /* 0x24 */ int AccelCount;
    /* 0x28 */ int AccelDir;
};

// Edits a short text string (up to 15 characters). Size 0x2C.
class cTextMenuItem : public cMenuItem {
public:
    cTextMenuItem(const char* caption, const char* text);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    const char* gettext() { return Text; }  // descriptive name
    void settext(const char* text) { Text[0] = 0; strncat(Text, text, sizeof(Text) - 1); }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ char Text[16];
    /* 0x28 */ int CursorPos;
};

// Formats a float for display without trailing zeros.
cBXString prettyFloat(float value);

// An on/off item showing OnText or OffText. Size 0x24.
class cBoolMenuItem : public cMenuItem {
public:
    cBoolMenuItem(int id, bool* flag, const char* caption, const char* onText, const char* offText);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    // Descriptive names (no PSP or prototype names); setEnum and setCaption follow cEnumMenuItem's PSP names.
    void setBool(bool* flag) { Flag = flag; }
    void setCaption(const char* caption) { Caption = caption; }

    /* 0x14 */ const char* Caption;
    /* 0x18 */ const char* OnText;
    /* 0x1C */ const char* OffText;
    /* 0x20 */ bool* Flag;
};

// One entry of a cEnumMenuItem's value list. Lists are terminated by a null Text.
struct tCFMEnumTag {
    /* 0x0 */ const char* Text;
    /* 0x4 */ int Value;
};

// An item that cycles an int through a list of named values. Size 0x24.
class cEnumMenuItem : public cMenuItem {
public:
    cEnumMenuItem();
    cEnumMenuItem(int id);
    cEnumMenuItem(int id, int* value, const char* caption, int numTags, const tCFMEnumTag* tags);
    void setEnumTags(int numTags, const tCFMEnumTag* tags) { NumTags = numTags; Tags = tags; }
    void setEnumTagsNullTerm(const tCFMEnumTag* tags);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    void setEnum(int* value) { Enum = value; }  // PSP name
    void setCaption(const char* caption) { Caption = caption; }  // PSP name
    const char* getCaption() { return Caption; }  // descriptive name

    /* 0x14 */ const char* Caption;
    /* 0x18 */ int NumTags;
    /* 0x1C */ const tCFMEnumTag* Tags;
    /* 0x20 */ int* Enum;
};

// A page of menu items. Size 0x130; the vtable pointer is at 0x12C.
// Virtual order confirmed by the PS2 calls: render at vtable+0x28, onGainFocus +0x30,
// onLoseFocus +0x38, drawBox(rect, colour) +0x40, drawBox(rect, focused) +0x48.
class cMenu {
public:
    cMenu();
    virtual ~cMenu();
    virtual tMIR input();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);
    virtual void render();
    virtual void onGainFocus(cMenuSys* menuSys);
    virtual void onLoseFocus();
    virtual void drawBox(const tRect& rect, const tARGB& colour);
    virtual void drawBox(const tRect& rect, bool focused);

    void preRender();
    void postRender();
    void addItem(cMenuItem* item, int position);
    void remItem(int index);
    void remAllItems();
    void setFocus(int item);
    int getFocus();
    cMenuItem* getItem(int index) { return Items[index]; }
    int getNumItems() { return NumItems; }
    cMenuItem* getFocusItem();
    void checkFocus();
    void renderUpArrow(const tRect& rect);
    void renderDownArrow(const tRect& rect);
    void sortItems(int (*compare)(cMenuItem*, cMenuItem*)); // sorts the items (probably sortItems)
    void nextFocus();
    void prevFocus();

    cMenuSys* getMenuSys() { return MenuSys; }
    cFont& getFont();  // inline, defined at the end of this file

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
    cFont* getFont() { return Font; }
    void setInput(cInput* input) { Input = input; }
    void setBoxTexture(int texture) { BoxTexture = texture; }
    int getBoxTexture() { return BoxTexture; }
    void setMenuYOffset(int offset) { MenuYOffset = offset; }
    int getMenuYOffset() { return MenuYOffset; }
    // PSP names. The PSP asks the graphics manager for the screen size; the PS2 screen is 640x480.
    int getDisplayWidth() { return 640; }
    int getDisplayHeight() { return 480 - MenuYOffset; }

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

// A menu showing one line of text, a gap and a "back" item (the real name isn't known). Size 0x17C.
class cUnknownMessageMenu : public cMenu {
public:
    cUnknownMessageMenu();
    cUnknownMessageMenu(const char* title, const char* back);

    /* 0x130 */ cNullMenuItem Title;
    /* 0x14C */ cSpaceMenuItem Space;
    /* 0x164 */ cPopMenuItem Back;
};

class cExpandMenuItem;

// The sub-menu embedded in a cExpandMenuItem; passes its events on to the item. Size 0x134.
class cExpandMenuItemMenu : public cMenu {
public:
    tMIR onCommand(cMenuItem* item, int command);
    void onChange(cMenuItem* item);

    /* 0x130 */ cExpandMenuItem* Item;
};

// An item that opens in place into a list of child items (e.g. a colour's A/R/G/B values).
// Size 0x5AC. Adds two virtuals after cMenuItem's: onCommand (vtable+0x48) and onChange (+0x50).
class cExpandMenuItem : public cMenuItem {
public:
    cExpandMenuItem();
    cExpandMenuItem(int id, cMenuItem* title);
    void setTitle(cMenuItem* title);
    void addItem(cMenuItem* item, int position);
    void remItem(int index);
    void remAllItems();
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    void gainFocus(tMIGainFocus from);
    void loseFocus();
    void zeroValue();
    virtual tMIR onCommand(cMenuItem* item, int command);
    virtual void onChange(cMenuItem* item);

    /* 0x014 */ cMenuItem* Title;
    /* 0x018 */ cExpandMenuItemMenu ExpandMenu;
    /* 0x14C */ tRect ItemRect[70];
};

// An expandable item editing a whole tARGB colour through four cColorMenuItems. Size 0x65C.
class cARGBMenuItem : public cExpandMenuItem {
public:
    cARGBMenuItem(int id, const char* caption, tARGB* color);
    tMIR input();
    void setCaption(const char* caption) { Title.setCaption(caption); }

    /* 0x5AC */ tARGB* Color;
    /* 0x5B0 */ cColorMenuItem Alpha;
    /* 0x5D4 */ cColorMenuItem Red;
    /* 0x5F8 */ cColorMenuItem Green;
    /* 0x61C */ cColorMenuItem Blue;
    /* 0x640 */ cRGBTitleMenuItem Title;
};

// An expandable item editing a t3Vector through three cFloatMenuItems. Size 0x674.
class cVectorMenuItem : public cExpandMenuItem {
public:
    cVectorMenuItem(int id, t3Vector* vector, float min, float max, const char* caption);
    tMIR input();
    void setCaption(const char* caption) { Title.setCaption(caption); }

    /* 0x5AC */ t3Vector* Vector;
    /* 0x5B0 */ float Min; // not set by the PS2 constructor
    /* 0x5B4 */ float Max; // not set by the PS2 constructor
    /* 0x5B8 */ cFloatMenuItem X;
    /* 0x5EC */ cFloatMenuItem Y;
    /* 0x620 */ cFloatMenuItem Z;
    /* 0x654 */ cVectorTitleMenuItem Title;
    /* 0x670 */ bool Normalize;
};

// The error message box (PSP name and layout, size 0x17C; the PSP has the instance gErrorMenu). Its destructor
// is implicit (July 17 has it in .gnu.linkonce.t._$_10cErrorMenu).
class cErrorMenu : public cMenu {
public:
    cErrorMenu();

    /* 0x130 */ cNullMenuItem Error;
    /* 0x14C */ cSpaceMenuItem Space;
    /* 0x164 */ cPopMenuItem Ok;
};

// A graph of draggable points, edited with the stick. Nothing in the game creates one, and its real
// name isn't known. Size 0x44.
class cUnknownGraphMenuItem : public cMenuItem {
public:
    cUnknownGraphMenuItem(int numPoints, int lockedX, int lockedY, int order, t2Vector* points,
                          const t2Vector& min, const t2Vector& max);
    tMIR input();
    tRect preRender();
    void render(const tRect& rect);
    void gainFocus(tMIGainFocus from);
    void setCaption(const char* caption) { Caption = caption; }  // descriptive name, as the other items

    /* 0x14 */ const char* Caption;
    /* 0x18 */ int NumPoints;
    /* 0x1C */ int LockedX;       // bit n set: point n can't be moved sideways
    /* 0x20 */ int LockedY;       // bit n set: point n can't be moved up or down
    /* 0x24 */ int CurrentPoint;
    /* 0x28 */ t2Vector* Points;
    /* 0x2C */ t2Vector Min;
    /* 0x34 */ t2Vector Max;
    /* 0x3C */ int Order;         // 1 or -1 keeps the y values rising or falling; 0 leaves them free
    /* 0x40 */ int Editing;
};

inline cFont& cMenuItem::getFont()
{
    return *Menu->MenuSys->Font;
}

inline cFont& cMenu::getFont()
{
    return *MenuSys->Font;
}

// cMenu::sortItems' compare function while it sorts (see docs/unnamed_symbols.md), and the qsort comparator that
// calls it on two item pointers (descriptive name).
extern int (*D_004A54BC)(cMenuItem*, cMenuItem*);
int compareItems(const void* a, const void* b); // descriptive name

#endif /* UTIL_MENU_H */
