// Out-of-line copies of the inlines in particle.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/plants_3964C8.
#ifdef SKIP_ASM
#pragma implementation "particle.h"
#endif
#include "common.h"
#include "render/particle.h"

INCLUDE_ASM("inline/particle_3965C0", getBoundBox__C14cStaticEmitter);
INCLUDE_ASM("inline/particle_3965C0", getPosition__C14cStaticEmitter);
INCLUDE_ASM("inline/particle_3965C0", setPosition__14cStaticEmitterRC8t4Vector);
INCLUDE_ASM("inline/particle_3965C0", getBaseEmitter__C25cBaseClass_DynamicEmitter);
INCLUDE_ASM("inline/particle_3965C0", setSeed__25cBaseClass_DynamicEmitterf);
INCLUDE_ASM("inline/particle_3965C0", numSubEmitters__C25cBaseClass_DynamicEmitter);
INCLUDE_ASM("inline/particle_3965C0", subEmitterId__C25cBaseClass_DynamicEmitter);
INCLUDE_ASM("inline/particle_3965C0", enabled__C25cBaseClass_DynamicEmitter);
INCLUDE_ASM("inline/particle_3965C0", setEnabled__25cBaseClass_DynamicEmitterb);
INCLUDE_ASM("inline/particle_3965C0", getEnabledCount__C25cBaseClass_DynamicEmitter);
INCLUDE_ASM("inline/particle_3965C0", getSubEmitterPosition__C25cBaseClass_DynamicEmitteri);
INCLUDE_ASM("inline/particle_3965C0", getSubEmitterVelocity__C25cBaseClass_DynamicEmitteri);
INCLUDE_ASM("inline/particle_3965C0", getSubEmitterPositionVelocity__C25cBaseClass_DynamicEmitteriRPC8t4VectorT2);
INCLUDE_ASM("inline/particle_3965C0", getSubEmitterPositionVelocity__C25cBaseClass_DynamicEmitteriR8t4VectorT2);

INCLUDE_ASM("inline/particle_3965C0", getSubEmitterPositionVelocityColour__C21cDynamicColourEmitteriRPC8t4VectorT2RPC11tByteColour);
INCLUDE_ASM("inline/particle_3965C0", getSubEmitterPositionVelocityColour__C21cDynamicColourEmitteriR8t4VectorT2R11tByteColour);
INCLUDE_ASM("inline/particle_3965C0", getSubEmitterColour__C21cDynamicColourEmitteri);
