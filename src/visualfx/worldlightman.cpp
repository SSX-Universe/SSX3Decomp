#include "common.h"
#include "bx/memman.h"
#include "visualfx/renderstateman.h"
#include "visualfx/worldlightman.h"
#include "render/irradiance.h"
#include "render/graphicsman.h"
#include "eamath.h"
#include "world/chunkresolve.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "world/world.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterquery.h"
#include "object/flexrailnode.h"
#include "object/instancenode.h"

INCLUDE_ASM("visualfx/worldlightman", getInstanceLights__FP15tInstanceRecord);
#ifdef SKIP_ASM
// Looks up an instance's irradiance in the world light manager (bit 12 of its flags asks for a refresh).
cIrradiance* getInstanceLights(tInstanceRecord* instance)
{
    return SSXApp->Game->WorldLightMan->getRealTimeLights(instance, (instance->m_iFlags >> 12) & 1);
}
#endif

INCLUDE_ASM("visualfx/worldlightman", __14cWorldLightManP7cBXNash);
#ifdef SKIP_ASM
cWorldLightMan::cWorldLightMan(cBXNash* pNash)
{
    m_pNash = pNash;
    initLightCache();
    // The query class is cWorldPainterQuery, whose base is the tWorldPainterQuery seen here.
    m_pWPQuery = reinterpret_cast<tWorldPainterQuery*>(
        SSXApp->getGame()->getWorld()->m_pWorldPainterMan->getQuery(kWPR_Lighting));
}
#endif

INCLUDE_ASM("visualfx/worldlightman", _$_14cWorldLightMan);
#ifdef SKIP_ASM
cWorldLightMan::~cWorldLightMan()
{
    delete m_pWPQuery;
    purgeLightCache();
}
#endif

INCLUDE_ASM("visualfx/worldlightman", initLightCache__14cWorldLightMan);
#ifdef SKIP_ASM
void cWorldLightMan::initLightCache()
{
    unsigned int i;
    for (i = 0; i < 8; i++)
    {
        OverlapNodeList[i].RID.m_uiRID = 0xFFFFFFFF;
        OverlapNodeList[i].iTick = 0;
        OverlapNodeList[i].pOverlapList = new ("RTLOverlapList", 0x20000000, 0) cOverlapList(m_pNash);
    }
    for (i = 0; i < 32; i++)
    {
        LightCacheArray[i].iTick = 0;
        LightCacheArray[i].RID.m_uiRID = 0xFFFFFFFF;
        LightCacheArray[i].pos = t4Vector::Zero;
        LightCacheArray[i].pOverlapNode = 0;
        LightCacheArray[i].pNext = 0;
        LightCacheArray[i].pPrev = 0;
    }
    m_uiNumLightCacheEntry = 0;
    for (i = 0; i < 32; i++)
    {
        LightCacheHashTable[i] = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/worldlightman", purgeLightCache__14cWorldLightMan);
#ifdef SKIP_ASM
void cWorldLightMan::purgeLightCache()
{
    for (unsigned int i = 0; i < 8; i++)
    {
        delete OverlapNodeList[i].pOverlapList;
    }
}
#endif

INCLUDE_ASM("visualfx/worldlightman", getRealTimeLights__14cWorldLightManP15tInstanceRecordb);
#ifdef SKIP_ASM
// Finds or makes the instance's light cache entry; when it is new or has moved, refreshes its overlap node (a
// 1000-unit box around it) and its irradiance (the custom one, or the world painter's object or light irradiance at
// its position, resolving each name to an ID once), then adds the nearby lights. The name resolution is
// cRenderStateMan::resolveIrradianceName, inlined.
cIrradiance* cWorldLightMan::getRealTimeLights(tInstanceRecord* instance, bool refresh)
{
    bool found = false;
    int hash = (instance->m_RID.m_uiRID >> 8) & 0x1F;
    tLightCacheEntry* entry;
    for (entry = LightCacheHashTable[hash]; entry; entry = entry->pNext) {
        if (entry->RID.m_uiRID == instance->m_RID.m_uiRID) {
            found = true;
            break;
        }
    }
    int tick = cAppMan::TheAppMan->TimerTick;
    if (!found) {
        if (m_uiNumLightCacheEntry < 32) {
            entry = &LightCacheArray[m_uiNumLightCacheEntry++];
        } else {
            entry = evictHashTableEntry(tick);
        }
        entry->RID.m_uiRID = instance->m_RID.m_uiRID;
        entry->pNext = LightCacheHashTable[hash];
        entry->pPrev = 0;
        if (entry->pNext) {
            entry->pNext->pPrev = entry;
        }
        LightCacheHashTable[hash] = entry;
    }
    entry->iTick = tick;

    bool moved = false;
    bool far = false;
    t4Vector pos;
    if (!found) {
        far = true;
        moved = true;
        if (instance->m_pActiveNode) {
            t4Matrix mat;
            cInstanceNode::buildMeshMat(instance, 0, mat);
            pos = mat.getOffset();
        } else {
            pos = instance->m_fmTransform.getOffset();
        }
    } else if (refresh) {
        if (instance->m_pActiveNode) {
            t4Matrix mat;
            cInstanceNode::buildMeshMat(instance, 0, mat);
            pos = mat.getOffset();
        } else {
            pos = instance->m_fmTransform.getOffset();
        }
        float dist = ~(pos - entry->pos);
        if (dist > 10.0f) {
            moved = true;
        }
        if (dist > 500.0f) {
            far = true;
        }
    }
    if (moved) {
        entry->pos = pos;
        bool rebuild = false;
        if (!entry->pOverlapNode || entry->pOverlapNode->RID != entry->RID) {
            entry->pOverlapNode = evictOverlapNode(entry->iTick);
            entry->pOverlapNode->RID = entry->RID;
            rebuild = true;
        }
        entry->pOverlapNode->iTick = entry->iTick;
        if (!rebuild) {
            const tBoundBox& box = entry->pOverlapNode->box;
            bool inside = box.MinPoint.Vector.X < entry->pos.Vector.X && entry->pos.Vector.X < box.MaxPoint.Vector.X
                          && box.MinPoint.Vector.Y < entry->pos.Vector.Y && entry->pos.Vector.Y < box.MaxPoint.Vector.Y
                          && box.MinPoint.Vector.Z < entry->pos.Vector.Z && entry->pos.Vector.Z < box.MaxPoint.Vector.Z;
            if (!inside) {
                rebuild = true;
            }
        }
        if (rebuild) {
            entry->pOverlapNode->box = tBoundBox(entry->pos - t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f),
                                                 entry->pos + t4Vector(1000.0f, 1000.0f, 1000.0f, 0.0f));
            entry->pOverlapNode->pOverlapList->gettyped(entry->pOverlapNode->box);
        }
        cIrradiance* irradiance = reinterpret_cast<cIrradiance*>(&entry->Unknown0C4[0xC]);
        if (far) {
            if (cRenderStateMan::m_hasCustomIrradiance) {
                *irradiance = cRenderStateMan::getCustomIrradiance();
            } else {
                static_cast<cWorldPainterQuery*>(m_pWPQuery)->queryPosition(entry->pos.Vector.X, entry->pos.Vector.Y, -99999.0f);
                tWPNameField& object = const_cast<tWPNameField&>(m_pWPQuery->m_data->ObjectIrradianceName());
                if (object.m_nameId.m_name[0]) {
                    if (object.m_nameId.m_id[1] != tWPNameField::kResolvedNameFieldId) {
                        object.m_nameId.m_id[0] = cIrradianceDataBase::TheDataBase.GetIDByName(object.m_nameId.m_name);
                        object.m_nameId.m_id[1] = tWPNameField::kResolvedNameFieldId;
                    }
                    *irradiance = cIrradianceDataBase::TheDataBase.Get(object.m_nameId.m_id[0]);
                } else {
                    tWPNameField& light = const_cast<tWPNameField&>(m_pWPQuery->m_data->LightIrradianceName());
                    if (light.m_nameId.m_name[0]) {
                        if (light.m_nameId.m_id[1] != tWPNameField::kResolvedNameFieldId) {
                            light.m_nameId.m_id[0] =
                                cIrradianceDataBase::TheDataBase.GetIDByName(light.m_nameId.m_name);
                            light.m_nameId.m_id[1] = tWPNameField::kResolvedNameFieldId;
                        }
                        *irradiance = cIrradianceDataBase::TheDataBase.Get(light.m_nameId.m_id[0]);
                    } else {
                        *irradiance = cIrradianceDataBase::GetTheDataBase().Get();
                    }
                }
            }
        }
        // The new irradiance (at 0xD0) becomes the current one (at 0x10).
        cIrradiance* current = reinterpret_cast<cIrradiance*>(&entry->Unknown008[8]);
        *current = reinterpret_cast<cIrradiance&>(entry->Unknown0C4[0xC]);
        IntersectLights(entry->pos, entry->pOverlapNode->pOverlapList, current, 4);
    }
    return reinterpret_cast<cIrradiance*>(&entry->Unknown008[8]);
}
#endif

INCLUDE_ASM("visualfx/worldlightman", flushOverlapCache__14cWorldLightMan);
#ifdef SKIP_ASM
void cWorldLightMan::flushOverlapCache()
{
    for (unsigned int i = 0; i < 8; i++)
    {
        OverlapNodeList[i].RID.m_uiRID = 0xFFFFFFFF;
    }
}
#endif

INCLUDE_ASM("visualfx/worldlightman", evictHashTableEntry__14cWorldLightMani);
#ifdef SKIP_ASM
tLightCacheEntry* cWorldLightMan::evictHashTableEntry(int tick)
{
    tLightCacheEntry* oldest = 0;
    int oldestTick = tick + 1;
    for (unsigned int i = 0; i < 32; i++) {
        if (LightCacheArray[i].iTick < oldestTick) {
            oldestTick = LightCacheArray[i].iTick;
            oldest = &LightCacheArray[i];
        }
    }
    int hash = oldest->RID.m_bfRID.m_uiUID & 0x1F;
    if (oldest->pPrev == 0) {
        LightCacheHashTable[hash] = oldest->pNext;
        if (oldest->pNext) {
            oldest->pNext->pPrev = 0;
        }
    } else if (oldest->pNext == 0) {
        oldest->pPrev->pNext = 0;
    } else {
        oldest->pPrev->pNext = oldest->pNext;
        oldest->pNext->pPrev = oldest->pPrev;
    }
    return oldest;
}
#endif

INCLUDE_ASM("visualfx/worldlightman", evictOverlapNode__14cWorldLightMani);
#ifdef SKIP_ASM
// A free node, else the one last used before tick.
tOverlapListNode* cWorldLightMan::evictOverlapNode(int tick)
{
    tOverlapListNode* result = 0;
    int oldestTick = tick + 1;
    for (unsigned int i = 0; i < 8; i++) {
        if (OverlapNodeList[i].RID == tResourceID::Invalid()) {
            result = &OverlapNodeList[i];
            break;
        }
        if (OverlapNodeList[i].iTick < oldestTick) {
            oldestTick = OverlapNodeList[i].iTick;
            result = &OverlapNodeList[i];
        }
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/worldlightman", IntersectLights__14cWorldLightManRC8t4VectorP12cOverlapListP11cIrradiancei);
#ifdef SKIP_ASM
// Adds the lights at position (at most maxLights) to irradiance.
void cWorldLightMan::IntersectLights(const t4Vector& position, cOverlapList* overlapList, cIrradiance* irradiance,
                                   int maxLights)
{
    tLightRecord* lights[32];
    IntersectLights(position, overlapList, lights, maxLights);
    for (int i = 0; i < maxLights; i++) {
        if (lights[i] != 0) {
            irradiance->AddLight(position, lights[i]);
        }
    }
}
#endif

INCLUDE_ASM("visualfx/worldlightman", IntersectLights__14cWorldLightManRC8t4VectorP12cOverlapListPP12tLightRecordi);
#ifdef SKIP_ASM
void cWorldLightMan::IntersectLights(const t4Vector& position, cOverlapList* overlapList, tLightRecord** lights,
                                     int maxLights)
{
    float intensities[32];
    int numLights = 0;
    int i;

    for (i = 0; i < maxLights; i++) {
        lights[i] = 0;
        intensities[i] = 0.0f;
    }

    float minIntensity = 0.0f;
    unsigned int numTyped = overlapList->getNumTyped();
    for (unsigned int n = 0; n < numTyped; n++) {
        cTypedSpaceNode* node = overlapList->getTyped(n);
        if (node->type == kSNT_Light) { // a light
            tLightRecord* light = reinterpret_cast<tLightRecord*>(node);
            float intensity = GetIntensity(position, *light);
            if (intensity > minIntensity) {
                int slot = 0;
                while (slot < numLights && intensity < intensities[slot]) {
                    slot++;
                }
                if (slot < maxLights) {
                    if (numLights < maxLights) {
                        numLights++;
                    }
                    for (int k = numLights - 1; k > slot; k--) {
                        lights[k] = lights[k - 1];
                        intensities[k] = intensities[k - 1];
                    }
                    lights[slot] = light;
                    intensities[slot] = intensity;
                }
                minIntensity = intensities[maxLights - 1];
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/worldlightman", GetIntensity__14cWorldLightManRC8t4VectorRC12tLightRecord);
#ifdef SKIP_ASM
float cWorldLightMan::GetIntensity(const t4Vector& P, const tLightRecord& Light)
{
    float distance;
    float invDistance;
    float cosAngle;
    float distanceScale;
    float intensity;
    switch (Light.m_eLightType) {
    case eNEWLight_Directional:
        return Light.m_fRGBIntensity;
    case eNEWLight_Spot:
        if (CalcLightDist(&P, &Light, &distance, &invDistance, &cosAngle)) {
            if (cosAngle >= Light.m_fCosSpread) {
                distanceScale = cGraphicsMan::adjustDistanceIntensity(Light.m_fMaxDistance, distance);
                intensity = cGraphicsMan::getIntensityInv(invDistance, Light.m_cDecayRate) * Light.m_fIntensity *
                                  distanceScale;
                if (cosAngle >= Light.m_fCosCone) {
                    intensity *= cGraphicsMan::calcLightPowf(cosAngle, Light.m_cDropOff);
                } else {
                    intensity *= cGraphicsMan::calcLightPowf(Light.m_fCosCone, Light.m_cDropOff);
                    intensity *= (cosAngle - Light.m_fCosSpread) / (Light.m_fCosCone - Light.m_fCosSpread);
                }
                return Light.m_fRGBIntensity * intensity;
            }
        }
        return 0.0f;
    case eNEWLight_Point:
        if (CalcLightDist(&P, &Light, &distance, &invDistance, 0)) {
            distanceScale = cGraphicsMan::adjustDistanceIntensity(Light.m_fMaxDistance, distance);
            intensity = cGraphicsMan::getIntensityInv(invDistance, Light.m_cDecayRate) * Light.m_fIntensity * distanceScale;
            return Light.m_fRGBIntensity * intensity;
        }
        return 0.0f;
    case eNEWLight_Ambient:
        return 0.0f;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("visualfx/worldlightman", CalcLightDist__14cWorldLightManPC8t4VectorPC12tLightRecordPfN23);
#ifdef SKIP_ASM
bool cWorldLightMan::CalcLightDist(const t4Vector* pPos, const tLightRecord* pLight, float* pfDist,
                                   float* pfInvDist, float* pfCosAngle)
{
    float x = pLight->m_fvWorldPos.Vector.X - pPos->Vector.X;
    float y = pLight->m_fvWorldPos.Vector.Y - pPos->Vector.Y;
    float z = pLight->m_fvWorldPos.Vector.Z - pPos->Vector.Z;
    float distanceSquared = x * x + y * y + z * z;
    if (distanceSquared > pLight->m_fMaxDistance * pLight->m_fMaxDistance) {
        return false;
    }
    float length;
    float invLength;
    if (distanceSquared != 0.0f) {
        length = EA::Math::fSqrt(distanceSquared);
        invLength = 1.0f / length;
    } else {
        length = 1.0f;
        invLength = 1.0f;
    }
    if (pfCosAngle != 0) {
        *pfCosAngle = -(x * pLight->m_fvDirection.Vector.X + y * pLight->m_fvDirection.Vector.Y + z * pLight->m_fvDirection.Vector.Z)
                    * invLength;
    }
    *pfDist = length;
    *pfInvDist = invLength;
    return true;
}
#endif

