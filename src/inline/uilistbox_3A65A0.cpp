// Out-of-line copies of the inlines in uilistbox.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/uithing_3A6548.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "uilistbox.h"
#endif
#include "ui/uilistbox.h"

INCLUDE_ASM("inline/uilistbox_3A65A0", __Q210cUIListBox12tAttrListBox);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ui/uilistbox.h (#pragma implementation).
#endif

INCLUDE_ASM("inline/uilistbox_3A65A0", __Q210cUIListBox13tListBoxEntry);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ui/uilistbox.h (#pragma implementation).
#endif

// cUIState::tAttrState's constructor (ui/uistate.h), out of line: cUIState's default constructor calls this copy.
#ifdef SKIP_ASM
#pragma implementation "uistate.h"
#endif
#include "ui/uistate.h"

INCLUDE_ASM("inline/uilistbox_3A65A0", __Q28cUIState10tAttrState);

#include "ui/uitext.h"

INCLUDE_ASM("inline/uilistbox_3A65A0", __Q27cUIText9tAttrText);
#ifdef SKIP_ASM
// The attribute byte's constructor, out of line: sets bit 2 (shadow) and clears the other flags.
cUIText::tAttrText::tAttrText()
{
    mShadow = 1;
    mUnicode = 0;
    mStaticColour = 0;
    mDisabledColour = 0;
    mEllipses = 0;
}
#endif

#include "ui/uitextscroll.h"

INCLUDE_ASM("inline/uilistbox_3A65A0", __Q213cUITextScroll15tAttrTextScroll);
#ifdef SKIP_ASM
// The attribute byte's constructor, out of line: clears the flag bits outside 0xC6.
cUITextScroll::tAttrTextScroll::tAttrTextScroll()
{
    mMode = kTextScroll;
    mShadow = 0;
    mUnicode = 0;
    mStaticColour = 0;
}
#endif
