#ifndef RENDER_PS2GRAPHICSMAN_H
#define RENDER_PS2GRAPHICSMAN_H

#pragma interface

#include "common.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "render/ps2defermanager.h"

class cPS2TexMan;
class cPS2DeferManager;
struct tLightRecord;

// Node of a singly linked list of objects owned by the list (addGarbageNode pushes one, purgeGarbageNodes deletes every
// one through its virtual destructor). Like the PSP cGarbageMan::Trash/Purge, but the list is passed in.
struct tUnknownGarbageNodeBase {
    /* 0x00 */ int Unknown00;
};

class tUnknownGarbageNodeVirtual : public tUnknownGarbageNodeBase {
public:
    /* 0x04 */ virtual ~tUnknownGarbageNodeVirtual();
};

class tUnknownGarbageNode : public tUnknownGarbageNodeVirtual {
public:
    /* 0x08 */ tUnknownGarbageNode* mNext;
};

void addGarbageNode(tUnknownGarbageNode* node, tUnknownGarbageNode** head);
void purgeGarbageNodes(tUnknownGarbageNode* node);

// One strip for DrawTrailStrips/DrawTrailStripsEach (no source name). Size 0x14.
struct tBxVertex;
// A board trail (PSP layout): a ring of vertex pairs. Size 0x14.
struct BoardTrailInfoT {
    /* 0x00 */ tBxVertex** verts;
    /* 0x04 */ int startIndex;
    /* 0x08 */ int stripLength; // trails shorter than 2 are skipped
    /* 0x0C */ float alphaMultiplier;
    /* 0x10 */ float alphaDelta;
};

// One display mode: the name comes first. Size 0xA4 (PSP type name; the PS2 layout isn't known).
struct tDisplayMode {
    /* 0x00 */ char Name[0x80];
    /* 0x80 */ int Unknown80;
    /* 0x84 */ int Unknown84;
    /* 0x88 */ int Unknown88; // width?
    /* 0x8C */ int Unknown8C; // height?
    /* 0x90 */ int Unknown90; // a GS frame buffer PSM
    /* 0x94 */ int Unknown94; // a GS frame buffer PSM: 0, 1 and 2 name the mode 32, 24 and 16 bpp
    /* 0x98 */ int Unknown98; // the GS z buffer PSM
    /* 0x9C */ bool Unknown9C; // interlaced (SetDisplayMode passes it and its inverse to ApplyDisplayMode)
    /* 0xA0 */ bool UnknownA0; // ApplyDisplayMode's dtv flag
};

// Four halfwords set from the viewport window (no source name): SetScissorFromWindow fits the window to the screen,
// and cPS2DeferManager::SetScissor finds or adds them in its table.
struct tUnknownScissor {
    /* 0x0 */ unsigned short X;
    /* 0x2 */ unsigned short Y;
    /* 0x4 */ unsigned short W;
    /* 0x6 */ unsigned short H;
};

// One projected texture (cPS2GraphicsMan::GetProjTexInfo in the July 17 prototype returns these). Size 0xA0.
struct tUnknownProjTexInfo {
    /* 0x00 */ t4Vector Position;
    /* 0x10 */ t4Matrix Matrix1;
    /* 0x50 */ t4Matrix Matrix2;
    /* 0x90 */ float Value;
    /* 0x94 */ int TextureId;
    /* 0x98 */ char Unknown98[0x8];
};

// July 17 prototype names, from the signatures of the draw state setters below; their values aren't known.
enum VifCodeState {};
enum VUCodeInitType {};
struct tLightMats;

// The PS2 graphics manager. Only what decompiled code uses is declared.
// The GS DIMX register: a 4x4 dither matrix of 3-bit entries, each followed by a reserved bit (Sony eestruct.h
// tGS_DIMX).
struct tGS_DIMX {
    unsigned long DM00 : 3;
    unsigned long DM00Reserved : 1;
    unsigned long DM01 : 3;
    unsigned long DM01Reserved : 1;
    unsigned long DM02 : 3;
    unsigned long DM02Reserved : 1;
    unsigned long DM03 : 3;
    unsigned long DM03Reserved : 1;
    unsigned long DM10 : 3;
    unsigned long DM10Reserved : 1;
    unsigned long DM11 : 3;
    unsigned long DM11Reserved : 1;
    unsigned long DM12 : 3;
    unsigned long DM12Reserved : 1;
    unsigned long DM13 : 3;
    unsigned long DM13Reserved : 1;
    unsigned long DM20 : 3;
    unsigned long DM20Reserved : 1;
    unsigned long DM21 : 3;
    unsigned long DM21Reserved : 1;
    unsigned long DM22 : 3;
    unsigned long DM22Reserved : 1;
    unsigned long DM23 : 3;
    unsigned long DM23Reserved : 1;
    unsigned long DM30 : 3;
    unsigned long DM30Reserved : 1;
    unsigned long DM31 : 3;
    unsigned long DM31Reserved : 1;
    unsigned long DM32 : 3;
    unsigned long DM32Reserved : 1;
    unsigned long DM33 : 3;
    unsigned long DM33Reserved : 1;
};

class cPS2GraphicsMan : public cGraphicsMan {
public:
    // One entry of the viewport stack (name from the retail operator= symbol). Size 0x230. The window and
    // perspective live in the top entry; PushViewport saves the rest of the manager's view state into it.
    // The member order is the order of the retail (implicit) operator= at 0x003950C0.
    struct sViewportStack {
        /* 0x000 */ tRect Window;
        /* 0x010 */ float NearZ;
        /* 0x014 */ float FarZ;
        /* 0x018 */ float FOV;
        /* 0x01C */ float Unknown01C;
        /* 0x020 */ int Unknown020;
        /* 0x024 */ float Unknown024; // cPS2GraphicsMan::Unknown590C
        /* 0x028 */ float Unknown028; // cPS2GraphicsMan::Unknown5908
        /* 0x02C */ float Unknown02C; // cPS2GraphicsMan::Unknown5910
        /* 0x030 */ t4Vector Unknown030; // cPS2GraphicsMan::Unknown6B70
        /* 0x040 */ t4Vector Unknown040; // cPS2GraphicsMan::Unknown6B80
        /* 0x050 */ t4Vector Unknown050; // cPS2GraphicsMan::Unknown5920
        /* 0x060 */ t4Matrix Unknown060; // cPS2GraphicsMan::Unknown6AF0
        /* 0x0A0 */ t4Matrix Unknown0A0; // cPS2GraphicsMan::Unknown5780
        /* 0x0E0 */ t4Matrix Unknown0E0; // cPS2GraphicsMan::Unknown57C0
        /* 0x120 */ t4Matrix Unknown120; // cPS2GraphicsMan::Unknown5800
        /* 0x160 */ t4Vector Unknown160; // cPS2GraphicsMan::Unknown5840
        /* 0x170 */ t4Vector Unknown170; // cPS2GraphicsMan::Unknown5850
        /* 0x180 */ t4Matrix Unknown180; // cPS2GraphicsMan::Unknown5860
        /* 0x1C0 */ t4Matrix Unknown1C0; // cPS2GraphicsMan::Unknown58A0
        /* 0x200 */ t4Vector Unknown200; // cPS2GraphicsMan::Unknown58E0
        /* 0x210 */ t4Vector Unknown210; // cPS2GraphicsMan::Unknown58F0
        /* 0x220 */ tUnknownScissor Scissor;
        /* 0x228 */ int ScissorIndex; // the defer manager's mActivePortIndex

        sViewportStack& operator=(const sViewportStack& other); // the implicit one, out of line
    };

    cPS2GraphicsMan(); // cGraphicsMan::construct allocates it (0x75E0 bytes, tag "PS2GraphicsMan")
    void PageFlip(bool flag);
    int GS_ID();
    int GS_Revision();
    int WaitVSync();
    // Unnamed (devvy: writeImageUpload16x16): writes the DMA packet that uploads a 16x16 32-bit image at main memory
    // address x to the GS base pointer y, then flushes the texture cache; advances *packet by 0xB0.
    void WriteImageUpload16x16(int x, int y, char** packet);
    // Unnamed: does the actual page flip; PageFlip passes true as the second argument.
    void FlipDisplayBuffers(bool flag, bool unknownFlag);
    // Unnamed (devvy: InitCharMatrices): starts a character model batch by sending the irradiance (0x6BB0) to VU1.
    int GetCurrentField(); // the field being displayed (the GS status register's FIELD bit)
    // Unnamed (devvy: SetBlendMatrices): appends a VIF packet that uploads the listed matrices of an array to the
    // packet at *cursor (and advances it).
    void SetBlendMatrices(struct tUnknownMatrixList* list, t4Matrix* matrices, unsigned long** cursor);
    // Names from the PSP build, placed by the retail vtable (0x00493260); see the .cpp.
    const char* GetDisplayModeName(int mode);
    void SetTVDisplayFormat(const tTVDisplayFormat& format);
    float GetViewportFOV();
    // One-line overrides, each in its own _Unknown unit.
    int GetNumDisplayModes();
    int GetDisplayMode();
    unsigned int GetScreenWidth();
    unsigned int GetScreenHeight();
    const tTVDisplayFormat& GetTVDisplayFormat();
    int getCurrentFrameCount();
    void SetShinyBoarder(bool shiny);
    void PushView();
    void PopView();
    void SetView(const t4Matrix& view);
    void SetView(float xAngle, float zAngle, float yAngle, const t4Vector& position);
    const t4Matrix& GetView();
    void AppendView(const t4Matrix& view);
    void IdentityView();
    void TranslateView(const t4Vector& translation);
    void ClearProjTextures();
    // Slots 21-23 (PSP names and order: PushViewport, PopViewport, SetViewportWindow).
    virtual void PushViewport();
    virtual void PopViewport();
    virtual void Purge();
    virtual void RotateView(float angle, const t4Vector& axis);
    virtual bool GetDTV() const;
    virtual bool IsRenderReady();
    virtual bool IsRenderIdle();
    virtual void SetIrradiance(const cIrradiance& irradiance, int unknown); // slot 69
    virtual cIrradiance& GetIrradiance();
    virtual tARGB GetTexel(unsigned int texture, float u, float v, eGMFilterMode filter); // slot 58
    virtual void SetViewportWindow(float x, float y, float w, float h, bool flag);
    virtual void SetViewportWindow(const tRect& rect, bool flag);
    virtual void SetViewportPerspective(float fov, float nearZ, float farZ);
    virtual void SetViewportOrthographic(float left, float top, float right, float bottom, float nearZ, float farZ,
                                         bool unknown1, bool unknown2);
    virtual void DrawSphere(const t4Vector& center, float radius, const tARGB& colour, int detail); // PSP name
    virtual void RenderLineStrip(int numVertices, const struct tUnknownMenuVertex* vertices, int unknown); // slot 73
    virtual void DrawCharShadowModel(const tMdfModelHeader* header, const char* data, const tARGB& shade);
    virtual void RenderDynamicParticleEmitter(const cDynamicEmitter* emitter);
    virtual void RenderDynamicParticleEmitter(const cDynamicColourEmitter* emitter);
    virtual void ResolveCharModel(tMdfModelHeader* header, char* data, int* parts, int& numParts,
                                  tMdfBlendedMatrix* blendedMats, float* morphWeights); // slot 109
    virtual t4Matrix GetNetMatrix();
    // Rebuilds the screen transforms when the view changed (PSP name).
    void updateNetMat();
    virtual void SetViewportZBias(float bias, const t4Vector& pos); // slot 27 (PSP name and signature)
    virtual int ClipBoundBox(const t4Vector& min, const t4Vector& max, const t4Matrix& transform); // slot 93
    // Unnamed: the cSpeedBoostFX render fills numVertices strip vertices in the returned buffer, then calls
    // EndMenuVertices to send them (the PSP allocates a deferred vertex buffer and calls AddFormattedTriStrip).
    struct tUnknownMenuVertex* BeginMenuVertices(int numVertices);
    // Draws numVertices menu vertices (0x30 bytes each) as a triangle strip, at most 0x48 to a packet; the packets
    // overlap by two vertices. Unnamed.
    void DrawMenuStrip(int numVertices, const struct tUnknownMenuVertex* vertices);
    // Clips the segment between vertices[0] and vertices[1] (clip-space points and outcodes alongside) to the
    // bounds, moving the outside ends onto them; false when nothing is left (unnamed).
    bool ClipLineSegment(struct tUnknownMenuVertex* vertices, t4Vector* points, int* codes);
    // Sets the dither matrix Unknown59E0 from 16 ints, clearing each entry's reserved bit. Unnamed.
    void SetDitherMatrix(const int* fields);
    void EndMenuVertices();
    void ComputeNetMatrix();
    // The depth-sort key of the point (a t4Vector): its w through the net matrix, scaled and clamped (unnamed).
    int CalcSortZ(void* point);
    // Unnamed: draws one wake segment, between lines seg and nextSeg (RenderBoardWake calls it per segment).
    void SendWakeRibbon(tBoardWakeVertex** verts, int currentLine, int maxLines, int numLines, int seg, int nextSeg,
                       float taperStart, float taperStep);
    // Unnamed: called for each saved entry while the defer manager chains layers 6 and 9.
    void QueueDepthFogPass(int index, unsigned long** chain, char** upload);
    // Unnamed (DevvyDont: queueOffsetBlur): draws the texel rectangle (u, v, uWidth, vHeight) of the texture at
    // texBase into the frame buffer at frameAddr (width by height), passes times (1 to 4), each pass offset
    // diagonally by offset sixteenths of a texel and added to the last, with the colour intensity / passes.
    void QueueOffsetBlur(int texBase, int texWidth, int u, int v, int uWidth, int vHeight, int frameAddr, float intensity,
                       int width, int height, int offset, int passes, char** upload);
    // Unnamed (DevvyDont: queueGreySubtract): subtracts a grey level from the frame-buffer area at frameAddr
    // (width by height) and scales the rest by alpha / 128.
    void QueueGreySubtract(int frameAddr, int width, int height, int grey, int alpha, char** upload);
    void QueueGlowPass(int index, unsigned long** chain, char** upload);
    void QueueScreenTintPass(int index, unsigned long** chain, char** upload);
    // Unnamed (devvy: queueScreenTintPass helper): writes the screen tint pass for the view at *upload.
    void DrawScreenTintPass(int index, char** upload);
    // Slots 53-55 (PSP names and order).
    virtual bool LockFrameToTexture(int textureId, bool flag);
    virtual bool RestoreFrameLock();
    virtual void ShadowClearLockTexture(int textureId, const tARGB& colour);
    virtual void DrawSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0, const t2Vector& uv1,
                            const tARGB& colour);
    virtual void DrawCharModel(const tMdfModelHeader* header, const char* data, float scale, bool flag, int unknown);
    virtual void DrawString3D(cFont& font, float x, float y, const char* str, float scaleX, float scaleY,
                              float scaleU, float scaleV, const tARGB& colour, float z);
    virtual void DrawString3D(cFont& font, float x, float y, const unsigned short* str, float scaleX, float scaleY,
                              float scaleU, float scaleV, const tARGB& colour, float z);
    virtual void DrawRotatedSprite(const t4Vector& position, const t2Vector& size, const t2Vector& uv0,
                                   const t2Vector& uv1, const tARGB& colour, float rotation, int count);
    virtual void GenerateBlendedMatrices(const t4Matrix* matrices, int* unknown, const tMdfBlendedMatrix* table,
                                         int count, t4Matrix* out); // slot 111
    virtual int GetOutCode(const t4Vector& pos);
    virtual t4Vector GetScreenCoord(const t4Vector& pos);
    virtual void RenderModel(const tInstanceRecord* instance, const tMaterialBlockRecord* materials,
                             const t4Matrix& transform, float alpha, const t4Matrix* animMats,
                             const t4Matrix* animMats2, int flags);
    virtual void GetMeshQuad(const tInstanceRecord* instance, int mesh, t3Vector* verts, t2Vector* uvs, tARGB* colours);
    virtual void RenderParticleEmitter(const tParticleEmitter& emitter);
    virtual void RenderSnowBoxFlakes(const tSnowBoxData& data);
    virtual void RenderSnowBoxFluffs(const tSnowBoxData& data);
    virtual void DrawFrame();
    virtual void RenderSplineFast(const t4Matrix& coefficients, const tARGB& colour, int steps);
    virtual void RenderIndexedTriList(int numTriangles, int numVertices, const unsigned char* triangles,
                                      const t3Vector* positions, const t2Vector* uvs, const tARGB* colours,
                                      const t3Vector& offset);
    virtual void RenderMultipleBoardTrails(BoardTrailInfoT* trails, int count);
    virtual void RenderBoardWake(tBoardWakeVertex** verts, int numSegs, int currentLine, int maxLines, int numLines,
                                 float taperStart, float taperStep);
    // July 17 prototype inline: queues the packet from start to end with the current draw state and scissor.
    // Retail skips it when the queue is full (the prototype asserts) and then steps past a quadword.
    void AddDMAToWorld(unsigned long* start, unsigned long* end, bool flag)
    {
        cPS2DeferManager* deferMan = mpDeferMan;
        sDrawState* drawState = m_pCurrentDrawState;
        if (deferMan->mNumSubmitDMA < 0xA28) {
            drawState->Unknown8 = (drawState->Unknown8 & ~0x1F) | (deferMan->mActivePortIndex & 0x1F);
            int unknown = deferMan->Unknown69CC0;
            // Retail indexes the uncached packet array by shifting (DevvyDont's form); &packets[n++] gives other registers.
            tUnknownDeferPacket* packet = reinterpret_cast<tUnknownDeferPacket*>(
                (deferMan->mNumSubmitDMA++ << 7) + (reinterpret_cast<unsigned int>(deferMan->Packets) | 0x30000000));
            packet->DrawState = *drawState;
            packet->Start = start;
            packet->End = end;
            packet->Unknown1C = unknown;
            packet->Flag = flag;
        }
        VifPtr += 2;
    }
    // Unnamed: fits the window to the screen and stores it in Scissor.
    void SetScissorFromWindow(float x, float y, float w, float h);
    void GetViewportPerspective(float& fov, float& nearZ, float& farZ);
    // Out-of-line copies of inlines (July 17 prototype .gnu.linkonce names, in retail order; func_ where
    // there is none or the name is already taken).
    const t4Matrix& GetGuardBandMatrix();
    int GetNumProjTextures() const;
    const tUnknownProjTexInfo& GetProjTexInfo(unsigned int index) const;
    void SetVifCodeState(VifCodeState state);
    void SetVUCodeInitType(VUCodeInitType type);
    void SetFixAlpha(int alpha, unsigned int context);
    int GetCurrentFrameBufferPage() const;
    int GetCurrentZBufferPage() const;
    int GetCurrentFBFormat() const;
    int GetCurrentZBFormat() const;
    cPS2TexMan* GetTextureMan();
    void SetMinFlipWait(int wait);
    int GetDisplayBufferAddress();
    int GetFrameBufferHeight();
    int GetFrameBufferWidth();
    int GetPSMFormat();
    void EnableFilter();
    void DisableFilter();
    void SetFilterBrightness(float brightness);
    float GetFilterBrightness();
    // Out-of-line copy of AddDMAToWorld without the VifPtr step (unnamed).
    void AddDMAToWorldNoVif(unsigned long* start, unsigned long* end, bool flag);
    cPS2DeferManager* GetDeferMan() const;
    int GetNumPathEvents();
    void SetLightMats(const tLightMats& mats);
    int projOutCode(const t4Vector& pos);
    // Inline names from the July 17 prototype.
    void SetScreenBrightness(float brightness);
    float GetScreenBrightness();
    virtual bool SetDisplayMode(int mode); // slot 4
    virtual cGridMesh* CreateGridMesh(int width, int height, int flags);
    virtual void Init();
    virtual void SetDTV(bool dtv);
    virtual void SetScreenClearColour(const tRGB& colour);
    virtual tRect GetViewportWindow();
    virtual void SetTVDisplayFormat(GMDisplayFormat format);
    virtual void AddProjectiveTexture(const t4Vector& position, const t4Matrix& matrix1, const t4Matrix& matrix2,
                                      float value, int textureId);
    // Texture slots (PSP names, placed by the vtable).
    virtual void InitTextures(int memType);
    virtual void SetTextureMemType(int memType);
    virtual int AddTexture(const SHAPE* shape, const char* name, eGMTexLockType lockType, bool flag, int index);
    virtual int AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                           unsigned int unknown, int texelFormat, int clutFormat, const char* clut,
                           eGMTexLockType lockType, bool flag, int index);
    virtual void SetNewTextureData(int textureId, const SHAPE* shape, bool copy);
    virtual void SetNewTextureData(int textureId, const char* data, unsigned int width, unsigned int height,
                                   unsigned int depth, int texelFormat, int clutFormat, const char* clut, bool copy);
    virtual void RemoveTexture(int textureId);
    virtual bool IsValidTexture(int textureId);
    virtual int AddLockedFrameTexture(int width, int height, int texelFormat);
    virtual unsigned int GetTextureWidth(int textureId);
    virtual unsigned int GetTextureHeight(int textureId);
    virtual void CreateScreenGrabTexture(tScreenGrabHandle& handle, unsigned int width, unsigned int height);
    virtual void RemoveScreenGrabTexture(tScreenGrabHandle& handle);
    virtual void TakeScreenGrab(const tScreenGrabHandle& handle);
    virtual void PlatformPurgeTextures();
    // cPS2GraphicsMan's own virtuals, slots 122 and 123: the PSP cPSPGraphicsMan also has a second
    // SetDisplayMode and GetDisplayMode. 123 finds the mode that has these properties (-1 if none).
    virtual bool SetDisplayMode(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5, int unknown6);
    virtual int GetDisplayMode(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5, int unknown6);
    // Slot 124, the last (retail vtable): starts a character model batch (devvy: InitCharMatrices) by sending the
    // irradiance (0x6BB0) to VU1.
    virtual void InitCharMatrices(float scale);
    // Unnamed; see docs/unnamed_symbols.md.
    void OnGSInterrupt(); // the GS interrupt's work
    void OnDMAInterrupt(); // the DMA channel 0 interrupt's work
    bool UploadImage(int unknown1, int unknown2, int unknown3, int unknown4, int unknown5); // flushes, then UploadImageRows
    void UploadImageRows(int unknown5, int unknown6, int unknown3, int unknown4, int unknown7, int unknown8, int unknown1,
                       int unknown2);
    void DrawTrailStrips(const BoardTrailInfoT* strips, int numStrips, int unknown1, int unknown2, bool unknown3,
                       float unknown4, float unknown5);
    void DrawTrailStripsEach(const BoardTrailInfoT* strips, int numStrips, int unknown1, int unknown2, bool unknown3);
    void SendTrailRibbon(tBxVertex** verts, int startIndex, int stripLength, int unknown1, int unknown2,
                       bool unknown3, float alphaMultiplier, float alphaDelta); // draws one trail
    // Sets the display up from one mode's values (DevvyDont: applyDisplayMode): the display and frame buffer
    // sizes and formats, the GS reset arguments, the VRAM pages; false if zFormat does not suit frameFormat.
    bool ApplyDisplayMode(unsigned int displayWidth, unsigned int displayHeight, unsigned int frameWidth,
                       unsigned int frameHeight, unsigned int displayFormat, unsigned int frameFormat,
                       unsigned int zFormat, short resetMode, short interlace, short fieldMode, bool dtv);
    void loadexecpurge(); // removes the GS and DMA interrupt handlers (slot 119)
    void InitCharModelPart(tMdfModelHeader* header, int part, tMdfBlendedMatrix* table, const t4Matrix* matrices);
    void SetTextureFunction(int textureId, int value); // passes both on to the texture manager's SetTextureFunction
    void UpdateFullScreenEffects(int index); // slot 115: resets entry index of three tables (each in its own _Unknown unit)
    void RenderFullScreenEffects(int index); // slot 116: saves Unknown6AF0 and the scissor as entry index
    void CopyFogSettings(int index); // Unknown6C64[index]: defaults and cDepthFog::m_Colour
    void BuildDepthFogTable(char* table, int index); // builds view index's 1KB depth fog table
    // Copies z to the frame buffer for the fog pass (DevvyDont: writeZToFrameCopy); advances *packet.
    void WriteZToFrameCopy(int index, int zPage, int framePage, int height, char** packet);
    void WriteFogDraw(int index, int texBase, char** packet); // the fog pass's draw; advances *packet
    // Blends the fog colour over view index's scissor rectangle (DevvyDont: writeFogBlend); advances *packet.
    void WriteFogBlend(int index, char** packet);
    // Adds the texture at texBase (texWidth by texHeight) over the rectangle (x, y, width, height) of the frame
    // buffer at frameAddr, in 32-pixel strips, with the given grey and alpha (DevvyDont: queueTextureAdd).
    void QueueTextureAdd(int texBase, int texWidth, int texHeight, int frameAddr, int x, int y, int width, int height,
                       int grey, int alpha, char** upload);
    void SaveScreenTint(int index); // Unknown6CA4[index]: six float defaults
    void CopyGlowSettings(int index); // Unknown6CD4[index]: seven float defaults
    // Writes a VU packet: the matrix, flags, then matrix2 and data if given (unknown isn't read).
    void WriteModelHeader(const t4Matrix& matrix, const t4Vector* rows, int unknown, const t4Matrix* matrix2,
                       const t4Vector* data, int flags, unsigned long*& packet);
    bool IsZFormatCompatible(int frameFormat, int zFormat); // whether a z buffer format suits a frame buffer format
    void SetRGBScale(const tRGB& colour);
    tRGB GetRGBScale();
    t4Vector ProjectToScreen(const t4Vector& v); // to screen coordinates
    t4Vector ProjectToClip(const t4Vector& v);
    unsigned int CheckProjectiveTexturesHits(const t4Vector& min, const t4Vector& max); // the projected textures the box is in
    void SetTextureFilter(int textureId, int mmin, int mmag, int l, int k); // sets a texture's TEX1 filtering
    void PlatformUploadTextures();
    void EnumerateDisplayModes(); // PSP name
    void SetShadowCharMatrices(const t4Matrix& matrix, const t4Vector& v1, const t4Vector& v2); // slot 101
    void WriteFramePacket(unsigned long*& packet, int fbMask, int which); // a FRAME_1/FRAME_2 packet
    int GetBufferBlocks(int width, int height, int psm1, int psm2, int zpsm); // GS memory for the buffers, in blocks
    bool IsFrameReady();
    bool IsFlipIdle();
    static void RenderThreadEntry(void* arg); // the render thread's entry (arg is the manager)
    void RunDmaKickThread();
    void SetLensFXCallBack(void (*callback)(void* data), void* data);
    void update();

    // The object is 0x75E0 bytes.
    // cGraphicsMan is 0x10DC bytes, its vtable pointer at 0x10D8.
    /* 0x10DC */ int mViewportStackIdx; // July 17 assert "mViewportStackIdx < kViewportStackSize - 1" (the PSP keeps a pointer, CurrentViewport)
    /* 0x10E0 */ t4Matrix ViewStack[12]; // PSP name (the July 17 asserts call its size kViewMatrixStackSize); CurrentView points into it; the constructor builds 12
    /* 0x13E0 */ int mViewStackIdx; // the view stack depth; named by the July 17 assert "mViewStackIdx < kViewMatrixStackSize" (0x810 in its PushView/PopView)
    /* 0x13E4 */ t4Matrix* CurrentView; // PSP name; GetView in the July 17 prototype returns it
    /* 0x13E8 */ t4Matrix* Unknown13E8; // where GenerateBlendedMatrices writes when given no output
    /* 0x13EC */ int NumProjTextures; // GetNumProjTextures in the July 17 prototype
    /* 0x13F0 */ tUnknownProjTexInfo ProjTextures[8];
    /* 0x18F0 */ cPS2DeferManager* mpDeferMan; // GetDeferMan in the July 17 prototype (next to the texture manager)
    /* 0x18F4 */ cPS2TexMan* mpTexMan; // inferred from the bxps2tex calls on it
    /* 0x18F8 */ int TextureUsed[2000];
    /* 0x3838 */ int TextureUsedSaved[2000];
    /* 0x5778 */ char Unknown5778[0x8];
    /* 0x5780 */ t4Matrix Unknown5780;
    /* 0x57C0 */ t4Matrix Unknown57C0;
    /* 0x5800 */ t4Matrix Unknown5800;
    /* 0x5840 */ t4Vector Unknown5840;
    /* 0x5850 */ t4Vector Unknown5850;
    /* 0x5860 */ t4Matrix Unknown5860;
    /* 0x58A0 */ t4Matrix Unknown58A0; // projects to the screen (ProjectToScreen, ProjectToClip)
    /* 0x58E0 */ t4Vector Unknown58E0; // screen scale
    /* 0x58F0 */ t4Vector Unknown58F0; // screen offset
    /* 0x5900 */ tUnknownScissor Scissor;
    /* 0x5908 */ float Unknown5908;
    /* 0x590C */ float Unknown590C;
    /* 0x5910 */ float Unknown5910;
    /* 0x5914 */ char Unknown5914[0xC];
    /* 0x5920 */ t4Vector Unknown5920;
    /* 0x5930 */ t4Matrix Unknown5930[2]; // Unknown6AF0 saved by RenderFullScreenEffects
    /* 0x59B0 */ tUnknownScissor Unknown59B0[2]; // Scissor saved by RenderFullScreenEffects
    /* 0x59C0 */ int NumPathEventsCur0; // the number of saved entries
    /* 0x59C4 */ int NumDisplayModes;
    /* 0x59C8 */ int CurrentDisplayMode;
    /* 0x59CC */ tDisplayMode* DisplayModes;
    /* 0x59D0 */ int Unknown59D0; // 1 when the display buffer is 16-bit (ApplyDisplayMode)
    /* 0x59D4 */ char Unknown59D4[0xC];
    /* 0x59E0 */ tGS_DIMX Unknown59E0; // the GS dither matrix (SetDitherMatrix sets it)
    /* 0x59E8 */ int Unknown59E8; // EnableFilter and DisableFilter set it
    /* 0x59EC */ unsigned int Unknown59EC[3]; // an RGB scale, 128 is 1.0 (SetRGBScale/GetRGBScale)
    /* 0x59F8 */ unsigned int ScreenFade; // 128 is black, 0 full brightness
    /* 0x59FC */ float Unknown59FC; // clamped to 0..2 (SetFilterBrightness; the July 17 SetScreenBrightness)
    /* 0x5A00 */ unsigned long* VifPtr; // where the next DMA packet is written (VifPtr, VifBuff, GifPtr, GifBuff: July 17 asserts "VifPtr - VifBuff <= kVifBuffSize")
    /* 0x5A04 */ unsigned long* VifBuff; // the start of this frame's packet buffer
    /* 0x5A08 */ char* Unknown5A08; // the packet buffers' allocation (Init; VifPtr and VifBuff are it aligned to 0x80)
    /* 0x5A0C */ char* Unknown5A0C; // two 0xCCC80-byte packet buffers, one per frame (DrawFrame swaps them)
    /* 0x5A10 */ int Unknown5A10;   // which packet buffer this frame writes
    /* 0x5A14 */ char* GifPtr; // where the next texture upload is written (cPS2DeferManager::BuildChain)
    /* 0x5A18 */ char* GifBuff; // the start of this frame's upload buffer
    /* 0x5A1C */ char* Unknown5A1C; // the upload buffers' allocation (Init)
    /* 0x5A20 */ char* Unknown5A20; // two 0x26600-byte texture upload buffers
    /* 0x5A24 */ int Unknown5A24;   // which upload buffer this frame writes
    /* 0x5A28 */ unsigned long* Unknown5A28; // the menu vertex packet BeginMenuVertices started (EndMenuVertices sends it)
    /* 0x5A2C */ char* Unknown5A2C;          // where it ends
    /* 0x5A30 */ unsigned int Unknown5A30; // the frame buffer's width in pixels (XYOFFSET centres on it)
    /* 0x5A34 */ unsigned int Unknown5A34; // its height
    /* 0x5A38 */ unsigned int Unknown5A38; // the display buffer's PSM
    /* 0x5A3C */ unsigned int Unknown5A3C; // the frame buffer's PSM (FRAME register)
    /* 0x5A40 */ int Unknown5A40; // a GS z buffer format (0x31 is PSMZ24)
    /* 0x5A44 */ short Unknown5A44; // sceGsResetGraph's interlace argument
    /* 0x5A46 */ short Unknown5A46; // its field/frame mode argument
    /* 0x5A48 */ short Unknown5A48; // its output mode argument (2)
    /* 0x5A4A */ char Unknown5A4A[0x2];
    /* 0x5A4C */ bool mDTV; // GetDTV returns it
    /* 0x5A50 */ unsigned int Unknown5A50; // the frame buffer's width in 64-pixel units (FRAME register)
    /* 0x5A54 */ int Unknown5A54; // the displayed picture's width in pixels (TakeScreenGrab copies it)
    /* 0x5A58 */ int Unknown5A58; // its height
    /* 0x5A5C */ int Unknown5A5C; // the displayed buffer's width in 64-pixel units
    /* 0x5A60 */ int Unknown5A60; // DISPLAY MAGV (0)
    /* 0x5A64 */ int Unknown5A64; // DISPLAY MAGH, from the display width
    /* 0x5A68 */ unsigned int Unknown5A68; // the display buffer's size in VRAM pages
    /* 0x5A6C */ unsigned int Unknown5A6C; // the frame buffer's size in VRAM pages
    /* 0x5A70 */ unsigned int Unknown5A70; // the z buffer's size in VRAM pages
    /* 0x5A74 */ int Unknown5A74; // getCurrentFrameCount returns it
    /* 0x5A78 */ unsigned int Unknown5A78; // the frame buffer's base page as allocated
    /* 0x5A7C */ unsigned int Unknown5A7C; // the display buffer's base page
    /* 0x5A80 */ unsigned int Unknown5A80; // the z buffer's base page
    /* 0x5A84 */ unsigned int Unknown5A84; // the frame buffer's base page (FRAME register)
    /* 0x5A88 */ unsigned int Unknown5A88; // GetDisplayBufferAddress returns it
    /* 0x5A8C */ volatile int Unknown5A8C; // a state the interrupt handlers move on
    /* 0x5A90 */ volatile int Unknown5A90[2];
    /* 0x5A98 */ volatile int Unknown5A98; // the packet buffer index being sent (RunDmaKickThread)
    /* 0x5A9C */ unsigned int Unknown5A9C; // its second VIF1 chain (copied from Unknown5AAC)
    /* 0x5AA0 */ char* Unknown5AA0;        // its second GIF chain (copied from Unknown5AB4)
    // The frame handed to the interrupt handlers by DrawFrame.
    /* 0x5AA4 */ volatile int Unknown5AA4;   // its packet buffer index (read by the interrupt handlers)
    /* 0x5AA8 */ unsigned long* Unknown5AA8; // its packet chain start
    /* 0x5AAC */ unsigned int Unknown5AAC;   // the chain head BuildChain returns
    /* 0x5AB0 */ char* Unknown5AB0;          // its upload buffer start
    /* 0x5AB4 */ char* Unknown5AB4;          // the upload head BuildChain returns
    /* 0x5AB8 */ int Unknown5AB8; // GS interrupts to wait for while Unknown5A8C is 4
    /* 0x5ABC */ int Unknown5ABC; // GS interrupts counted so far
    /* 0x5AC0 */ int IntcHandlerId; // the GS interrupt handler
    /* 0x5AC4 */ int DmacHandlerId; // the DMA channel 0 handler
    /* 0x5AC8 */ int SemaId; // signalled from the interrupt handlers
    /* 0x5ACC */ int Unknown5ACC; // a semaphore guarding the frame hand-over (DrawFrame)
    /* 0x5AD0 */ int ThreadId; // the render thread
    /* 0x5AD4 */ char Unknown5AD4[0xC];
    /* 0x5AE0 */ char Unknown5AE0[0x1000]; // the render thread's stack (Init)
    /* 0x6AE0 */ unsigned int ScreenClearColour; // 0xBBGGRR
    /* 0x6AE4 */ char Unknown6AE4[0xC];
    /* 0x6AF0 */ t4Matrix Unknown6AF0;
    /* 0x6B30 */ t4Matrix Unknown6B30; // the clip transform GetOutCode uses (ComputeNetMatrix builds it)
    /* 0x6B70 */ t4Vector Unknown6B70;
    /* 0x6B80 */ t4Vector Unknown6B80;
    /* 0x6B90 */ int Unknown6B90; // PopViewport clears it
    /* 0x6B94 */ tTVDisplayFormat mTVDisplayFormat;
    /* 0x6BA8 */ char Unknown6BA8[0x8];
    /* 0x6BB0 */ char mIrradiance[0xA0]; // the cIrradiance GetIrradiance returns (cIrradiance is 0xA0)
    /* 0x6C50 */ int Unknown6C50;    // Init clears it
    /* 0x6C54 */ int Unknown6C54[4]; // Init clears them
    // Per-view copies of the effect statics (CopyFogSettings, SaveScreenTint, CopyGlowSettings).
    /* 0x6C64 */ struct tUnknownDepthFogState {
        float NearPlane;
        float FarPlane;
        int Exponent;
        float Density;
        tARGB Colour;
    } Unknown6C64[2];
    /* 0x6CA4 */ struct tUnknownScreenTintState {
        float ColourR;
        float ColourG;
        float ColourB;
        float FillR;
        float FillG;
        float FillB;
    } Unknown6CA4[2];
    /* 0x6CD4 */ struct tUnknownLightGlowState {
        float MinIntensity;
        float ModIntensity;
        float CopyIntensity;
        float FrameSrcScale;
        float FrameDstScale;
        float IntensityTex2;
        float IntensityTex3;
    } Unknown6CD4[2];
    /* 0x6D0C */ void (*Unknown6D0C)(void* data); // SetLensFXCallBack; RunDmaKickThread calls it between DMA phases
    /* 0x6D10 */ void* Unknown6D10;               // its argument
    /* 0x6D14 */ int Unknown6D14; // SetShinyBoarder sets it
    /* 0x6D18 */ char Unknown6D18[0x8];
    /* 0x6D20 */ sViewportStack ViewportStack[4]; // PSP name
    /* 0x75E0 */ char Unknown75E0[0x0];
};

// Writes GS line primitives into a packet. Only what decompiled code uses is declared.
// One line vertex as cLineBuilder reads it (no source name): texture coordinates and the colour bytes.
struct tUnknownLineVertex {
    /* 0x00 */ float U;
    /* 0x04 */ float V;
    /* 0x08 */ char Unknown08[0x8];
    /* 0x10 */ unsigned int R;
    /* 0x14 */ unsigned int G;
    /* 0x18 */ unsigned int B;
    /* 0x1C */ unsigned int A;
};

class cLineBuilder {
public:
    cLineBuilder(unsigned long*& packet);
    ~cLineBuilder(); // closes the packet and queues it with the current draw state
    // Unnamed; see docs/unnamed_symbols.md.
    void CloseStrip();                                                     // closes the open strip
    void AddVertex(const tUnknownLineVertex& vertex, const t4Vector& pos); // adds a vertex
    void BeginStrip(const tUnknownLineVertex& vertex, const t4Vector& pos); // starts a strip

    /* 0x00 */ unsigned long** mppPacket;
    /* 0x04 */ unsigned long* mpUncached; // the packet pointer in the uncached-accelerated segment
    /* 0x08 */ unsigned long* Unknown08;  // the packet's header, reserved by the first strip
    /* 0x0C */ unsigned long* Unknown0C;  // the open strip's tag
    /* 0x10 */ int Unknown10;             // the open strip's vertex count
};

// The GS (cause 2) and DMA channel 0 interrupt handlers; arg is the graphics manager (no source names).
int GSInterruptHandler(int cause, void* arg, void* addr);
int DMAInterruptHandler(int channel, void* arg, void* addr);
// The direction and distance from pos to a light, if pos is within the light's range (no source names).
bool getSpotLightDir(const t3Vector& pos, t4Vector& dir, const tLightRecord* light, float* dist, float* invDist,
                   float* facing);
bool getPointLightDir(const t3Vector& pos, t4Vector& dir, const tLightRecord* light, float* dist, float* invDist);
// Packet pieces for cPS2GraphicsMan::WriteModelHeader (no source names).
void WriteMatrixUnpack(const t4Matrix& matrix, unsigned long*& packet);
void WriteLightUnpack(const t4Vector* data, const t4Vector& unused, const t4Vector* rows,
                   unsigned long*& packet);

#endif /* RENDER_PS2GRAPHICSMAN_H */
