#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "main/game.h"
#include "main/ssxapp.h"

// The radar's course header (unnamed): the path node count and the course length.
struct tUnknownRadarCourse {
    /* 0x00 */ int NumPathNodes;
    char Unknown04[0xC];
    /* 0x10 */ float CourseLength;
};

// One node of the radar's course path (unnamed; size 0x14; the distance along the course is at 0x10).
struct tUnknownRadarSegment {
    char Unknown00[0x10];
    /* 0x10 */ float Distance;
};

// One rider's radar slot (unnamed). Size 0x18.
struct tUnknownRadarRider {
    /* 0x00 */ int Reset;
    /* 0x04 */ int PathNode;
    /* 0x08 */ float Distance;
    /* 0x0C */ float LateralPos;
    int Unknown10[2];
};

extern tUnknownRadarCourse* gpRadarCourse;
extern tUnknownRadarSegment* gpRadarSegments;
extern tUnknownRadarRider gRadarRiderInfo[];
float getRadarRiderLateralPos(int index);

INCLUDE_ASM("_Unknown/func_00210618", updateRadarRider__Fi);
#ifdef SKIP_ASM
// Updates the rider's progress along the radar course: its distance (the course length less the distance left, moving
// by at most 138.89 a call unless the slot is reset), its path node and its lateral position; nothing without course
// data or past the race's rider count (devvy: updateRadarRider).
void updateRadarRider(int index)
{
    tUnknownRadarCourse* course = gpRadarCourse;
    tUnknownRadarSegment* segments = gpRadarSegments;
    if (course == 0) {
        return;
    }
    cAI* race = SSXApp->Game->AI;
    if (index >= race->NumberOfRidersAllocated) {
        return;
    }
    float travelled = course->CourseLength - race->Riders[index]->getDistanceLeft();
    if (gRadarRiderInfo[index].Reset == 0) {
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
