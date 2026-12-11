// Out-of-line copies of the inlines in particle.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/plants_3964F8.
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

#include "_Unknown/historyring.h"

INCLUDE_ASM("inline/particle_3965C0", GetRingRecord__FP12tHistoryRingiPPcN22);
#ifdef SKIP_ASM
// Gives the addresses of the record at (head + 1 + offset) modulo the capacity: the record in both vector tables
// and the matching word.
void GetRingRecord(tHistoryRing* self, int offset, char** record, char** record2, char** word)
{
    int head = self->Head + 1;
    int index = (offset + head) % self->Size;
    *record = reinterpret_cast<char*>(self->VectorsA) + index * 0x10;
    *record2 = reinterpret_cast<char*>(self->VectorsB) + index * 0x10;
    *word = reinterpret_cast<char*>(self->Words) + index * 4;
}
#endif

INCLUDE_ASM("inline/particle_3965C0", ReadRingEntry__FP12tHistoryRingiP8t4VectorT2P11tPackedWord);
#ifdef SKIP_ASM
#include "_Unknown/historyring.h"

// Reads the entry that is offset places after the head into the three outputs (unnamed).
void ReadRingEntry(tHistoryRing* ring, int offset, t4Vector* outA, t4Vector* outB, tPackedWord* outWord)
{
    int next = ring->Head + 1;
    int index = (offset + next) % ring->Size;
    *outA = ring->VectorsA[index];
    *outB = ring->VectorsB[index];
    *outWord = ring->Words[index];
}
#endif

#include "_Unknown/historyring.h"

INCLUDE_ASM("inline/particle_3965C0", ReadRingWord__FP11tPackedWordP12tHistoryRingi);
#ifdef SKIP_ASM
// Copies the (unaligned) word at (head + 1 + offset) modulo the capacity of the ring buffer GetRingRecord indexes.
tPackedWord* ReadRingWord(tPackedWord* dest, tHistoryRing* self, int offset)
{
    int head = self->Head + 1;
    int index = (offset + head) % self->Size;
    *dest = *reinterpret_cast<tPackedWord*>(reinterpret_cast<char*>(self->Words) + index * 4);
    return dest;
}
#endif
