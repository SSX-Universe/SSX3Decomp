// Out-of-line copies of the inlines in festateoptions.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/fepopup_1DDE78.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "festateoptions.h"
#endif
#include "fe/festateoptions.h"

INCLUDE_ASM("inline/festateoptions_1DDEE8", __15cFEStateOptions);

INCLUDE_ASM("inline/festateoptions_1DDEE8", _$_15cFEStateOptions);

#ifdef VERSION_EU200 // v2.00 overrides cUIState::onUpdate (it only calls it; its vtable slot 0x64)
INCLUDE_ASM("inline/festateoptions_1DDEE8", onUpdate__15cFEStateOptions);
#endif

INCLUDE_ASM("inline/festateoptions_1DDEE8", __19cFEStateOptionsGame);

INCLUDE_ASM("inline/festateoptions_1DDEE8", _$_19cFEStateOptionsGame);

INCLUDE_ASM("inline/festateoptions_1DDEE8", onLoseFocus__19cFEStateOptionsGameP8cUIState);

INCLUDE_ASM("inline/festateoptions_1DDEE8", __20cFEStateOptionsSound);

INCLUDE_ASM("inline/festateoptions_1DDEE8", _$_20cFEStateOptionsSound);

INCLUDE_ASM("inline/festateoptions_1DDEE8", onLoseFocus__20cFEStateOptionsSoundP8cUIState);

INCLUDE_ASM("inline/festateoptions_1DDEE8", __18cFEStateOptionsHUD);

INCLUDE_ASM("inline/festateoptions_1DDEE8", _$_18cFEStateOptionsHUD);

INCLUDE_ASM("inline/festateoptions_1DDEE8", onLoseFocus__18cFEStateOptionsHUDP8cUIState);

// The default constructor (never called).
INCLUDE_ASM("inline/festateoptions_1DDEE8", __25cFEStateOptionsController);

INCLUDE_ASM("inline/festateoptions_1DDEE8", _$_25cFEStateOptionsController);

INCLUDE_ASM("inline/festateoptions_1DDEE8", onLoseFocus__25cFEStateOptionsControllerP8cUIState);

INCLUDE_ASM("inline/festateoptions_1DDEE8", __23cFEStateOptionsSaveLoad);

INCLUDE_ASM("inline/festateoptions_1DDEE8", _$_23cFEStateOptionsSaveLoad);

#ifdef VERSION_EU200 // v2.00 overrides cUIState::onRender2D (it only calls it; its vtable slot 0x7C)
INCLUDE_ASM("inline/festateoptions_1DDEE8", onRender2D__23cFEStateOptionsSaveLoad);
#endif

INCLUDE_ASM("inline/festateoptions_1DDEE8", _$_27cFEStateOptionsDeviceSelect);

// The default constructor (never called).
INCLUDE_ASM("inline/festateoptions_1DDEE8", __27cFEStateOptionsDeviceSelect);
