#include "common.h"
// Out-of-line copy of the chunkresolve.h inline ~cChunkResolve (July 17 .gnu.linkonce.t name). In retail it
// follows world/worldinterface.
#ifdef SKIP_ASM
#pragma implementation "chunkresolve.h"
#endif
#include "world/chunkresolve.h"

INCLUDE_ASM("inline/chunkresolve_3ADC18", _$_13cChunkResolve);

#include "world/chunkresolve.h"

INCLUDE_ASM("inline/chunkresolve_3ADC18", resolveMeshContext__16cPS2ChunkResolveP18tMeshContextRecordP12tModelRecord);
#ifdef SKIP_ASM
bool cPS2ChunkResolve::resolveMeshContext(tMeshContextRecord* context, tModelRecord* model)
{
    return true;
}
#endif
