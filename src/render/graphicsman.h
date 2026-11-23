#ifndef RENDER_GRAPHICSMAN_H
#define RENDER_GRAPHICSMAN_H

#include "common.h"
#include "vector.h"

// Which player view or camera a render setting applies to.
enum eRenderStateQueryId {
    eRSPlayer0 = 0,
    eRSPlayer1 = 1,
    eRSPlayer2 = 2,
    eRSPlayer3 = 3,
    eRSPlayer4 = 4,
    eRSPlayer5 = 5,
    eRSCamera0 = 6,
    eRSCamera1 = 7,
    kNumRenderStateQueryIds = 8,
};

// The graphics manager. Same layout as the PSP build up to m_ScreenTintOffsetB; the PS2 build has no
// m_SmallTextureId[8], so mFarPlane, mNumViews and mViewIndex are 0x20 lower. Only the members used by
// decompiled code are declared.
class cGraphicsMan {
public:
    void SetScreenOffset(int x, int y);
    int GetScreenXOffset();
    int GetScreenYOffset();
    bool IsRenderReady();
    bool IsRenderIdle();
    void SetNumViews(int numViews);
    int GetNumViews() const;
    void SetViewIndex(int viewIndex);
    int GetViewIndex() const;

    void setSpecularTextureId(int value, eRenderStateQueryId id);
    int getSpecularTextureId(eRenderStateQueryId id) const;
    void setPatchSpecularTextureId(int value, eRenderStateQueryId id);
    int getPatchSpecularTextureId(eRenderStateQueryId id) const;
    void setSnowSparkleTextureId(int value, eRenderStateQueryId id);
    int getSnowSparkleTextureId(eRenderStateQueryId id) const;
    void setRimTextureId(int value, eRenderStateQueryId id);
    int getRimTextureId(eRenderStateQueryId id) const;
    void setisInNIS(int value, eRenderStateQueryId id);
    int getisInNIS(eRenderStateQueryId id) const;
    void setSnowSparkleDensity(float value, eRenderStateQueryId id);
    float getSnowSparkleDensity(eRenderStateQueryId id) const;
    void setDrawDistance(float value, eRenderStateQueryId id);
    float getDrawDistance(eRenderStateQueryId id) const;
    void setFogDensity(float value, eRenderStateQueryId id);
    float getFogDensity(eRenderStateQueryId id) const;
    void setFogColourR(float value, eRenderStateQueryId id);
    float getFogColourR(eRenderStateQueryId id) const;
    void setFogColourG(float value, eRenderStateQueryId id);
    float getFogColourG(eRenderStateQueryId id) const;
    void setFogColourB(float value, eRenderStateQueryId id);
    float getFogColourB(eRenderStateQueryId id) const;
    void setFogNear(float value, eRenderStateQueryId id);
    float getFogNear(eRenderStateQueryId id) const;
    void setFogFar(float value, eRenderStateQueryId id);
    float getFogFar(eRenderStateQueryId id) const;
    void setScreenTintScaleR(float value, eRenderStateQueryId id);
    float getScreenTintScaleR(eRenderStateQueryId id) const;
    void setScreenTintScaleG(float value, eRenderStateQueryId id);
    float getScreenTintScaleG(eRenderStateQueryId id) const;
    void setScreenTintScaleB(float value, eRenderStateQueryId id);
    float getScreenTintScaleB(eRenderStateQueryId id) const;
    void setScreenTintOffsetR(float value, eRenderStateQueryId id);
    float getScreenTintOffsetR(eRenderStateQueryId id) const;
    void setScreenTintOffsetG(float value, eRenderStateQueryId id);
    float getScreenTintOffsetG(eRenderStateQueryId id) const;
    void setScreenTintOffsetB(float value, eRenderStateQueryId id);
    float getScreenTintOffsetB(eRenderStateQueryId id) const;

    /* 0x000 */ t2Vector m_screenOffset;
    /* 0x008 */ int m_AIUpdatesPerRender;
    /* 0x00C */ int m_SpecularTextureId[kNumRenderStateQueryIds];
    /* 0x02C */ int m_PatchSpecularTextureId[kNumRenderStateQueryIds];
    /* 0x04C */ int m_SnowSparkleTextureId[kNumRenderStateQueryIds];
    /* 0x06C */ int m_RimTextureId[kNumRenderStateQueryIds];
    /* 0x08C */ int m_isInNIS[kNumRenderStateQueryIds];
    /* 0x0AC */ float m_SnowSparkleDensity[kNumRenderStateQueryIds];
    /* 0x0CC */ float m_DrawDistance[kNumRenderStateQueryIds];
    /* 0x0EC */ float m_FogDensity[kNumRenderStateQueryIds];
    /* 0x10C */ float m_FogColourR[kNumRenderStateQueryIds];
    /* 0x12C */ float m_FogColourG[kNumRenderStateQueryIds];
    /* 0x14C */ float m_FogColourB[kNumRenderStateQueryIds];
    /* 0x16C */ float m_FogNear[kNumRenderStateQueryIds];
    /* 0x18C */ float m_FogFar[kNumRenderStateQueryIds];
    /* 0x1AC */ float m_ScreenTintScaleR[kNumRenderStateQueryIds];
    /* 0x1CC */ float m_ScreenTintScaleG[kNumRenderStateQueryIds];
    /* 0x1EC */ float m_ScreenTintScaleB[kNumRenderStateQueryIds];
    /* 0x20C */ float m_ScreenTintOffsetR[kNumRenderStateQueryIds];
    /* 0x22C */ float m_ScreenTintOffsetG[kNumRenderStateQueryIds];
    /* 0x24C */ float m_ScreenTintOffsetB[kNumRenderStateQueryIds];
    /* 0x26C */ float mFarPlane;
    /* 0x270 */ int mNumViews;
    /* 0x274 */ int mViewIndex;
};

#endif /* RENDER_GRAPHICSMAN_H */
