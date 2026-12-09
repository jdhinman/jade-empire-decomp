// Function: je_render_005dc7d0
// Address:  0x005dc7d0 (760 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:25:33.643Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc7d0
/*
 * Notes:
 * CUISpriteRenderer::AddSprite (0x005dc7d0, 760 B) appends a 2D UI sprite quad (or dual-quad) to the global sprite batch vertex buffer in the 2D UI/HUD rendering subsystem (__thiscall, 1 pointer arg const SSpriteDrawParams* pParams, ret 0x4).
 * 
 * Parameters & Key Offsets:
 * - `this` (CUISpriteRenderer): m_Material (+0x04), m_szTexName (+0x40), m_nTextureId (+0x74, lazily resolved via ResolveTextureHandle when -1).
 * - `pParams` (SSpriteDrawParams): integer screen rect m_nLeft/Top/Right/Bottom (+0x00..+0x0c), m_nAlign (+0x10), m_nParam14 (+0x14), m_bFlag18 (+0x18), RGB color tint floats m_fRed/Green/Blue (+0x1c..+0x24, sentinel -1.0f = untinted), m_fAlpha (+0x28), m_nParam2c/30 (+0x2c/+0x30), m_bDoubleQuad (+0x35), m_bFlag36 (+0x36).
 * - Globals: g_nActiveViewport (16-bit index into 10-byte SViewportInfo entries providing short m_nWidth/m_nHeight), g_VertexBuffer (2048-dword batch buffer), g_nVertexBufferDwords, g_nCurrentTextureId, g_pCurrentMaterial, g_bCurrentHasColor, g_fCurrentAlpha, g_nRenderState (set to 2).
 * 
 * Algorithm & Side Effects:
 * - Normalizes the 4 screen-space bounds by the active viewport width/height into [0..1] floats.
 * - Determines bHasColor by checking if any RGB channel differs from -1.0f; computes batch dword reservation `(bHasColor ? 6 : 4) * (m_bDoubleQuad ? 8 : 4)`.
 * - Flushes the current sprite batch via FlushSpriteBatch(g_fCurrentAlpha) whenever texture ID, color mode, or alpha changes, or when the vertex buffer would reach/exceed 0x800 dwords, then updates global batch state.
 * - Calls ComputeQuadBounds and BuildQuadVertices into an 8-vertex local SSpriteVertex array (20 bytes/vertex), then streams either untinted 5-dword (pos+uv) or tinted 6-dword (pos+ARGB+uv) vertices into g_VertexBuffer, packing ARGB via `255.0f * (GetGlobalSpriteAlpha() * m_fAlpha)` and `255.0f * R/G/B`.
 * - Increments g_nVertexBufferDwords, sets g_nRenderState = 2, and calls UpdateSpriteBatchState().
 * 
 * Compiler Codegen Notes:
 * - Loading short viewport dimensions into int locals nW/nH prevents MSVC 7.1 from rewriting paired float divisions into reciprocal multiplications, emitting exact `fdiv st, st(1)` / `fdiv st, st(2)`.
 * - Wrapping BuildQuadVertices in a small inline helper scopes `nNumVerts` so MSVC coalesces its stack slot with `nW`/`fX0` into the exact 0xc4-byte frame.
 * - Writing `255.0f * (GetGlobalSpriteAlpha() * pParams->m_fAlpha)` reproduces the exact instruction schedule of `fmul 255.0f` after `or ah, 0xc`.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CVector2 {
    float u;
    float v;
};

struct SQuadBounds {
    float x0;
    float y0;
    float x1;
    float y1;
};

struct SSpriteVertex {
    CVector3 m_vPos;
    CVector2 m_vUV;
};

struct SSpriteColorVertex {
    CVector3 m_vPos;
    unsigned long m_dwColor;
    CVector2 m_vUV;
};

struct SViewportInfo {
    short m_nWidth;
    short m_nHeight;
    short m_nPad04;
    short m_nPad06;
    short m_nPad08;
};

struct SSpriteDrawParams {
    int m_nLeft;             // +0x00
    int m_nTop;              // +0x04
    int m_nRight;            // +0x08
    int m_nBottom;           // +0x0c
    unsigned char m_nAlign;  // +0x10
    unsigned char m_pad11[3];
    int m_nParam14;          // +0x14
    unsigned char m_bFlag18; // +0x18
    unsigned char m_pad19[3];
    float m_fRed;            // +0x1c
    float m_fGreen;          // +0x20
    float m_fBlue;           // +0x24
    float m_fAlpha;          // +0x28
    int m_nParam2c;          // +0x2c
    int m_nParam30;          // +0x30
    unsigned char m_bPad34;  // +0x34
    unsigned char m_bDoubleQuad; // +0x35
    unsigned char m_bFlag36; // +0x36
};

extern short g_nActiveViewport;
extern SViewportInfo g_Viewports[];
extern unsigned long g_VertexBuffer[];
extern int g_nVertexBufferDwords;
extern int g_nCurrentTextureId;
extern void* g_pCurrentMaterial;
extern bool g_bCurrentHasColor;
extern float g_fCurrentAlpha;
extern int g_nRenderState;

extern "C" int ResolveTextureHandle(const char* szTextureName);
extern "C" void FlushSpriteBatch(float fAlpha);
extern "C" float GetGlobalSpriteAlpha();
extern "C" void UpdateSpriteBatchState();

struct CUISpriteRenderer {
    int m_nPad00;
    int m_Material;            // +0x04
    unsigned char m_pad08[0x38];
    const char* m_szTexName;   // +0x40
    unsigned char m_pad44[0x30];
    int m_nTextureId;          // +0x74

    void ComputeQuadBounds(SQuadBounds* pOut, float fX0, float fY0, float fX1, float fY1, int nAlign, int nParam14, unsigned char bFlag18);
    void BuildQuadVertices(SSpriteVertex* pVerts, int& rNumVerts, SQuadBounds& rBounds, float fX0, float fY0, float fX1, float fY1, int nParam2c, int nParam30, unsigned char bDoubleQuad, unsigned char bFlag36);
    void AddSprite(const SSpriteDrawParams* pParams);
    inline int BuildQuadVerts(SSpriteVertex* aVerts, SQuadBounds& bounds, float fX0, float fY0, float fX1, float fY1, const SSpriteDrawParams* pParams) {
        int nNumVerts;
        BuildQuadVertices(aVerts, nNumVerts, bounds, fX0, fY0, fX1, fY1, pParams->m_nParam2c, pParams->m_nParam30, pParams->m_bDoubleQuad, pParams->m_bFlag36);
        return nNumVerts;
    }
};

void CUISpriteRenderer::AddSprite(const SSpriteDrawParams* pParams)
{
    int nW = g_Viewports[g_nActiveViewport].m_nWidth;
    int nH = g_Viewports[g_nActiveViewport].m_nHeight;
    float fX0 = (float)pParams->m_nLeft / (float)nW;
    float fY0 = (float)pParams->m_nTop / (float)nH;
    float fX1 = (float)pParams->m_nRight / (float)nW;
    float fY1 = (float)pParams->m_nBottom / (float)nH;

    bool bHasColor = (pParams->m_fRed != -1.0f || pParams->m_fGreen != -1.0f || pParams->m_fBlue != -1.0f);

    if (m_nTextureId == -1) {
        m_nTextureId = ResolveTextureHandle(m_szTexName);
    }

    int nTextureId = m_nTextureId;
    int nDwordCount = (bHasColor ? 6 : 4) * (pParams->m_bDoubleQuad ? 8 : 4);

    if (nTextureId != g_nCurrentTextureId ||
        bHasColor != g_bCurrentHasColor ||
        pParams->m_fAlpha != g_fCurrentAlpha ||
        g_nVertexBufferDwords + nDwordCount >= 0x800)
    {
        FlushSpriteBatch(g_fCurrentAlpha);
        g_nCurrentTextureId = nTextureId;
        g_pCurrentMaterial = &m_Material;
        g_bCurrentHasColor = bHasColor;
        g_fCurrentAlpha = pParams->m_fAlpha;
    }

    SQuadBounds bounds;
    ComputeQuadBounds(&bounds, fX0, fY0, fX1, fY1, pParams->m_nAlign, pParams->m_nParam14, pParams->m_bFlag18);

    SSpriteVertex aVerts[8];
    int nNumVerts = BuildQuadVerts(aVerts, bounds, fX0, fY0, fX1, fY1, pParams);

    unsigned long* pDst = &g_VertexBuffer[g_nVertexBufferDwords];
    if (!bHasColor) {
        for (int i = 0; i < nNumVerts; i++) {
            *(CVector3*)pDst = aVerts[i].m_vPos;
            *(CVector2*)(pDst + 3) = aVerts[i].m_vUV;
            pDst += 5;
        }
    } else {
        unsigned long dwColor =
            ((((((int)(255.0f * (GetGlobalSpriteAlpha() * pParams->m_fAlpha)) << 8)
            | (int)(255.0f * pParams->m_fRed)) << 8)
            | (int)(255.0f * pParams->m_fGreen)) << 8)
            | (int)(255.0f * pParams->m_fBlue);
        for (int i = 0; i < nNumVerts; i++) {
            *(CVector3*)pDst = aVerts[i].m_vPos;
            pDst[3] = dwColor;
            *(CVector2*)(pDst + 4) = aVerts[i].m_vUV;
            pDst += 6;
        }
    }

    g_nVertexBufferDwords += nDwordCount;
    g_nRenderState = 2;
    UpdateSpriteBatchState();
}
