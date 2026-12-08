#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "plants.h"
#endif
#include "render/plants.h"

// Out-of-line copies of the inlines in render/plants.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cPlants", Enable__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", SwayAmplitude__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", SwayOffset__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", BranchAmplitude__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", RotationAmplitude__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", PositionScale__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", SwayFrequency__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", RotationFrequency__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", BranchFrequency__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", BranchFrequency2__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", SwayDirection__7cPlants);

INCLUDE_ASM("_Unknown/cPlants", BranchDirection__7cPlants);
