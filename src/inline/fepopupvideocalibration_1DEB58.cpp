// Out-of-line copies of the inlines in fepopupvideocalibration.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "fepopupvideocalibration.h"
#endif
#include "fe/fepopupvideocalibration.h"

INCLUDE_ASM("inline/fepopupvideocalibration_1DEB58", _$_24cFEPopupVideoCalibration);

INCLUDE_ASM("inline/fepopupvideocalibration_1DEB58", onGainTransition__24cFEPopupVideoCalibrationb);

INCLUDE_ASM("inline/fepopupvideocalibration_1DEB58", onLoseTransition__24cFEPopupVideoCalibration);

INCLUDE_ASM("inline/fepopupvideocalibration_1DEB58", onCreateScreen__24cFEPopupVideoCalibration);

// The popup's two images, "brightps2" and "barsps2". An array: retail reloads the second through $gp after
// the first call, which a second scalar pointer doesn't reproduce.

INCLUDE_ASM("inline/fepopupvideocalibration_1DEB58", onInputBegin__24cFEPopupVideoCalibrationP8cUIInput);
