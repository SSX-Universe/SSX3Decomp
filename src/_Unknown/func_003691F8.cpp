#include "common.h"
#include "render/graphicsman.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/func_003691F8", __12cGraphicsMan);
#ifdef SKIP_ASM
cGraphicsMan::cGraphicsMan()
{
    mSkipNextPageFlip = false;
    D_004A5B80 = this;

    sTextureState::initDefaults();
    sDrawState::initDefaults();
    for (int i = 0; i < 4; i++) {
        m_drawStateStack[i].SetDefaults();
    }
    m_pCurrentDrawState = &m_drawStateStack[0];

    m_screenOffset = t2Vector::Zero;
    m_AIUpdatesPerRender = 0;
    MEM_fill(m_EffectTexMap, 0xFFFFFFFF, sizeof(m_EffectTexMap));
    mFarPlane = 0.0f;
    mNumViews = 1;
    mViewIndex = 0;
    m_blendedMatrixHistory = 0;
    m_blendedMatrixHistorySize = 0;
}
#endif
