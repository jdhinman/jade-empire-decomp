// Function: je_render_00613780
// Address:  0x00613780 (379 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:09:41.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613780
/*
 * Notes:
 * CAurGrassPatch::RenderPatch evaluates distance-based alpha fade, updates near-field geometry, binds shader constants and textures, and submits indexed draw calls for a procedural grass patch. Parameters: implicit this pointer in ecx (CAurGrassPatch*), int nPassFlags, and void* pRenderContext. It immediately exits if flag bit 2 (0x4) in m_nFlags (+0x2) is clear or m_nTriCount (+0xc) is zero. Using m_nGrassTypeIndex (+0x10) into the 108-byte SGrassTypeDesc array g_pGrassTypes, it reads m_fFadeStart (+0x50) and m_fFadeEnd (+0x54) and computes linear fade alpha from m_fCameraDistSq (+0x4), aborting when fully faded (m_fCameraDistSq >= fFadeEnd or fAlpha <= 0.0f). Within g_fGrassDetailDist (225.0f), it invokes UpdatePatchGeometry(pRenderContext). After confirming flag bit 3 (0x8) and a valid primary texture on m_pMaterial (+0x38), it uploads fAlpha to vertex shader register 0x5e and pixel shader constant 1, binds the primary texture with g_bGrassRenderPassFlag set, binds m_pSecondaryTexture (+0x48), submits DrawGrassBuffers with m_nRawVertexCount - 12, and adds m_nTriCount to g_nRenderedGrassTriangles.
 */

struct SColor4f {
    float r;
    float g;
    float b;
    float a;
};

struct SGrassTypeDesc {
    unsigned int m_pad00[20];
    float m_fFadeStart;
    float m_fFadeEnd;
    unsigned int m_pad58[5];
};

struct CAurTexture {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual bool IsInvalid() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void Bind() = 0;
};

struct CGrassMaterial {
    unsigned int m_pad00[30];
    CAurTexture* m_pTexture;
};

extern SGrassTypeDesc* g_pGrassTypes;
extern float g_fGrassDetailDist;
extern int g_bGrassRenderPassFlag;
extern int g_nRenderedGrassTriangles;

void __cdecl SetVertexShaderConst4f(int nReg, float x, float y, float z, float w);
void __cdecl SetPixelShaderConst4f(int nReg, const SColor4f* pColor, int nCount);
void __cdecl DrawGrassBuffers(void* pVertexBuf, void* pIndexBuf, int nVertexCount, int nTriCount);

struct CAurGrassPatch {
    unsigned short m_nRawVertexCount;
    unsigned char m_nFlags;
    unsigned char m_pad03;
    float m_fCameraDistSq;
    unsigned int m_pad08;
    int m_nTriCount;
    int m_nGrassTypeIndex;
    unsigned int m_pad14[9];
    CGrassMaterial* m_pMaterial;
    unsigned int m_pad3C[3];
    CAurTexture* m_pSecondaryTexture;
    void* m_pVertexBuffer;
    void* m_pIndexBuffer;

    void UpdatePatchGeometry(void* pRenderContext);
    void RenderPatch(int nPassFlags, void* pRenderContext);
};

void CAurGrassPatch::RenderPatch(int nPassFlags, void* pRenderContext) {
    if ((m_nFlags & 4) == 0 || m_nTriCount == 0) {
        return;
    }
    SGrassTypeDesc* pType = &g_pGrassTypes[m_nGrassTypeIndex];
    float fFadeStart = pType->m_fFadeStart;
    float fFadeEnd = pType->m_fFadeEnd;
    float fAlpha;
    if (m_fCameraDistSq < fFadeStart) {
        fAlpha = 1.0f;
    } else if (m_fCameraDistSq < fFadeEnd) {
        fAlpha = 1.0f - (m_fCameraDistSq - fFadeStart) / (fFadeEnd - fFadeStart);
        if (fAlpha <= 0.0f) {
            return;
        }
    } else {
        return;
    }
    if (m_fCameraDistSq < g_fGrassDetailDist) {
        UpdatePatchGeometry(pRenderContext);
    }
    if ((m_nFlags & 8) == 0 || m_pMaterial->m_pTexture == 0 || m_pMaterial->m_pTexture->IsInvalid()) {
        return;
    }
    int nVertCount = m_nRawVertexCount - 12;
    SetVertexShaderConst4f(0x5e, 0.0f, 0.0f, 0.0f, fAlpha);
    SColor4f cFadeColor;
    cFadeColor.r = 0.0f;
    cFadeColor.g = 0.0f;
    cFadeColor.b = 0.0f;
    cFadeColor.a = fAlpha;
    SetPixelShaderConst4f(1, &cFadeColor, 1);
    g_bGrassRenderPassFlag = 1;
    m_pMaterial->m_pTexture->Bind();
    g_bGrassRenderPassFlag = 0;
    m_pSecondaryTexture->Bind();
    DrawGrassBuffers(m_pVertexBuffer, m_pIndexBuffer, nVertCount, m_nTriCount);
    g_nRenderedGrassTriangles += m_nTriCount;
}
