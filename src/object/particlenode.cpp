#include "common.h"
#include "object/particlenode.h"

INCLUDE_ASM("object/particlenode", __13cParticleNodeiP15tInstanceRecordP17tMakeParticleDataP13cInstanceNode);

INCLUDE_ASM("object/particlenode", func_00357918);

INCLUDE_ASM("object/particlenode", func_00357950);

INCLUDE_ASM("object/particlenode", func_003579A8);

INCLUDE_ASM("object/particlenode", func_003579C8);

INCLUDE_ASM("object/particlenode", _$_17cMultiParticleMan);

INCLUDE_ASM("object/particlenode", addParticle__17cMultiParticleManiP13tParticleDatai);

INCLUDE_ASM("object/particlenode", func_00357AE8);

INCLUDE_ASM("object/particlenode", func_00357B10);

INCLUDE_ASM("object/particlenode", reset__17cMultiParticleMan);
#ifdef SKIP_ASM
void cMultiParticleMan::reset()
{
    for (int i = 0; i < 4; i++) {
        delete Particles[i];
        Particles[i] = 0;
    }
}
#endif

INCLUDE_ASM("object/particlenode", func_00357B90);

INCLUDE_ASM("object/particlenode", func_00357BF8);

INCLUDE_ASM("object/particlenode", func_00357C50);

INCLUDE_ASM("object/particlenode", func_00357CA8);

INCLUDE_ASM("object/particlenode", readFromReplayFrame__17cMultiParticleManP14cBxReplayFrame);

INCLUDE_ASM("object/particlenode", __14cMultiParticleP13tParticleDatai);

INCLUDE_ASM("object/particlenode", __14cMultiParticleP14cBxReplayFrame);

INCLUDE_ASM("object/particlenode", _$_14cMultiParticle);

INCLUDE_ASM("object/particlenode", setupMultiParticle__14cMultiParticle);

INCLUDE_ASM("object/particlenode", func_00358120);

INCLUDE_ASM("object/particlenode", func_00358140);

INCLUDE_ASM("object/particlenode", func_003581B8);

INCLUDE_ASM("object/particlenode", func_003581F0);

INCLUDE_ASM("object/particlenode", func_00358260);

INCLUDE_ASM("object/particlenode", func_00358380);

