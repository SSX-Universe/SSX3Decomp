#include "common.h"
#include "fe/radarriderinfo.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "main/game.h"
#include "main/ssxapp.h"

extern tRadarCourse* gpRadarCourse;
extern tRadarPathNode* gpRadarSegments;
extern tRadarRiderInfo gRadarRiderInfo[];
float getRadarRiderLateralPos(int index);

INCLUDE_ASM("_Unknown/func_00210618", updateRadarRider__Fi);
#ifdef SKIP_ASM
// Updates the rider's progress along the radar course: its distance (the course length less the distance left, moving
// by at most 138.89 a call unless the slot is reset), its path node and its lateral position; nothing without course
// data or past the race's rider count (devvy: updateRadarRider).
void updateRadarRider(int index)
{
    tRadarCourse* course = gpRadarCourse;
    tRadarPathNode* segments = gpRadarSegments;
    if (course == 0) {
        return;
    }
    cAI* race = SSXApp->Game->AI;
    if (index >= race->NumberOfRidersAllocated) {
        return;
    }
    float travelled = course->CourseLength - race->Riders[index]->getDistanceLeft();
    if (gRadarRiderInfo[index].NeedsReset == 0) {
        float previous = gRadarRiderInfo[index].Distance;
        float change = travelled - previous;
        float limit = 138.88890075683594f;
        if (change > limit) {
            travelled = previous + limit;
        } else if (change < -limit) {
            travelled = previous - limit;
        }
    }
    if (travelled <= 0.0f) {
        gRadarRiderInfo[index].PathNode = 0;
        gRadarRiderInfo[index].Distance = 0.0f;
        gRadarRiderInfo[index].LateralPos = getRadarRiderLateralPos(index);
    } else {
        int last = course->NumPathNodes - 1;
        if (segments[last].Distance <= travelled) {
            gRadarRiderInfo[index].PathNode = last;
            gRadarRiderInfo[index].Distance = course->CourseLength;
            gRadarRiderInfo[index].LateralPos = getRadarRiderLateralPos(index);
        } else {
            int node = gRadarRiderInfo[index].PathNode;
            while (segments[node].Distance <= travelled) {
                node++;
            }
            while (travelled < segments[node].Distance) {
                node--;
            }
            gRadarRiderInfo[index].PathNode = node;
            gRadarRiderInfo[index].Distance = travelled;
            gRadarRiderInfo[index].LateralPos = getRadarRiderLateralPos(index);
        }
    }
}
#endif
