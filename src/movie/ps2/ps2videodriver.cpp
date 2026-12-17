#ifdef SKIP_ASM
#pragma implementation "ps2videodriver.h"
#pragma implementation "movieplayer.h" // VIDEO_DRIVER's inline copies belong here
#endif
#include "common.h"
#include "movie/ps2/ps2videodriver.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "confman/cfm_sav.h"
#include "render/ps2graphicsman.h"


INCLUDE_ASM("movie/ps2/ps2videodriver", log2__Fi);
#ifdef SKIP_ASM
int log2(int value)
{
    union {
        float f;
        int i;
    } bits;
    bits.f = value;
    return (bits.i >> 23) - 127;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", SSX_VD_create__4RCMPPQ24RCMP7DECODERPQ24RCMP5FRAMEP12cGraphicsMan12eGMDrawLayer);
#ifdef SKIP_ASM
RCMP::VIDEO_DRIVER* RCMP::SSX_VD_create(DECODER* FramesDecoder, FRAME* FirstFrame, cGraphicsMan* pGraphicsMan, eGMDrawLayer DrawLayer)
{
    return new SSX_VD_PS2_SINGLE_BUFFERD(FramesDecoder, FirstFrame, pGraphicsMan, DrawLayer);
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", SetPosition__25SSX_VD_PS2_SINGLE_BUFFERDfff);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::SetPosition(float x, float y, float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", SetScale__25SSX_VD_PS2_SINGLE_BUFFERDff);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::SetScale(float x, float y)
{
    m_sx = x;
    m_sy = y;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __25SSX_VD_PS2_SINGLE_BUFFERDPQ24RCMP7DECODERPQ24RCMP5FRAMEP12cGraphicsMan12eGMDrawLayer);
#ifdef SKIP_ASM
inline void* tVDTexture::operator new(unsigned int size)
{
    return RCMP::rcmp_sys.Alloc("", size, 0, 0, RCMP::rcmp_sys.m_DefaultMemDir);
}

// A 16 pixel wide tile of the frame as a dynamic texture.
inline tVDTexture::tVDTexture(const char* pixels, int height)
{
    m_iHeight = height;
    m_iWidth = 16;
    cPS2GraphicsMan* gm = static_cast<cPS2GraphicsMan*>(GrMan);
    m_iTexID = gm->AddTexture(pixels, "VIDTEX", m_iWidth, m_iHeight, 0, GM_TEXEL_ARGB8888, GM_CLUT_NONE, 0, GM_TEXTYPE_DYNAMIC, false, -1);
    gm->SetTextureFilter(m_iTexID, 0, 0, 0, 0);
}

// Cuts the frame into textures (16 pixels wide, down the image in power-of-two heights) and centres the picture
// on the screen.
SSX_VD_PS2_SINGLE_BUFFERD::SSX_VD_PS2_SINGLE_BUFFERD(RCMP::DECODER* decoder, RCMP::FRAME* frame,
                                                     cGraphicsMan* graphics, eGMDrawLayer layer)
{
    mDecoder = decoder;
    m_pGrMan = graphics;
    m_pShp = frame->m_Shp;
    const char* data = reinterpret_cast<const char*>(INLINESHAPE_data(m_pShp));
    int width = m_pShp->width;
    int height = m_pShp->height;
    mNumRows = 0;
    mNumColumns = width / 16;
    int remaining = height;
    for (;;) {
        int size = 1 << log2(remaining);
        if (remaining == size) {
            mRowHeights[mNumRows] = remaining;
            mNumRows++;
            break;
        }
        mRowHeights[mNumRows] = size;
        remaining -= mRowHeights[mNumRows++];
    }
    mNumTextures = mNumColumns * mNumRows;
    float imageHeight = height;
    float imageWidth = width;
    m_ppTex = static_cast<tVDTexture**>(RCMP::rcmp_sys.Alloc(
        "VD::VD_TEXTURE_POINTER", mNumTextures * sizeof(tVDTexture), 0, 0, RCMP::rcmp_sys.m_DefaultMemDir));
    int index = 0;
    for (int row = 0; row < mNumColumns; row++) {
        int x = 0;
        for (int col = 0; col < mNumRows; col++) {
            m_ppTex[index++] = new tVDTexture(data + ((x << 6) + height * (row << 6)), mRowHeights[col]);
            x += mRowHeights[col];
        }
    }
    mFrame = 0;
    float screenWidth = m_pGrMan->GetScreenWidth();
    float screenHeight = m_pGrMan->GetScreenHeight();
    SetPosition((screenWidth - imageWidth) * 0.5f, (screenHeight - imageHeight) * 0.5f, -0.0f);
    SetScale(1.0f, 1.0f);
    mDrawLayer = layer;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", _$_25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
// Removes the tiles' textures and frees them (straight through the movie library's memory callbacks), then
// the table, then hands the current frame back.
SSX_VD_PS2_SINGLE_BUFFERD::~SSX_VD_PS2_SINGLE_BUFFERD()
{
    for (int i = 0; i < mNumTextures; i++) {
        tVDTexture* texture = m_ppTex[i];
        if (texture) {
            GrMan->RemoveTexture(texture->m_iTexID);
            texture->m_iTexID = -1;
            RCMP::rcmp_sys.Free(texture);
        }
    }
    if (m_ppTex) {
        delete[] m_ppTex;
    }
    m_ppTex = 0;
    if (mFrame) {
        mDecoder->ReleaseFrame(mFrame);
        mFrame = 0;
    }
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", DrawFrame__25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
// Draws the frame's tiles as textured quads, column by column, over an orthographic screen-sized viewport.
void SSX_VD_PS2_SINGLE_BUFFERD::DrawFrame()
{
    while (!m_pGrMan->IsRenderReady()) {
    }
    float screenWidth = m_pGrMan->GetScreenWidth();
    float screenHeight = m_pGrMan->GetScreenHeight();
    m_pGrMan->SetViewportOrthographic(0.0f, 0.0f, screenWidth, screenHeight, 0.0f, 1.0f, false, false);
    m_pGrMan->SetView(t4Matrix::Identity);
    m_pGrMan->m_pCurrentDrawState->setDrawLayer(mDrawLayer);

    tBxVertex vertices[4];
    for (int i = 0; i < 4; i++) {
        vertices[i].a = 128;
        vertices[i].r = 128;
        vertices[i].g = 128;
        vertices[i].b = 128;
        vertices[i].one = 1.0f;
    }
    float width = m_sx * 16.0f;
    float left = m_x + 0.5f;
    vertices[0].u = 0.0f;
    vertices[0].v = 0.0f;
    float right = left + width;
    vertices[1].u = 1.0f;
    vertices[1].v = 0.0f;
    vertices[2].u = 0.0f;
    vertices[2].v = 1.0f;
    vertices[3].u = 1.0f;
    vertices[3].v = 1.0f;

    int tile = 0;
    for (int row = 0; row < mNumColumns; row++) {
        float offset = 0.0f;
        for (int j = 0; j < mNumRows; j++) {
            float top = m_y + 0.5f + offset;
            float height = mRowHeights[j] * m_sy;
            GrMan->SetTexture(m_ppTex[tile]->m_iTexID, 0);
            vertices[0].p = t4Vector(left, top, m_z, 1.0f);
            vertices[1].p = t4Vector(right, top, m_z, 1.0f);
            vertices[2].p = t4Vector(left, top + height, m_z, 1.0f);
            vertices[3].p = t4Vector(right, top + height, m_z, 1.0f);
            offset += height;
            m_pGrMan->DrawMenuStrip(4, vertices, 0);
            tile++;
        }
        left += width;
        right += width;
    }
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", Draw__25SSX_VD_PS2_SINGLE_BUFFERDPQ24RCMP5FRAME);
#ifdef SKIP_ASM
// Takes the new frame and copies its pixels into the tiles' textures, a row of tiles at a time, then draws it.
void SSX_VD_PS2_SINGLE_BUFFERD::Draw(RCMP::FRAME* frame)
{
    if (frame) {
        mFrame = frame;
    }
    SHAPE* image = frame->m_Shp;
    m_pShp = image;
    // INLINESHAPE_data written out: its if-without-else form does not reload m_pShp below (93.9%).
    const char* data;
    if (image->Unknown0C & 0x1000) { // referenced: the pixels are at the offset stored after the header
        data = (const char*)image + *(const int*)(image + 1);
    } else {
        data = (const char*)(image + 1);
    }
    int stride = m_pShp->height; // the tiles run down the image, 16 pixels wide
    int index = 0;
    for (int row = 0; row < mNumColumns; row++) {
        int x = 0;
        for (int col = 0; col < mNumRows; col++) {
            tVDTexture* texture = m_ppTex[index++];
            GrMan->SetNewTextureData(texture->m_iTexID, data + ((x << 6) + stride * (row << 6)),
                                          texture->m_iWidth, texture->m_iHeight, 0, GM_TEXEL_ARGB8888, GM_CLUT_NONE, 0, false);
            x += mRowHeights[col];
        }
    }
    DrawFrame();
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", ReDraw__25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::ReDraw()
{
    DrawFrame();
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", CompleteDraw__25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::CompleteDraw()
{
    while (!m_pGrMan->IsRenderIdle()) {
    }
    if (mFrame) {
        mDecoder->ReleaseFrame(mFrame);
        mFrame = 0;
    }
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254E20__FPCce);
#ifdef SKIP_ASM
// A varargs function that only returns its first argument (probably a compiled-out log call).
const char* func_00254E20(const char* format, ...)
{
    return format;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254E60);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from cfm_sav.h's colours. Its symbol gets this name through
// config/static_inits.txt (scripts/rename_static_init.py).
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", _$_Q24RCMP12VIDEO_DRIVER);
#ifdef SKIP_ASM
// The out-of-line copy of the inline destructor in movieplayer.h, emitted with the vtable (CompleteDraw is
// the key function).
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", CompleteDraw__Q24RCMP12VIDEO_DRIVER);
#ifdef SKIP_ASM
void RCMP::VIDEO_DRIVER::CompleteDraw() {}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __nw__25SSX_VD_PS2_SINGLE_BUFFERDUi);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vn__25SSX_VD_PS2_SINGLE_BUFFERDUi);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_RODATA("movie/ps2/ps2videodriver", D_00480258);

INCLUDE_RODATA("movie/ps2/ps2videodriver", D_00480270);

INCLUDE_RODATA("movie/ps2/ps2videodriver", D_004802B0);

INCLUDE_ASM("movie/ps2/ps2videodriver", __nw__25SSX_VD_PS2_SINGLE_BUFFERDUiPCciii);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vn__25SSX_VD_PS2_SINGLE_BUFFERDUiPCciii);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __dl__25SSX_VD_PS2_SINGLE_BUFFERDPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vd__25SSX_VD_PS2_SINGLE_BUFFERDPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __nw__25SSX_VD_PS2_SINGLE_BUFFERDUiPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __dl__25SSX_VD_PS2_SINGLE_BUFFERDPvT1);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vn__25SSX_VD_PS2_SINGLE_BUFFERDUiPv);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __vd__25SSX_VD_PS2_SINGLE_BUFFERDPvT1);
#ifdef SKIP_ASM
// The out-of-line copy of the inline in ps2videodriver.h.
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", func_002557C0);
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif
