#ifdef SKIP_ASM
#pragma implementation "cameraalgorithms.h"
#endif

#ifdef SKIP_ASM
// The unit that holds the out-of-line copies of the header's inlines.
#pragma implementation "cameratriggervolumes.h"
#endif

#include "common.h"
#include "camera/trigger/cameratriggerlist.h"
#include "camera/trigger/cameratriggervolumes.h"
#include "camera/cameraalgorithms.h"
#include "util/comm/commendian.h"
#include "bx/memman.h"
#include "camera/cameraalgorithms.h"

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_camspline__FPPcRP9cCTSpline);
#ifdef SKIP_ASM
int get_camspline(char** buffer, cCTSpline*& spline)
{
    spline = new ("Camera Trigger Spline", 0, 0) cCTSpline;
    int size = get_t3Vector(buffer, spline->pos());
    size += get_t3Vector(buffer, spline->scale());
    size += get_float(buffer, spline->heading());
    size += get_float(buffer, spline->pitch());
    size += get_float(buffer, spline->roll());
    size += get_t3Vector(buffer, spline->Point[0]);
    size += get_t3Vector(buffer, spline->Point[1]);
    size += get_t3Vector(buffer, spline->Point[2]);
    size += get_t3Vector(buffer, spline->Point[3]);
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00171FA8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001721C0);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00172278);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00172840);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001728F8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_camvolume__FPPcRP9cCTVolume);
#ifdef SKIP_ASM
int get_camvolume(char** buffer, cCTVolume*& volume)
{
    unsigned int type;
    int size = get_uint(buffer, type);
    switch (type) {
    case eCTVolumeEllipse: {
        cCTVolumeEllipse* ellipse = new ("Camera Sphere Trigger", 0, 0) cCTVolumeEllipse;
        size += get_cCTVolumeEllipse(buffer, *ellipse);
        volume = ellipse;
        break;
    }
    case eCTVolumeBox: {
        cCTVolumeBox* box = new ("Camera Box Trigger", 0, 0) cCTVolumeBox;
        size += get_cCTVolumeBox(buffer, *box);
        volume = box;
        break;
    }
    default:
        *buffer -= size;
        return 0;
    }
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_cCTVolumeEllipse__FPPcR16cCTVolumeEllipse);
#ifdef SKIP_ASM
int get_cCTVolumeEllipse(char** buffer, cCTVolumeEllipse& volume)
{
    volume.Type = eCTVolumeEllipse;
    int size = get_t3Vector(buffer, volume.pos());
    size += get_t3Vector(buffer, volume.scale());
    size += get_float(buffer, volume.heading());
    size += get_float(buffer, volume.pitch());
    size += get_float(buffer, volume.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", get_cCTVolumeBox__FPPcR12cCTVolumeBox);
#ifdef SKIP_ASM
int get_cCTVolumeBox(char** buffer, cCTVolumeBox& volume)
{
    volume.Type = eCTVolumeBox;
    int size = get_t3Vector(buffer, volume.pos());
    size += get_t3Vector(buffer, volume.scale());
    size += get_float(buffer, volume.heading());
    size += get_float(buffer, volume.pitch());
    size += get_float(buffer, volume.roll());
    return size;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001731C0);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00173208);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001732B8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001732E8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00173678);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001736E0);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00173E40);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00174190);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001741D8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00174200);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001744B0);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001747A0);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00174808);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", helpX__Q34nash5privyt11QueryHelper3Z23CameraCollisionCallbackZ23CameraCollisionCallbackZ9tBoundBoxRC23CameraCollisionCallbackT1RC9tBoundBoxPCQ24nash4CellRCQ24nash7CellKey);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00175A20);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176270);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762A0__Fv);
#ifdef SKIP_ASM
void func_001762A0() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762A8__Fv);
#ifdef SKIP_ASM
void func_001762A8() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762B0__Fv);
#ifdef SKIP_ASM
void func_001762B0() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762B8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762C8);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762E0__Fv);
#ifdef SKIP_ASM
void func_001762E0() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762E8__Fv);
#ifdef SKIP_ASM
void func_001762E8() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_001762F0);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176318__Fv);
#ifdef SKIP_ASM
void func_00176318() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176320);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_16cScriptAlgorithm);
#ifdef SKIP_ASM
// Emitted from the header's inline destructor (#pragma implementation).
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", getTargetPos__16cScriptAlgorithm);
#ifdef SKIP_ASM
t4Vector cScriptAlgorithm::getTargetPos()
{
    return Target;
}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_22cScriptManualAlgorithm);
#ifdef SKIP_ASM
cScriptManualAlgorithm::~cScriptManualAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_21cScriptPointAlgorithm);
#ifdef SKIP_ASM
cScriptPointAlgorithm::~cScriptPointAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_22cScriptTargetAlgorithm);
#ifdef SKIP_ASM
cScriptTargetAlgorithm::~cScriptTargetAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", _$_24cScriptRelativeAlgorithm);
#ifdef SKIP_ASM
cScriptRelativeAlgorithm::~cScriptRelativeAlgorithm() {}
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176428);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176430);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", func_00176438);

INCLUDE_ASM("camera/trigger/cameratriggervolumes", pos__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::pos() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", heading__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::heading() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", pitch__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::pitch() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", roll__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::roll() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", scale__9cCTObject);
#ifdef SKIP_ASM
// cCTObject::scale() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __9cCTVolume);
#ifdef SKIP_ASM
// cCTVolume::cCTVolume() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __16cCTVolumeEllipse);
#ifdef SKIP_ASM
// cCTVolumeEllipse::cCTVolumeEllipse() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

INCLUDE_ASM("camera/trigger/cameratriggervolumes", __12cCTVolumeBox);
#ifdef SKIP_ASM
// cCTVolumeBox::cCTVolumeBox() is inline in cameratriggervolumes.h; emitted here by the pragma.
#endif

