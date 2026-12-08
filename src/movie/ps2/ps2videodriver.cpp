#ifdef SKIP_ASM
#pragma implementation "ps2videodriver.h"
#endif
#include "common.h"
#include "movie/ps2/ps2videodriver.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "cfm_sav.h"
#include "render/ps2graphicsman.h"


INCLUDE_ASM("movie/ps2/ps2videodriver", func_00254350__Fi);
#ifdef SKIP_ASM
int func_00254350(int value)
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
RCMP::VIDEO_DRIVER* RCMP::SSX_VD_create(DECODER* decoder, FRAME* frame, cGraphicsMan* graphics, eGMDrawLayer layer)
{
    return new SSX_VD_PS2_SINGLE_BUFFERD(decoder, frame, graphics, layer);
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", SetPosition__25SSX_VD_PS2_SINGLE_BUFFERDfff);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::SetPosition(float x, float y, float z)
{
    Unknown40 = x;
    Unknown44 = y;
    Unknown48 = z;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", SetScale__25SSX_VD_PS2_SINGLE_BUFFERDff);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::SetScale(float x, float y)
{
    Unknown4C = x;
    Unknown50 = y;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", __25SSX_VD_PS2_SINGLE_BUFFERDPQ24RCMP7DECODERPQ24RCMP5FRAMEP12cGraphicsMan12eGMDrawLayer);
#ifdef SKIP_ASM
// Cuts the frame into textures (16 pixels wide, down the image in power-of-two heights) and centres the picture
// on the screen.
SSX_VD_PS2_SINGLE_BUFFERD::SSX_VD_PS2_SINGLE_BUFFERD(RCMP::DECODER* decoder, RCMP::FRAME* frame,
                                                     cGraphicsMan* graphics, eGMDrawLayer layer)
{
    mDecoder = decoder;
    m_pGrMan = graphics;
    Unknown10 = frame->m_Shp;
    const char* data = reinterpret_cast<const char*>(INLINESHAPE_data(Unknown10));
    int width = Unknown10->width;
    int height = Unknown10->height;
    Unknown20 = 0;
    Unknown1C = width / 16;
    int remaining = height;
    int size;
    while (remaining != (size = 1 << func_00254350(remaining))) {
        Unknown24[Unknown20] = size;
        remaining -= Unknown24[Unknown20++];
    }
    Unknown24[Unknown20++] = remaining;
    mNumTextures = Unknown1C * Unknown20;
    float imageHeight = height;
    float imageWidth = width;
    m_ppTex = static_cast<tUnknownVDTexture**>(RCMP::rcmp_sys.Alloc(
        "VD::VD_TEXTURE_POINTER", mNumTextures * sizeof(tUnknownVDTexture), 0, 0, RCMP::rcmp_sys.Unknown8));
    int index = 0;
    for (int row = 0; row < Unknown1C; row++) {
        int x = 0;
        for (int col = 0; col < Unknown20; col++) {
            tUnknownVDTexture*& entry = m_ppTex[index++];
            tUnknownVDTexture* texture = static_cast<tUnknownVDTexture*>(
                RCMP::rcmp_sys.Alloc("", sizeof(tUnknownVDTexture), 0, 0, RCMP::rcmp_sys.Unknown8));
            texture->Unknown8 = Unknown24[col];
            texture->Unknown4 = 16;
            cPS2GraphicsMan* gm = static_cast<cPS2GraphicsMan*>(D_004A5B80);
            texture->m_iTexID = gm->AddTexture(data + ((x << 6) + height * (row << 6)), "VIDTEX", texture->Unknown4,
                                                 texture->Unknown8, 0, 0, 0, 0, static_cast<eGMTexLockType>(0), false,
                                                 -1);
            gm->func_0037D090(texture->m_iTexID, 0, 0, 0, 0);
            entry = texture;
            x += Unknown24[col];
        }
    }
    mFrame = 0;
    float screenWidth = m_pGrMan->GetScreenWidth();
    float screenHeight = m_pGrMan->GetScreenHeight();
    SetPosition((screenWidth - imageWidth) * 0.5f, (screenHeight - imageHeight) * 0.5f, -0.0f);
    SetScale(1.0f, 1.0f);
    Unknown3C = layer;
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", _$_25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
// Removes the tiles' textures and frees them (straight through the movie library's memory callbacks), then
// the table, then hands the current frame back.
SSX_VD_PS2_SINGLE_BUFFERD::~SSX_VD_PS2_SINGLE_BUFFERD()
{
    for (int i = 0; i < mNumTextures; i++) {
        tUnknownVDTexture* texture = m_ppTex[i];
        if (texture) {
            D_004A5B80->RemoveTexture(texture->m_iTexID);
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

INCLUDE_ASM("movie/ps2/ps2videodriver", func_002548D0__25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
// Draws the frame's tiles as textured quads, column by column, over an orthographic screen-sized viewport.
// 97.14%: retail holds 1.0 in f22 and loads mGraphicsMan after the vertex copies (see
// docs/problematic_functions.md).
void SSX_VD_PS2_SINGLE_BUFFERD::func_002548D0()
{
    while (!m_pGrMan->IsRenderReady()) {
    }
    float screenWidth = m_pGrMan->GetScreenWidth();
    float screenHeight = m_pGrMan->GetScreenHeight();
    m_pGrMan->SetViewportOrthographic(0.0f, 0.0f, screenWidth, screenHeight, 0.0f, 1.0f, false, false);
    m_pGrMan->SetView(t4Matrix::Identity);
    m_pGrMan->m_pCurrentDrawState->setDrawLayer(Unknown3C);

    tUnknownMenuVertex vertices[4];
    for (int i = 0; i < 4; i++) {
        vertices[i].A = 128;
        vertices[i].R = 128;
        vertices[i].G = 128;
        vertices[i].B = 128;
        vertices[i].Uv.z = 1.0f;
    }
    float width = Unknown4C * 16.0f;
    float left = Unknown40 + 0.5f;
    float right = left + width;
    vertices[0].Uv.x = 0.0f;
    vertices[0].Uv.y = 0.0f;
    vertices[1].Uv.x = 1.0f;
    vertices[1].Uv.y = 0.0f;
    vertices[2].Uv.x = 0.0f;
    vertices[2].Uv.y = 1.0f;
    vertices[3].Uv.x = 1.0f;
    vertices[3].Uv.y = 1.0f;

    int tile = 0;
    for (int row = 0; row < Unknown1C; row++) {
        float offset = 0.0f;
        for (int j = 0; j < Unknown20; j++) {
            float height = Unknown24[j] * Unknown50;
            float top = Unknown44 + 0.5f + offset;
            float bottom = top + height;
            D_004A5B80->SetTexture(m_ppTex[tile]->m_iTexID, 0);
            t4Vector position;
            position.x = left;
            position.y = top;
            position.z = Unknown48;
            position.w = 1.0f;
            offset += height;
            vertices[0].Position = position;
            position.x = right;
            vertices[1].Position = position;
            position.x = left;
            position.y = bottom;
            vertices[2].Position = position;
            position.x = right;
            vertices[3].Position = position;
            m_pGrMan->UnknownVirtual71(4, vertices, 0);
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
    Unknown10 = image;
    // INLINESHAPE_data written out: its if-without-else form does not reload Unknown10 below (93.9%).
    const char* data;
    if (image->Unknown0C & 0x1000) { // referenced: the pixels are at the offset stored after the header
        data = (const char*)image + *(const int*)(image + 1);
    } else {
        data = (const char*)(image + 1);
    }
    int stride = Unknown10->height; // the tiles run down the image, 16 pixels wide
    int index = 0;
    for (int row = 0; row < Unknown1C; row++) {
        int x = 0;
        for (int col = 0; col < Unknown20; col++) {
            tUnknownVDTexture* texture = m_ppTex[index++];
            D_004A5B80->SetNewTextureData(texture->m_iTexID, data + ((x << 6) + stride * (row << 6)),
                                          texture->Unknown4, texture->Unknown8, 0, 0, 0, 0, false);
            x += Unknown24[col];
        }
    }
    func_002548D0();
}
#endif

INCLUDE_ASM("movie/ps2/ps2videodriver", ReDraw__25SSX_VD_PS2_SINGLE_BUFFERD);
#ifdef SKIP_ASM
void SSX_VD_PS2_SINGLE_BUFFERD::ReDraw()
{
    func_002548D0();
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
