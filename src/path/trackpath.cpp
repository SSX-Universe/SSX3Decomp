#include "common.h"
#include "path/pathsys.h"
#include "eamath.h"

INCLUDE_ASM("path/trackpath", populateDataWithDefaults__10cTrackPath);
#ifdef SKIP_ASM
void cTrackPath::populateDataWithDefaults()
{
    BaseDistanceLeft = 0.0f;
}
#endif

INCLUDE_ASM("path/trackpath", populateData__10cTrackPathPcii);
#ifdef SKIP_ASM
void cTrackPath::populateData(char* p, int id, int size)
{
    if (id == 0) {
        pathREAD_float(&BaseDistanceLeft, p);
    }
}
#endif

INCLUDE_ASM("path/trackpath", getEventsInRange__10cTrackPathffP14tPathEventNodei);
#ifdef SKIP_ASM
// The track path measures distances back from the finish, so they're turned around before the base looks.
int cTrackPath::getEventsInRange(float ldist, float hdist, tPathEventNode* events, int maxEvents)
{
    return cPath::getEventsInRange(BaseDistanceLeft - ldist, BaseDistanceLeft - hdist, events, maxEvents);
}
#endif

INCLUDE_ASM("path/trackpath", isForkInPath__10cTrackPathff);
#ifdef SKIP_ASM
bool cTrackPath::isForkInPath(float ldist, float hdist)
{
    float from = ldist >= 0.0f ? BaseDistanceLeft - ldist : 0.0f;
    float to = hdist < 0.0f ? getLength() : BaseDistanceLeft - hdist;
    return cPath::isForkInPath(from, to);
}
#endif

INCLUDE_ASM("path/trackpath", getFinishLineParam__10cTrackPath);
#ifdef SKIP_ASM
float cTrackPath::getFinishLineParam()
{
    for (int i = 0; i < NumEvents; i++) {
        if (Events[i].Type == PE_FinishLine) {
            return Events[i].ParamStart;
        }
    }
    return -1.0f;
}
#endif
