// Function: je_render_005fc260
// Address:  0x005fc260 (480 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:41:51.135Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fc260
/*
 * Notes:
 * CMeshRenderNode::RenderTransparent(void* pRenderPass) renders a mesh node flagged with material bit 0x80000 in the D3D9 renderer. After verifying m_pMaterial (+0x38) is non-null and HasMaterialFlag(0x80000) (vtable +0x60) returns true, it configures the shader manager at g_pRenderSystem->m_pShaderMgr (+0x440) (calling ApplyMaterialFast in the non-null branch and ApplyMaterialFull with &m_pMaterial->m_nData78 in the fallback branch, which constant-folds to 0x78), and sets D3DRS_FILLMODE (state 8) via Dx9SetRenderState (logging through Dx9CheckResult at Dx9_State.h line 0x6f and caching in g_aRenderStateCache) using g_aFillModes[g_bWireframeMode ? 1 : 2]. It then resolves the active CShaderEffect from m_pEffect (+0x70) or m_pOwner->m_pDefaultEffect (+0x04 -> +0xf4). If a non-type-0xe effect is present, it performs two-pass rendering with m_fCullSign set to -1.0f (SetCullPass(0)) and +1.0f (SetCullPass(1)). Otherwise it brackets DrawPrimitives with BeginDraw/EndDraw while toggling cull state g_nCullStateId (falling back to SetLegacyState(0x16, 1/2) when mapped to 0x7fffffff).
 */

extern "C" void Dx9CheckResult(long hr, const char* szFile, int nLine);
extern "C" void SetCullPass(int nPass);
extern "C" void SetLegacyState(int nStateId, int nValue);

struct IDirect3DDevice9 {
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56();
    virtual long __stdcall SetRenderState(unsigned int State, unsigned int Value);
};

struct CDx9Context {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9Context* g_pDx9Context;
extern unsigned int g_aRenderStateCache[256];
extern int g_bWireframeMode;
extern unsigned int g_aFillModes[3];
extern unsigned int g_nCullStateId;
extern float g_fDefaultBias;

static __forceinline void Dx9SetRenderState(unsigned int nState, unsigned int nValue) {
    long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
    Dx9CheckResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

class CShaderManager {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void ApplyMaterialFast(int nParam);
    virtual void ApplyMaterialFull(void* pData, int nParam1, float fBias, int nArg3, int nArg4, int nParam2);

    float m_fCullSign;
};

struct CRenderSystem {
    unsigned char m_pad00[0x440];
    CShaderManager* m_pShaderMgr;
};

extern CRenderSystem* g_pRenderSystem;

class CMaterial {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual bool HasMaterialFlag(unsigned int nFlag);

    unsigned char m_pad04[0x64];
    CRenderSystem* m_pRenderSystem;
    unsigned char m_pad6c[0x0c];
    int m_nData78;
    unsigned char m_pad7c[0x16c];
    int m_nParam1;
    unsigned char m_pad1ec[0x1c];
    int m_nParam2;
};

struct CShaderEffect {
    int m_nType;
};

struct CMeshOwner {
    unsigned char m_pad00[0xf4];
    CShaderEffect* m_pDefaultEffect;
};

class CMeshRenderNode {
public:
    unsigned char m_pad00[0x04];
    CMeshOwner* m_pOwner;
    unsigned char m_pad08[0x30];
    CMaterial* m_pMaterial;
    unsigned char m_pad3c[0x34];
    CShaderEffect* m_pEffect;

    void BeginDraw();
    void DrawPrimitives(void* pRenderPass);
    void EndDraw();
    void RenderTransparent(void* pRenderPass);
};

void CMeshRenderNode::RenderTransparent(void* pRenderPass) {
    if (!m_pMaterial || !m_pMaterial->HasMaterialFlag(0x80000)) {
        return;
    }

    if (m_pMaterial == 0) {
        g_pRenderSystem->m_pShaderMgr->ApplyMaterialFull(&m_pMaterial->m_nData78, m_pMaterial->m_nParam1, g_fDefaultBias, 3, 2, m_pMaterial->m_nParam2);
    } else {
        g_pRenderSystem->m_pShaderMgr->ApplyMaterialFast(m_pMaterial->m_nParam2);
    }

    Dx9SetRenderState(8, g_aFillModes[g_bWireframeMode ? 1 : 2]);

    CShaderEffect* pEffect = m_pEffect;
    if (!pEffect) {
        pEffect = m_pOwner->m_pDefaultEffect;
    }

    if (pEffect != 0 && pEffect->m_nType != 0xe) {
        m_pMaterial->m_pRenderSystem->m_pShaderMgr->m_fCullSign = -1.0f;
        SetCullPass(0);
        BeginDraw();
        DrawPrimitives(pRenderPass);
        m_pMaterial->m_pRenderSystem->m_pShaderMgr->m_fCullSign = 1.0f;
        SetCullPass(1);
        DrawPrimitives(pRenderPass);
        EndDraw();
        return;
    }

    BeginDraw();
    unsigned int nState1 = g_nCullStateId;
    if (nState1 == 0x7fffffff) {
        SetLegacyState(0x16, 1);
    } else {
        Dx9SetRenderState(nState1, 0);
    }
    DrawPrimitives(pRenderPass);
    EndDraw();
    unsigned int nState2 = g_nCullStateId;
    if (nState2 == 0x7fffffff) {
        SetLegacyState(0x16, 2);
    } else {
        Dx9SetRenderState(nState2, 1);
    }
}
