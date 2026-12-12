#include "common.h"
#include "world/chunkresolve.h"
#include "object/keyframeanim.h"
#include "object/animcombo.h"
#include "bx/memman.h"
#include "bx/replayframe.h"
#include "object/instancenode.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP15tInstanceRecordPC18tMakeAnimComboData);
#ifdef SKIP_ASM
// 91.46%: only the order of the tick rate load differs (see docs/problematic_functions.md).
cAnimComboNode::cAnimComboNode(int id, tInstanceRecord* instance, const tMakeAnimComboData* data)
    : cAnimObjectNode(id, ATYPE_ANIMCOMBO, instance,
                      reinterpret_cast<const tMakeAnimObjectData*>(data))
{
    tModelRecord* model = instance->m_pModel;
    float& fromTime = FromTime2;
    fromTime = (data->FromTime2 < 0.0f ? data->ToTime : data->FromTime2) * (1.0f / 30.0f);
    float& toTime = ToTime2;
    toTime = data->ToTime2 < 0.0f ? model->m_fAnimTime : data->ToTime2 * (1.0f / 30.0f);

    AnimSpeed2 = data->Speed2 * (1.0f / 30.0f) / static_cast<float>(cAppMan::getAppMan()->getTimerHz());
    Stop = data->Stop != 0;
    StopInPlace = data->Stop < 0;
    ComboXform = new ("ComboXform", 0x20000000, 0) t4Matrix[NumAnimMeshes];
    AnimActive2 = false;
    AnimComplete2 = false;
    CurrTime2 = 0.0f;
}
#endif

INCLUDE_ASM("object/animcombo", __14cAnimComboNodeiP14cBxReplayFrame);
#ifdef SKIP_ASM
cAnimComboNode::cAnimComboNode(const int id, cBxReplayFrame* data) : cAnimObjectNode(id, data)
{
    data->read(reinterpret_cast<char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
    ComboXform = new ("ComboXform", 0x20000000, 0) t4Matrix[NumAnimMeshes];
    setComboXform();
}
#endif

INCLUDE_ASM("object/animcombo", _$_14cAnimComboNode);
#ifdef SKIP_ASM
cAnimComboNode::~cAnimComboNode()
{
    delete[] ComboXform;
}
#endif

INCLUDE_ASM("object/animcombo", updateNode__14cAnimComboNode);
#ifdef SKIP_ASM
// Once signalled, plays the second animation to its end; until then updates as an ordinary animated object.
bool cAnimComboNode::updateNode()
{
    clearFrameEvent();
    if (!AnimComplete2) {
        if (AnimActive2) {
            if (Delay >= 0) {
                if (Delay > 0) {
                    Delay--;
                } else {
                    FrameStart = CurrTime;
                    FrameEnd = CurrTime;
                    CurrTime2 += AnimSpeed2;
                    if (CurrTime2 >= ToTime2) {
                        CurrTime2 = ToTime2;
                        if (Stop) {
                            AnimComplete2 = true;
                        }
                        AnimActive2 = false;
                    }
                    if (!frameUpdate()) {
                        return false;
                    }
                }
            }
        } else {
            cAnimObjectNode::updateNode();
            return true;
        }
        setRootTransformDirty();
    }
    return true;
}
#endif

INCLUDE_ASM("object/animcombo", updateIntersectInfo__14cAnimComboNodeR14tIntersectInfo);
#ifdef SKIP_ASM
// A blended animation reports no velocity.
void cAnimComboNode::updateIntersectInfo(tIntersectInfo& info)
{
    cMoveNode::updateIntersectInfo(info);
    info.Ivel = t4Vector::Zero;
    info.Iangvel = t4Vector::Zero;
}
#endif

INCLUDE_ASM("object/animcombo", signal__14cAnimComboNodeif);
#ifdef SKIP_ASM
// Signal 0x82 blends into the second animation from the current pose; the rest go to the base node.
void cAnimComboNode::signal(int signal, float value)
{
    if (signal == 0x82) {
        if (!AnimActive2 && !AnimComplete2) {
            ComboTime = CacheTime;
            setComboXform();
            AnimActive2 = true;
            CurrTime2 = FromTime2;
        }
    } else {
        cAnimObjectNode::signal(signal, value);
    }
}
#endif

INCLUDE_ASM("object/animcombo", setComboXform__14cAnimComboNode);
#ifdef SKIP_ASM
void cAnimComboNode::setComboXform()
{
    if (NumAnimMeshes > 0) {
        tModelRecord* model = Instance->m_pModel;
        tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
        int frame = 0;
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->m_MeshAnim.m_pAnim) {
                ComboXform[frame] = AnimFrames[frame].FrameMatrix;
                frame++;
            }
        }
    }
}
#endif

INCLUDE_ASM("object/animcombo", loseFocus__14cAnimComboNode);
#ifdef SKIP_ASM
// The node is only released once the second animation has finished with it.
void cAnimComboNode::loseFocus()
{
    if (!AnimComplete2) {
        cInstanceNode::loseFocus();
    }
}
#endif

INCLUDE_ASM("object/animcombo", writeToReplayFrame__14cAnimComboNodeP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimComboNode::writeToReplayFrame(cBxReplayFrame* data)
{
    cAnimObjectNode::writeToReplayFrame(data);
    data->write(reinterpret_cast<const char*>(static_cast<cAnimComboNodeState*>(this)), sizeof(cAnimComboNodeState));
}
#endif

INCLUDE_ASM("object/animcombo", cacheFrame__14cAnimComboNode);
#ifdef SKIP_ASM
// While blending (or stopped in place at the end) the frames are applied on top of the pose kept by
// setComboXform.
void cAnimComboNode::cacheFrame()
{
    cAnimNode::cacheFrame();
    if (AnimFrames && (AnimActive2 || (StopInPlace && AnimComplete2))) {
        tModelRecord* model = Instance->m_pModel;
        tMeshHeirarchyRecord* mesh = reinterpret_cast<tMeshHeirarchyRecord*>(model->m_MeshHeirarchy);
        int frame = 0;
        for (int i = 0; i < model->m_iNumMeshes; i++, mesh++) {
            if (mesh->m_MeshAnim.m_pAnim->m_NumChannels) {
                AnimFrames[frame].transform(ComboXform[frame]);
                frame++;
            }
        }
    }
}
#endif

INCLUDE_RODATA("object/animcombo", D_0048EA20);

