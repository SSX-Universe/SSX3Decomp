# The ui inline-copy block after ui/uivector (leads, not settled)

From 0x3A3F08 (just after ui/uivector) to 0x3A5A98 (before ui/uistate) retail has about 170 small functions that
are out-of-line copies of header inlines: cListNode, cList, cUIThing's accessors (isActive, setVisible, getPivot,
...), cListOp* onListNode, then after the one-function "ui/uipair" unit at 0x3A5508 cUIListBox's accessors and
more. (The one-function unit at 0x3A5508 was called ui/uipair until 2026-12-01; it only holds the inline
cUIPair::tAttrPair constructor, and the real ui/uipair is the cUIPair run at 0x39BAB0.) They are all one-function
`_Unknown` units today, so the stuck tasks for them (e.g. ~cListNode 0x3A47F8,
~cListOpSetFocus 0x3A4D40, cUIThing() 0x3A4900, ~cEffectLink elsewhere) say "waits for split".

What is known:

- The data between ui/uivector's and world/world's (0x004941B8-0x00494D58) holds the vtables of cUISlider
  (0x494348, July 17's 0xC0-byte vtable), cUIPair (0x494868), cUIGroup (0x4949E8) and cUIIcon (0x494AA8): classes
  whose virtuals are all inline, so their vtables go wherever the inlines are emitted.
- The style guide's mechanism fits: a unit that starts with `#pragma implementation "<header>.h"` emits every
  inline of that header as a normal function (docs/style_guide.md, inline copies).
- The ui units run alphabetically up to ui/uivector (uianimation, uidef, uiengine, uigroup, uiicon, uilistbox,
  uimenu, uipair, uiprogress, uiscreen, uisound, uistatestack, uithing, uitext, uitextscroll, uivector), then this
  block, more copies, ui/uistate. July 17's assert paths also name the header ui/uislider.h.

Not known: which file (or files) the block before ui/uipair is, and where ui/uipair and the copies after it really
start and end. Settling it needs the order of the classes in the block compared with each header's inline order
(the pragma emits a header's inlines in declaration order), and the data/rodata boundaries.
