#include "common.h"
#include "bx/bxutil.h"
#include "eamath.h"
#include "bx/appman.h"
#include "render/particle.h"
#include "object/particlenode.h"
#include "bx/memman.h"
#include "replay/frameptr.h"

// Unnamed: the graphics blend mode for each emitter BlendMode (see docs/unnamed_symbols.md).
#include "bx/bxutil.h"

// The draw-state blend mode for each emitter BlendMode (July 17 assert and PSP DWARF name; PSP has int[3]).
int gBlendTable[4] = { 7, 5, 9, 0 };

INCLUDE_ASM("render/particle", init__16tParticleEmitteriiffRC8t4Vectorf);
#ifdef SKIP_ASM
void tParticleEmitter::init(int numParticles, int numBlur, float endTime, float blurStep, const t4Vector& force,
                            float damp)
{
    NumParticles = numParticles;
    NumBlur = numBlur;
    TimeStep = endTime * damp / (float)numParticles;
    Force = force / damp / damp;
    Damp = damp;
    BlurAlpha = 1.0f / (float)NumBlur;
    BlurStep = blurStep * damp;
    UpperUV = t4Vector::Zero;
    LowerUV = t4Vector(1.0f, 1.0f, 0.0f, 0.0f);
}
#endif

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

INCLUDE_ASM("render/particle", setEternal__16tParticleEmitter);
#ifdef SKIP_ASM
void tParticleEmitter::setEternal()
{
    LifeR = 0.0f;
    Life0 = 1.0e20f;
}
#endif

INCLUDE_ASM("render/particle", setPoint__16tParticleEmitterRC8t4Vector);
#ifdef SKIP_ASM
void tParticleEmitter::setPoint(const t4Vector& point)
{
    Position = point;
    Xr0 = t4Vector::Zero;
    Xr1 = t4Vector::Zero;
}
#endif

INCLUDE_ASM("render/particle", setLine__16tParticleEmitterRC8t4VectorT1);
#ifdef SKIP_ASM
void tParticleEmitter::setLine(const t4Vector& start, const t4Vector& end)
{
    // Retail takes Zero's address before the vector math.
    const t4Vector& zero = t4Vector::Zero;
    Position = start * 2.0f - end;
    Xr0 = end - start;
    Xr1 = zero;
}
#endif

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

INCLUDE_ASM("render/particle", setMotion__16tParticleEmitterRC8t4Vectorf);
#ifdef SKIP_ASM
void tParticleEmitter::setMotion(const t4Vector& motion, float duration)
{
    Xi = motion * TimeStep / (duration * Damp);
}
#endif

INCLUDE_ASM("render/particle", stopMotion__16tParticleEmitter);
#ifdef SKIP_ASM
void tParticleEmitter::stopMotion()
{
    Xi = t4Vector::Zero;
}
#endif

INCLUDE_ASM("render/particle", setVelocity__16tParticleEmitterRC8t4Vectorf);
#ifdef SKIP_ASM
// A random cone around velocity: spread is the half-width as a fraction of the speed. The ?: picks between two
// cross products (not two axes): the join after them is what keeps the Zero and 1.5 set-up below the normalise.
void tParticleEmitter::setVelocity(const t4Vector& velocity, float spread)
{
    V0 = velocity / Damp;
    float speed = ~V0;
    t4Vector side = !(velocity.x != 0.0f ? velocity % t4Vector::YAxis : velocity % t4Vector::XAxis);
    Vr0 = side * spread * speed;
    Vr1 = V0 % side * spread;
    Vr2 = t4Vector::Zero;
    V0 -= (Vr0 + Vr1 + Vr2) * 1.5f;
}
#endif

INCLUDE_ASM("render/particle", setVelocity__16tParticleEmitterRC8t4VectorN31);
#ifdef SKIP_ASM
void tParticleEmitter::setVelocity(const t4Vector& velocity, const t4Vector& range0, const t4Vector& range1,
                                   const t4Vector& range2)
{
    Vr0 = range0 / Damp;
    float scale = 1.5f;
    Vr1 = range1 / Damp;
    Vr2 = range2 / Damp;
    V0 = velocity / Damp - (Vr0 + Vr1 + Vr2) * scale;
}
#endif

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

INCLUDE_ASM("render/particle", nextRand__16tParticleEmitterRf);
#ifdef SKIP_ASM
float tParticleEmitter::nextRand(float& seed)
{
    seed = EA::Math::fVURandom(seed);
    return seed;
}
#endif

INCLUDE_ASM("render/particle", stepContinous__16tParticleEmitterf);
#ifdef SKIP_ASM
// Steps time, then replaces each particle that ran out: moves the emitter on and re-seeds. The loop test is
// written out in front of the body (retail copies it); nextRand returns the new seed, which keeps $f0 busy at the exit test.
void tParticleEmitter::stepContinous(float time)
{
    step(time);
    for (;;) {
        float timeStep = TimeStep;
        float endTime = EndTime;
        if (!((float)NumParticles * timeStep < endTime))
            break;
        EndTime = endTime - timeStep;
        Position += Xi;
        nextRand(SeedX0);
        nextRand(SeedX1);
        nextRand(SeedV0);
        nextRand(SeedV1);
        nextRand(SeedV2);
        nextRand(SeedC0);
        nextRand(SeedC1);
        nextRand(SeedSize);
        nextRand(SeedLife);
    }
}
#endif

INCLUDE_ASM("render/particle", calcBoundBox__16tParticleEmitterR9tBoundBox);
#ifdef SKIP_ASM
// A box round every particle the emitter can make over its life: the spawn box (the random seeds are in [1, 2)),
// moved along each corner's path to the end of the longest life (the drag time capped at 2.7) and to each axis's
// turning point, where the drag curve stops the motion, when that comes first.
void tParticleEmitter::calcBoundBox(tBoundBox& box)
{
    float lifeA = Life0 + LifeR;
    float lifeB = Life0 + LifeR * 2.0f;
    float life = lifeA > lifeB ? lifeA : lifeB;

    box.MinPoint = box.MaxPoint = Position + Xr0 + Xr1;
    box.add(Position + Xr0 * 2.0f + Xr1);
    box.add(Position + Xr0 + Xr1 * 2.0f);
    box.add(Position + Xr0 * 2.0f + Xr1 * 2.0f);
    box.add(Position + Xr0 * 2.0f + Xr1 + Xi * static_cast<float>(NumParticles));
    box.add(Position + Xr0 + Xr1 * 2.0f + Xi * static_cast<float>(NumParticles));
    box.add(Position + Xr0 * 2.0f + Xr1 * 2.0f + Xi * static_cast<float>(NumParticles));
    tBoundBox start = box;

    tBoundBox velocity;
    velocity.MinPoint = velocity.MaxPoint = V0 + Vr0 + Vr1 + Vr2;
    velocity.add(V0 + Vr0 * 2.0f + Vr1 + Vr2);
    velocity.add(V0 + Vr0 + Vr1 * 2.0f + Vr2);
    velocity.add(V0 + Vr0 + Vr1 + Vr2 * 2.0f);
    velocity.add(V0 + Vr0 * 2.0f + Vr1 * 2.0f + Vr2);
    velocity.add(V0 + Vr0 * 2.0f + Vr1 + Vr2 * 2.0f);
    velocity.add(V0 + Vr0 + Vr1 * 2.0f + Vr2 * 2.0f);
    velocity.add(V0 + Vr0 * 2.0f + Vr1 * 2.0f + Vr2 * 2.0f);

    t4Vector offsetMax = Force - velocity.MaxPoint;
    t4Vector offsetMin = Force - velocity.MinPoint;
    // Where each corner is at the end of the longest life, then at each axis's turning point; the drag curve
    // is t * (0.113 * t - 0.73).
    {
        float drag = (life <? 2.7f) * ((life <? 2.7f) * 0.113f + -0.73f);
        box.add(start.MinPoint + Force * life + offsetMax * drag);
        box.add(start.MinPoint + Force * life + offsetMin * drag);
        box.add(start.MaxPoint + Force * life + offsetMax * drag);
        box.add(start.MaxPoint + Force * life + offsetMin * drag);
    }

    float turnX0 = (Force.x / (velocity.MinPoint.x - Force.x) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnX1 = (Force.x / (velocity.MaxPoint.x - Force.x) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnY0 = (Force.y / (velocity.MinPoint.y - Force.y) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnY1 = (Force.y / (velocity.MaxPoint.y - Force.y) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnZ0 = (Force.z / (velocity.MinPoint.z - Force.z) - -0.73f) * (1.0f / (2.0f * 0.113f));
    float turnZ1 = (Force.z / (velocity.MaxPoint.z - Force.z) - -0.73f) * (1.0f / (2.0f * 0.113f));
    if (turnX0 > 0.0f) {
        turnX0 = turnX0 <? 2.7f;
        {
            float drag = turnX0 * (turnX0 * 0.113f + -0.73f);
            box.add(start.MinPoint + Force * turnX0 + offsetMax * drag);
            box.add(start.MinPoint + Force * turnX0 + offsetMin * drag);
            box.add(start.MaxPoint + Force * turnX0 + offsetMax * drag);
            box.add(start.MaxPoint + Force * turnX0 + offsetMin * drag);
        }
    }
    if (turnX1 > 0.0f) {
        turnX1 = turnX1 <? 2.7f;
        {
            float drag = turnX1 * (turnX1 * 0.113f + -0.73f);
            box.add(start.MinPoint + Force * turnX1 + offsetMax * drag);
            box.add(start.MinPoint + Force * turnX1 + offsetMin * drag);
            box.add(start.MaxPoint + Force * turnX1 + offsetMax * drag);
            box.add(start.MaxPoint + Force * turnX1 + offsetMin * drag);
        }
    }
    if (turnY0 > 0.0f) {
        turnY0 = turnY0 <? 2.7f;
        {
            float drag = turnY0 * (turnY0 * 0.113f + -0.73f);
            box.add(start.MinPoint + Force * turnY0 + offsetMax * drag);
            box.add(start.MinPoint + Force * turnY0 + offsetMin * drag);
            box.add(start.MaxPoint + Force * turnY0 + offsetMax * drag);
            box.add(start.MaxPoint + Force * turnY0 + offsetMin * drag);
        }
    }
    if (turnY1 > 0.0f) {
        turnY1 = turnY1 <? 2.7f;
        {
            float drag = turnY1 * (turnY1 * 0.113f + -0.73f);
            box.add(start.MinPoint + Force * turnY1 + offsetMax * drag);
            box.add(start.MinPoint + Force * turnY1 + offsetMin * drag);
            box.add(start.MaxPoint + Force * turnY1 + offsetMax * drag);
            box.add(start.MaxPoint + Force * turnY1 + offsetMin * drag);
        }
    }
    if (turnZ0 > 0.0f) {
        turnZ0 = turnZ0 <? 2.7f;
        {
            float drag = turnZ0 * (turnZ0 * 0.113f + -0.73f);
            box.add(start.MinPoint + Force * turnZ0 + offsetMax * drag);
            box.add(start.MinPoint + Force * turnZ0 + offsetMin * drag);
            box.add(start.MaxPoint + Force * turnZ0 + offsetMax * drag);
            box.add(start.MaxPoint + Force * turnZ0 + offsetMin * drag);
        }
    }
    if (turnZ1 > 0.0f) {
        turnZ1 = turnZ1 <? 2.7f;
        {
            float drag = turnZ1 * (turnZ1 * 0.113f + -0.73f);
            box.add(start.MinPoint + Force * turnZ1 + offsetMax * drag);
            box.add(start.MinPoint + Force * turnZ1 + offsetMin * drag);
            box.add(start.MaxPoint + Force * turnZ1 + offsetMax * drag);
            box.add(start.MaxPoint + Force * turnZ1 + offsetMin * drag);
        }
    }
}
#endif

INCLUDE_ASM("render/particle", __14cStaticEmitter);
#ifdef SKIP_ASM
cStaticEmitter::cStaticEmitter()
{
    m_initialized = false;
    mCurrentFlipTexture = 0.0f;
}
#endif

INCLUDE_ASM("render/particle", setupEmitter__16tParticleEmitterRC8t4MatrixPC13tParticleDataR9tBoundBoxf);
#ifdef SKIP_ASM
// Sets the emitter up from a particle effect's data, in the space of transform. A seed below 0 picks random seeds;
// otherwise it becomes SeedX0. An effect with a negative Duration starts at its average life.
void tParticleEmitter::setupEmitter(const t4Matrix& transform, const tParticleData* data, tBoundBox& box,
                                    float seed)
{
    setSize(data->Size, data->SizeFinal, data->SizeR);
    setLife(data->Life - data->LifeR * 0.5f, data->Life + data->LifeR * 0.5f);
    if (seed < 0.0f) {
        randomize();
    } else {
        SeedX0 = seed;
    }
    stopMotion();
    Position = transform * t4Vector(data->OffX, data->OffY, data->OffZ, 1.0f);
    Xr0 = transform * t4Vector(data->R0X, data->R0Y, data->R0Z, 0.0f);
    Xr1 = transform * t4Vector(data->R1X, data->R1Y, data->R1Z, 0.0f);
    Position -= (Xr0 + Xr1) * 1.5f;
    V0 = transform * t4Vector(data->VelX, data->VelY, data->VelZ, 0.0f) / data->Damp;
    Vr0 = transform * t4Vector(data->R0VX, data->R0VY, data->R0VZ, 0.0f) / data->Damp;
    Vr1 = transform * t4Vector(data->R1VX, data->R1VY, data->R1VZ, 0.0f) / data->Damp;
    Vr2 = transform * t4Vector(data->R2VX, data->R2VY, data->R2VZ, 0.0f) / data->Damp;
    V0 -= (Vr0 + Vr1 + Vr2) * 1.5f;
    setColour(128.0f * t4Vector(data->StartColR, data->StartColG, data->StartColB, data->StartColA),
              128.0f * t4Vector(data->EndColR, data->EndColG, data->EndColB, data->EndColA),
              128.0f * t4Vector(data->R0R, data->R0G, data->R0B, data->R0A),
              128.0f * t4Vector(data->R1R, data->R1G, data->R1B, data->R1A), data->Life + data->LifeR * 0.5f);
    setTime(data->Duration < 0.0f ? data->Life + data->LifeR * 0.5f : 0.0f);
    calcBoundBox(box);
}
#endif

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

INCLUDE_ASM("render/particle", setTime__14cStaticEmitterf);
#ifdef SKIP_ASM
void cStaticEmitter::setTime(float duration)
{
    if (duration == 0.0f) {
        Emitter.setTime(0.0f);
    } else {
        Duration = duration;
        Emitter.setTime(duration);
    }
}
#endif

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
    cGraphicsMan* graphics = GrMan;
    if (graphics->ClipBoundBox(BoundBox.MinPoint, BoundBox.MaxPoint, graphics->GetNetMatrix()) == 1) {
        return;
    }
    if (!m_initialized) {
        return;
    }
    int blendMode = gBlendTable[BlendMode];
    graphics->PushDrawState();
    graphics->SetDrawLayer(GM_DRAWLAYER_TRACK_MODELS);
    graphics->SetDepthMask(1);
    graphics->SetPixelTest(0, 0, 0x14);
    graphics->SetBlendMode(blendMode);
    graphics->SetTexture(GrMan->getEffectTexMap(TextureId + static_cast<int>(mCurrentFlipTexture)), 0);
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
#ifdef SKIP_ASM
// EA::Math::fCeil with the truncation's asm written in place (DevvyDont's CeilF form).
static inline float emitterCeil(float x)
{
    float t;
    asm("cvt.w.s %0, %1\n\tcvt.s.w %0, %0" : "=f"(t) : "f"(x));
    if (t < x) {
        t += 1.0f;
    }
    return t;
}

// One sub-emitter is restarted each 60th of a second, so there is one for each frame a particle batch lives.
void cBaseClass_DynamicEmitter::setupEmitter(const tParticleData* data, float time)
{
    mNumFlipTextures = data->NumFlipTextures;
    mFlipTextureRate = data->FlipTextureRate;
    if (mNumFlipTextures >= 2) {
        float frame = mNumFlipTextures;
        frame *= frand(1.0f);
        mCurrentFlipTexture = frame;
    } else {
        mCurrentFlipTexture = 0.0f;
    }
    TextureId = data->TextureId;
    BlendMode = data->BlendMode;
    Duration = data->Duration < 0.0f ? data->Duration : data->Duration + data->Life + data->LifeR * 0.5f;
    float life = data->Duration;
    bool resized = false;
    if (!(life >= 0.0f)) {
        life = data->Life + data->LifeR * 0.5f;
    }
    float frames = life * 60.0f;
    if (m_numSubEmitters != static_cast<int>(emitterCeil(frames))) {
        m_numSubEmitters = static_cast<int>(emitterCeil(frames));
        resized = true;
    }
    m_currPosition = t4Vector::Zero;
    m_currVelocity = t4Vector::Zero;
    m_currColour = t4Vector::Zero;
    float endTime = data->Duration >= 0.0f ? data->Duration : data->Life + data->LifeR * 0.5f;
    m_emitter.init(data->NumParticles * m_numSubEmitters, data->NumBlur,
                   endTime, data->BlurStep,
                   t4Vector(data->ForceX, data->ForceY, data->ForceZ, 0.0f), data->Damp);
    m_emitter.setupEmitter(t4Matrix::Identity, data, m_boundBox, time);
    if (resized) {
        purge(false);
        Allocate();
        reset();
    }
    m_initialized = true;
    mDrawState = sDrawState::s_defaultDrawState;
    mDrawState.depthMaskMode(1);
    mDrawState.alphaTestMode(0);
    mDrawState.alphaSortMode(2);
    mDrawState.alphaSortRef(0);
}
#endif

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

INCLUDE_ASM("render/particle", setTime__25cBaseClass_DynamicEmitterf);
#ifdef SKIP_ASM
void cBaseClass_DynamicEmitter::setTime(float duration)
{
    if (duration == 0.0f) {
        m_emitter.setTime(0.0f);
    } else {
        Duration = duration;
        m_emitter.setTime(duration);
    }
}
#endif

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
        cGraphicsMan* graphics = GrMan;
        int textureId = graphics->getEffectTexMap(TextureId + static_cast<int>(mCurrentFlipTexture));
        if (textureId >= 0) {
            // sDrawState::blendMode and setDrawLayer written out, as in cDynamicColourEmitter::render.
            mDrawState.Unknown0[1] = (mDrawState.Unknown0[1] & ~0x7C) | ((gBlendTable[BlendMode] << 2) & 0x7C);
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
    tByteColour** colours = &m_colours;
    cBaseClass_DynamicEmitter::Allocate();
    *colours = new ("DynEmitterData Colours", 0, 0) tByteColour[m_numSubEmitters];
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
        static tByteColour clear(0, 0, 0, 0);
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
        cGraphicsMan* graphics = GrMan;
        int textureId = graphics->getEffectTexMap(TextureId + static_cast<int>(mCurrentFlipTexture));
        if (textureId >= 0) {
            // sDrawState::blendMode and setDrawLayer written out: through the inline methods retail's load order
            // does not come out.
            mDrawState.Unknown0[1] = (mDrawState.Unknown0[1] & ~0x7C) | ((gBlendTable[BlendMode] << 2) & 0x7C);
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

INCLUDE_ASM("render/particle", waitGifDma__Fv);
#ifdef SKIP_ASM
// Waits for the GIF DMA channel to stop (D2_CHCR at 0x1000A000, bit 8 STR), then writes 4 to GIF_MODE
// (0x10003010).
void waitGifDma()
{
    while (*(volatile unsigned int*)0x1000A000 & 0x100) {
    }
    *(volatile unsigned int*)0x10003010 = 4;
}
#endif
