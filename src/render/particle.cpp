#include "common.h"
#include "render/particle.h"

INCLUDE_ASM("render/particle", setupEmitter__14cStaticEmitterRC8t4MatrixPC13tParticleData);

INCLUDE_ASM("render/particle", func_00370708);

INCLUDE_ASM("render/particle", func_00370758);

INCLUDE_ASM("render/particle", func_00370788);

INCLUDE_ASM("render/particle", func_00370888);

INCLUDE_ASM("render/particle", func_003708C0);

INCLUDE_ASM("render/particle", func_00370AA8);

INCLUDE_ASM("render/particle", readFromReplayFrame__14cStaticEmitterP14cBxReplayFrame);

INCLUDE_ASM("render/particle", __25cBaseClass_DynamicEmitter);

INCLUDE_ASM("render/particle", func_00370C08);

INCLUDE_ASM("render/particle", cBaseClass_DynamicEmitter_Allocate);

INCLUDE_ASM("render/particle", purge__25cBaseClass_DynamicEmitterb);
#ifdef SKIP_ASM
void cBaseClass_DynamicEmitter::purge(bool full)
{
    if (m_positions)
    {
        delete[] m_positions;
        m_positions = 0;
    }
    if (m_velocities)
    {
        delete[] m_velocities;
        m_velocities = 0;
    }
    if (full)
    {
        m_numSubEmitters = -1;
        m_initialized = false;
    }
}
#endif

INCLUDE_ASM("render/particle", cBaseClass_DynamicEmitter_reset);

INCLUDE_ASM("render/particle", setupEmitter__25cBaseClass_DynamicEmitterPC13tParticleDataf);

INCLUDE_ASM("render/particle", func_003710D0);

INCLUDE_ASM("render/particle", func_00371268);

INCLUDE_ASM("render/particle", writeToReplayFrame__25cBaseClass_DynamicEmitterP14cBxReplayFrame);

INCLUDE_ASM("render/particle", readFromReplayFrame__25cBaseClass_DynamicEmitterP14cBxReplayFrame);

INCLUDE_ASM("render/particle", render__15cDynamicEmitter12eGMDrawLayer);

INCLUDE_ASM("render/particle", __21cDynamicColourEmitter);

INCLUDE_ASM("render/particle", _$_21cDynamicColourEmitter);

INCLUDE_ASM("render/particle", cDynamicColourEmitter_Allocate);

INCLUDE_ASM("render/particle", purge__21cDynamicColourEmitterb);
#ifdef SKIP_ASM
void cDynamicColourEmitter::purge(bool full)
{
    if (m_colours)
    {
        delete[] m_colours;
        m_colours = 0;
    }
    cBaseClass_DynamicEmitter::purge(full);
}
#endif

INCLUDE_ASM("render/particle", cDynamicColourEmitter_reset);

INCLUDE_ASM("render/particle", func_00371688);

INCLUDE_ASM("render/particle", update__21cDynamicColourEmitterPC8t4VectorN21bf);

