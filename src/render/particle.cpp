#include "common.h"
#include "bx/bxutil.h"
#include "eamath.h"
#include "bx/appman.h"
#include "render/particle.h"
#include "object/particlenode.h"
#include "bx/memman.h"
#include "replay/frameptr.h"

// Unnamed: the graphics blend mode for each emitter BlendMode (see docs/unnamed_symbols.md).
extern int D_0044B420[4];
#include "bx/bxutil.h"

INCLUDE_ASM("render/particle", init__16tParticleEmitteriiffRC8t4Vectorf);

INCLUDE_ASM("render/particle", randomize__16tParticleEmitter);
#ifdef SKIP_ASM
// Picks new random seeds, each in [1, 2).
void tParticleEmitter::randomize()
{
    SeedX0 = frand(1.0f) + 1.0f;
    SeedX1 = frand(1.0f) + 1.0f;
    SeedV0 = frand(1.0f) + 1.0f;
    SeedV1 = frand(1.0f) + 1.0f;
    SeedV2 = frand(1.0f) + 1.0f;
    SeedC0 = frand(1.0f) + 1.0f;
    SeedC1 = frand(1.0f) + 1.0f;
    SeedSize = frand(1.0f) + 1.0f;
    SeedLife = frand(1.0f) + 1.0f;
}
#endif

INCLUDE_ASM("render/particle", setSize__16tParticleEmitterfff);
#ifdef SKIP_ASM
void tParticleEmitter::setSize(float size, float finalSize, float sizeRandom)
{
    SizeR = sizeRandom;
    Size0 = size - sizeRandom * 1.5f;
    SizeFinalDelta = finalSize - size;
}
#endif

INCLUDE_ASM("render/particle", setLife__16tParticleEmitterff);
#ifdef SKIP_ASM
void tParticleEmitter::setLife(float minLife, float maxLife)
{
    LifeR = (maxLife - minLife) * Damp;
    Life0 = minLife * Damp - LifeR;
}
#endif

INCLUDE_ASM("render/particle", func_0036CE48);

INCLUDE_ASM("render/particle", func_0036CE58);

INCLUDE_ASM("render/particle", func_0036CE80);

INCLUDE_ASM("render/particle", setPlane__16tParticleEmitterRC8t4VectorN21);
#ifdef SKIP_ASM
// Particles start on the plane around center spanned by the two axes.
void tParticleEmitter::setPlane(const t4Vector& center, const t4Vector& axis0, const t4Vector& axis1)
{
    float scale = 2.0f;
    Position = center - (axis0 + axis1) * 3.0f;
    Xr0 = axis0 * scale;
    Xr1 = axis1 * scale;
}
#endif

INCLUDE_ASM("render/particle", func_0036CFA8);

INCLUDE_ASM("render/particle", stopMotion__16tParticleEmitter);
#ifdef SKIP_ASM
void tParticleEmitter::stopMotion()
{
    Xi = t4Vector::Zero;
}
#endif

INCLUDE_ASM("render/particle", func_0036D020);

INCLUDE_ASM("render/particle", func_0036D1F0);

INCLUDE_ASM("render/particle", setColour__16tParticleEmitterRC8t4VectorN31f);
#ifdef SKIP_ASM
void tParticleEmitter::setColour(const t4Vector& start, const t4Vector& end, const t4Vector& range0,
                                 const t4Vector& range1, float duration)
{
    C0 = start - (range0 + range1) * 1.5f;
    Ct = (end - start) / (duration * Damp);
    Cr0 = range0;
    Cr1 = range1;
}
#endif

INCLUDE_ASM("render/particle", setTime__16tParticleEmitterf);
#ifdef SKIP_ASM
void tParticleEmitter::setTime(float time)
{
    EndTime = time * Damp;
}
#endif

INCLUDE_ASM("render/particle", step__16tParticleEmitterf);
#ifdef SKIP_ASM
void tParticleEmitter::step(float time)
{
    EndTime += time * Damp;
}
#endif

INCLUDE_ASM("render/particle", func_0036D400__FRf);

INCLUDE_ASM("render/particle", stepContinous__16tParticleEmitterf);
#ifdef SKIP_ASM
// Steps time, then replaces each particle that ran out: moves the emitter on and re-seeds.
// 75.56%: retail copies the loop test in front of the loop; see docs/problematic_functions.md.
void tParticleEmitter::stepContinous(float time)
{
    step(time);
    while (NumParticles * TimeStep < EndTime) {
        EndTime -= TimeStep;
        Position += Xi;
        func_0036D400(SeedX0);
        func_0036D400(SeedX1);
        func_0036D400(SeedV0);
        func_0036D400(SeedV1);
        func_0036D400(SeedV2);
        func_0036D400(SeedC0);
        func_0036D400(SeedC1);
        func_0036D400(SeedSize);
        func_0036D400(SeedLife);
    }
}
#endif

INCLUDE_ASM("render/particle", calcBoundBox__16tParticleEmitterR9tBoundBox);

INCLUDE_ASM("render/particle", __14cStaticEmitter);
#ifdef SKIP_ASM
cStaticEmitter::cStaticEmitter()
{
    m_initialized = false;
    mCurrentFlipTexture = 0.0f;
}
#endif

INCLUDE_ASM("render/particle", setupEmitter__16tParticleEmitterRC8t4MatrixPC13tParticleDataR9tBoundBoxf);

INCLUDE_ASM("render/particle", setupEmitter__14cStaticEmitterRC8t4MatrixPC13tParticleData);
#ifdef SKIP_ASM
void cStaticEmitter::setupEmitter(const t4Matrix& transform, const tParticleData* data)
{
    mNumFlipTextures = data->NumFlipTextures;
    mFlipTextureRate = data->FlipTextureRate;
    TextureId = data->TextureId;
    BlendMode = data->BlendMode;
    // The emitter lasts until its last particle dies.
    Duration = data->Duration < 0.0f ? data->Duration : data->Duration + data->Life + data->LifeR * 0.5f;
    float endTime = data->Duration >= 0.0f ? data->Duration : data->Life + data->LifeR * 0.5f;
    Emitter.init(data->NumParticles, data->NumBlur, endTime, data->BlurStep,
                 t4Vector(data->ForceX, data->ForceY, data->ForceZ, 0.0f), data->Damp);
    Emitter.setupEmitter(transform, data, BoundBox, -1.0f);
}
#endif

INCLUDE_ASM("render/particle", func_00370708);

INCLUDE_ASM("render/particle", _$_14cStaticEmitter);
#ifdef SKIP_ASM
cStaticEmitter::~cStaticEmitter()
{
}
#endif

INCLUDE_ASM("render/particle", update__14cStaticEmitterf);
#ifdef SKIP_ASM
// Moves the particles on a tick (a negative duration never runs out) and advances the flipbook texture.
void cStaticEmitter::update(float elapsed)
{
    if (Duration == 0.0f) {
        return;
    }
    if (Duration < 0.0f) {
        Emitter.stepContinous(1.0f / cAppMan::getAppMan()->getTimerHz());
    } else {
        Emitter.step(1.0f / cAppMan::getAppMan()->getTimerHz());
        Duration -= 1.0f / cAppMan::getAppMan()->getTimerHz();
        if (Duration < 0.0f) {
            Duration = 0.0f;
        }
    }
    mCurrentFlipTexture += mFlipTextureRate * elapsed;
    if (static_cast<int>(mCurrentFlipTexture) >= mNumFlipTextures) {
        mCurrentFlipTexture = 0.0f;
    }
    m_initialized = true;
}
#endif

INCLUDE_ASM("render/particle", render__14cStaticEmitterRC9tBoundBoxRC8t4Vector);
#ifdef SKIP_ASM
void cStaticEmitter::render(const tBoundBox& box, const t4Vector& position)
{
    BoundBox = box;
    Emitter.Position = position;
    render();
}
#endif

INCLUDE_ASM("render/particle", render__14cStaticEmitter);
#ifdef SKIP_ASM
// Draws the emitter with its own draw state unless its bounding box is entirely outside the view.
void cStaticEmitter::render()
{
    cGraphicsMan* graphics = D_004A5B80;
    if (graphics->ClipBoundBox(BoundBox.MinPoint, BoundBox.MaxPoint, graphics->GetNetMatrix()) == 1) {
        return;
    }
    if (!m_initialized) {
        return;
    }
    int blendMode = D_0044B420[BlendMode];
    graphics->PushDrawState();
    graphics->SetDrawLayer(7);
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(0, 0, 0x14);
    graphics->SetBlendMode(blendMode);
    graphics->SetTexture(D_004A5B80->getEffectTexMap(TextureId + static_cast<int>(mCurrentFlipTexture)), 0);
    graphics->RenderParticleEmitter(Emitter);
    graphics->PopDrawState();
}
#endif

INCLUDE_ASM("render/particle", writeToReplayFrame__14cStaticEmitterP14cBxReplayFrame);
#ifdef SKIP_ASM
void cStaticEmitter::writeToReplayFrame(cBxReplayFrame* frame)
{
    tStaticEmitterReplayData data;
    data.Duration = Duration;
    data.EndTime = Emitter.EndTime;
    data.Initialized = m_initialized;
    frame->write(reinterpret_cast<const char*>(&data), sizeof(data));
}
#endif

INCLUDE_ASM("render/particle", readFromReplayFrame__14cStaticEmitterP14cBxReplayFrame);
#ifdef SKIP_ASM
void cStaticEmitter::readFromReplayFrame(cBxReplayFrame* frame)
{
    tStaticEmitterReplayData data;
    frame->read(reinterpret_cast<char*>(&data), sizeof(data));
    Duration = data.Duration;
    Emitter.EndTime = data.EndTime;
    Emitter.calcBoundBox(BoundBox);
    m_initialized = data.Initialized;
}
#endif

INCLUDE_ASM("render/particle", __25cBaseClass_DynamicEmitter);
#ifdef SKIP_ASM
cBaseClass_DynamicEmitter::cBaseClass_DynamicEmitter()
    : mNumFlipTextures(0),
      mCurrentFlipTexture(0.0f),
      mFlipTextureRate(0.0f),
      m_initialized(false),
      m_enabled(true),
      m_numSubEmitters(-1),
      m_subEmitterId(0),
      m_positions(0),
      m_velocities(0),
      m_enabledCount(0)
{
}
#endif

INCLUDE_ASM("render/particle", _$_25cBaseClass_DynamicEmitter);
#ifdef SKIP_ASM
cBaseClass_DynamicEmitter::~cBaseClass_DynamicEmitter()
{
    purge(true);
}
#endif

INCLUDE_ASM("render/particle", Allocate__25cBaseClass_DynamicEmitter);
#ifdef SKIP_ASM
void cBaseClass_DynamicEmitter::Allocate()
{
    t4Vector*& positions = m_positions;
    positions = new ("DynEmitterData Positions", 0, 0) t4Vector[m_numSubEmitters];
    t4Vector*& velocities = m_velocities;
    velocities = new ("DynEmitterData Velocities", 0, 0) t4Vector[m_numSubEmitters];
}
#endif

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

INCLUDE_ASM("render/particle", reset__25cBaseClass_DynamicEmitter);
#ifdef SKIP_ASM
void cBaseClass_DynamicEmitter::reset()
{
    m_subEmitterId = 0;
    for (int i = 0; i < m_numSubEmitters; i++)
    {
        m_positions[i] = t4Vector::Zero;
        m_velocities[i] = t4Vector::Zero;
        m_subEmitterId = 0;
        m_enabledCount = 0;
    }
}
#endif

INCLUDE_ASM("render/particle", setupEmitter__25cBaseClass_DynamicEmitterPC13tParticleDataf);

INCLUDE_ASM("render/particle", updateBASE__25cBaseClass_DynamicEmitterPC8t4VectorT1bf);
#ifdef SKIP_ASM
// Restarts the next sub-emitter at the given (or last) position and velocity. The velocity's w is the
// sub-emitter's life state (0 while disabled), and m_enabledCount counts the live ones.
void cBaseClass_DynamicEmitter::updateBASE(const t4Vector* position, const t4Vector* velocity, bool enabled,
                                           float time)
{
    if (!m_enabled) {
        return;
    }
    bool wasEnabled = m_velocities[m_subEmitterId].w > 0.0f;
    if (wasEnabled) {
        if (!enabled) {
            m_enabledCount--;
        }
    } else if (enabled) {
        m_enabledCount++;
    }
    if (position != 0) {
        m_currPosition = *position;
    } else {
        position = &m_currPosition;
    }
    if (velocity != 0) {
        m_currVelocity = *velocity;
    } else {
        velocity = &m_currVelocity;
    }
    m_positions[m_subEmitterId] = *position;
    m_positions[m_subEmitterId].w = 0.0f;
    m_velocities[m_subEmitterId] = *velocity;
    m_velocities[m_subEmitterId].w = enabled ? frand(1.0f) + 1.0f : 0.0f;
    if (--m_subEmitterId < 0) {
        m_subEmitterId = m_numSubEmitters - 1;
    }
    mCurrentFlipTexture += mFlipTextureRate * time;
    if (static_cast<int>(mCurrentFlipTexture) >= mNumFlipTextures) {
        mCurrentFlipTexture = 0.0f;
    }
}
#endif

INCLUDE_ASM("render/particle", func_00371268);

INCLUDE_ASM("render/particle", writeToReplayFrame__25cBaseClass_DynamicEmitterP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBaseClass_DynamicEmitter::writeToReplayFrame(cBxReplayFrame* frame)
{
    tDynamicEmitterReplayData data;
    data.Duration = Duration;
    data.EndTime = m_emitter.EndTime;
    data.Initialized = m_initialized;
    data.Enabled = m_enabled;
    data.SubEmitterId = m_subEmitterId;
    frame->write(reinterpret_cast<const char*>(&data), sizeof(data));
}
#endif

INCLUDE_ASM("render/particle", readFromReplayFrame__25cBaseClass_DynamicEmitterP14cBxReplayFrame);
#ifdef SKIP_ASM
void cBaseClass_DynamicEmitter::readFromReplayFrame(cBxReplayFrame* frame)
{
    tDynamicEmitterReplayData data;
    frame->read(reinterpret_cast<char*>(&data), sizeof(data));
    Duration = data.Duration;
    m_emitter.EndTime = data.EndTime;
    m_initialized = data.Initialized;
    m_enabled = data.Enabled;
    m_subEmitterId = data.SubEmitterId;
}
#endif

INCLUDE_ASM("render/particle", render__15cDynamicEmitter12eGMDrawLayer);
#ifdef SKIP_ASM
// Draws the particles with the emitter's own draw state, if it has any and its texture is loaded.
void cDynamicEmitter::render(eGMDrawLayer layer)
{
    if (m_enabled && m_enabledCount) {
        cGraphicsMan* graphics = D_004A5B80;
        int textureId = graphics->getEffectTexMap(TextureId + static_cast<int>(mCurrentFlipTexture));
        if (textureId >= 0) {
            // sDrawState::blendMode and setDrawLayer written out, as in cDynamicColourEmitter::render.
            mDrawState.Unknown0[1] = (mDrawState.Unknown0[1] & ~0x7C) | ((D_0044B420[BlendMode] << 2) & 0x7C);
            mDrawState.Unknown8 = (mDrawState.Unknown8 & ~0x3E0) | ((layer << 5) & 0x3E0);
            mDrawState.m_textureState.m_texid[0] = textureId;
            graphics->PushDrawState();
            graphics->SetDrawState(mDrawState);
            graphics->RenderDynamicParticleEmitter(this);
            graphics->PopDrawState();
        }
    }
}
#endif

INCLUDE_ASM("render/particle", __21cDynamicColourEmitter);
#ifdef SKIP_ASM
cDynamicColourEmitter::cDynamicColourEmitter()
{
    m_IsAvalanche = false;
    m_colours = 0;
}
#endif

INCLUDE_ASM("render/particle", _$_21cDynamicColourEmitter);
#ifdef SKIP_ASM
cDynamicColourEmitter::~cDynamicColourEmitter()
{
    cDynamicColourEmitter::purge(false);
}
#endif

INCLUDE_ASM("render/particle", Allocate__21cDynamicColourEmitter);
#ifdef SKIP_ASM
void cDynamicColourEmitter::Allocate()
{
    // Retail takes m_colours' address before the base call (it keeps this + 0x204 in a saved register).
    tUnknownByteColour** colours = &m_colours;
    cBaseClass_DynamicEmitter::Allocate();
    *colours = new ("DynEmitterData Colours", 0, 0) tUnknownByteColour[m_numSubEmitters];
}
#endif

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

INCLUDE_ASM("render/particle", reset__21cDynamicColourEmitter);
#ifdef SKIP_ASM
void cDynamicColourEmitter::reset()
{
    cBaseClass_DynamicEmitter::reset();
    for (int i = 0; i < m_numSubEmitters; i++) {
        static tUnknownByteColour clear(0, 0, 0, 0);
        m_colours[i] = clear;
    }
}
#endif

INCLUDE_ASM("render/particle", render__21cDynamicColourEmitter12eGMDrawLayer);
#ifdef SKIP_ASM
// Draws the particles with the emitter's own draw state, if it has any and its texture is loaded.
void cDynamicColourEmitter::render(eGMDrawLayer layer)
{
    if (m_enabled && m_enabledCount) {
        cGraphicsMan* graphics = D_004A5B80;
        int textureId = graphics->getEffectTexMap(TextureId + static_cast<int>(mCurrentFlipTexture));
        if (textureId >= 0) {
            // sDrawState::blendMode and setDrawLayer written out: through the inline methods retail's load order
            // does not come out.
            mDrawState.Unknown0[1] = (mDrawState.Unknown0[1] & ~0x7C) | ((D_0044B420[BlendMode] << 2) & 0x7C);
            mDrawState.Unknown8 = (mDrawState.Unknown8 & ~0x3E0) | ((layer << 5) & 0x3E0);
            mDrawState.m_textureState.m_texid[0] = textureId;
            graphics->PushDrawState();
            graphics->SetDrawState(mDrawState);
            graphics->RenderDynamicParticleEmitter(this);
            graphics->PopDrawState();
        }
    }
}
#endif

INCLUDE_ASM("render/particle", update__21cDynamicColourEmitterPC8t4VectorN21bf);
#ifdef SKIP_ASM
// Stores the next particle's colour as clamped bytes, then runs the base update.
void cDynamicColourEmitter::update(const t4Vector* position, const t4Vector* velocity, const t4Vector* colour,
                                   bool enabled, float time)
{
    if (colour != 0) {
        m_currColour = *colour;
    } else {
        colour = &m_currColour;
    }
    float alphaScaled = colour->w * 255.0f;
    float alpha = alphaScaled >= 0.0f ? (alphaScaled <? 255.0f) : 0.0f;
    m_colours[m_subEmitterId].a = static_cast<int>(alpha);
    float redScaled = colour->x * 255.0f;
    float red = redScaled >= 0.0f ? (redScaled <? 255.0f) : 0.0f;
    m_colours[m_subEmitterId].r = static_cast<int>(red);
    float greenScaled = colour->y * 255.0f;
    float green = greenScaled >= 0.0f ? (greenScaled <? 255.0f) : 0.0f;
    m_colours[m_subEmitterId].g = static_cast<int>(green);
    float blueScaled = colour->z * 255.0f;
    float blue = blueScaled >= 0.0f ? (blueScaled <? 255.0f) : 0.0f;
    m_colours[m_subEmitterId].b = static_cast<int>(blue);
    updateBASE(position, velocity, enabled, time);
}
#endif

