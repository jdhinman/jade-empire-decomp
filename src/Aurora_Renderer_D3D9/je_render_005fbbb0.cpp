// Function: je_render_005fbbb0
// Address:  0x005fbbb0 (1708 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T23:24:56.524Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fbbb0
/*
 * Notes:
 * CAuroraRenderMesh::Render (`0x005fbbb0`, 1,708 bytes, `__thiscall`, 1 `bool bSkipPass` parameter) is the master material-pass dispatcher for Aurora D3D9 render meshes.
 * 
 * Execution flow and offsets recovered:
 * - World-space / standalone mesh setup: when `m_pRenderObj` (`+0x38`) is null, queries `IsVisible()` (vtable `+0x8c`), pushes the world matrix (`0x5c8f20`), and calls `ApplyWorldTransform()` (vtable `+0x94`). Resolves geometry via `m_pGeomHandle` (`+0x04`, `0x59d160`), selects `m_pOverrideMat` (`+0x70`) or `pGeom->m_pDefaultMat` (`+0xf4`), prepares geometry (`0x59d350`), and calls `BeginMeshPass()` (vtable `+0xd0`).
 * - Double-sided culling: if `pMat && pMat->m_bDoubleSided` (`+0x21`), disables backface culling through `g_aGlStateMap[2]` (`0x708cdc`) / `Dx9_State.h:111` (`0x6f`) or fallback `SetFallbackCullMode(0x16, 1)` (`0x4a33d0`), restoring it after the switch.
 * - 19-case material switch (`m_nMaterialType` at `+0x00`, defaulting to `1` when `pMat == 0`, skipping immediately if equal to `g_nSkipMaterialType` at `0x79e290`): dispatches to specialized renderers including `RenderEnvironmentMapped` (`case 7`, `0x5f8960`), two-pass bump/decal passes with depth-bias (`D3DRS_SLOPESCALEDEPTHBIAS` `0xc3` at `0x76ec00`, `D3DRS_DEPTHBIAS` `0xaf` at `0x76ec04`) and `D3DRS_ZWRITEENABLE` (`0xe`) toggling (`cases 12, 13`), unlit/default paths (`case 1`, checking `m_nSkipUnlitDraw` at `+0x78`), and lighting-override suppression via `g_nLightingOverride` (`0x769d38`) for `cases 8, 9, 11, 13, 15, 16`.
 * 
 * Modding relevance: Primary hook point to intercept or reroute specific Aurora material types, override double-sided culling, or tune z-fighting depth bias (`g_nSlopeScaleDepthBias` / `g_nDepthBias`) on multi-pass decals.
 */

struct IDirect3DDevice9 {
    virtual long __stdcall V00();
    virtual long __stdcall V01();
    virtual long __stdcall V02();
    virtual long __stdcall V03();
    virtual long __stdcall V04();
    virtual long __stdcall V05();
    virtual long __stdcall V06();
    virtual long __stdcall V07();
    virtual long __stdcall V08();
    virtual long __stdcall V09();
    virtual long __stdcall V10();
    virtual long __stdcall V11();
    virtual long __stdcall V12();
    virtual long __stdcall V13();
    virtual long __stdcall V14();
    virtual long __stdcall V15();
    virtual long __stdcall V16();
    virtual long __stdcall V17();
    virtual long __stdcall V18();
    virtual long __stdcall V19();
    virtual long __stdcall V20();
    virtual long __stdcall V21();
    virtual long __stdcall V22();
    virtual long __stdcall V23();
    virtual long __stdcall V24();
    virtual long __stdcall V25();
    virtual long __stdcall V26();
    virtual long __stdcall V27();
    virtual long __stdcall V28();
    virtual long __stdcall V29();
    virtual long __stdcall V30();
    virtual long __stdcall V31();
    virtual long __stdcall V32();
    virtual long __stdcall V33();
    virtual long __stdcall V34();
    virtual long __stdcall V35();
    virtual long __stdcall V36();
    virtual long __stdcall V37();
    virtual long __stdcall V38();
    virtual long __stdcall V39();
    virtual long __stdcall V40();
    virtual long __stdcall V41();
    virtual long __stdcall V42();
    virtual long __stdcall V43();
    virtual long __stdcall V44();
    virtual long __stdcall V45();
    virtual long __stdcall V46();
    virtual long __stdcall V47();
    virtual long __stdcall V48();
    virtual long __stdcall V49();
    virtual long __stdcall V50();
    virtual long __stdcall V51();
    virtual long __stdcall V52();
    virtual long __stdcall V53();
    virtual long __stdcall V54();
    virtual long __stdcall V55();
    virtual long __stdcall V56();
    virtual long __stdcall SetRenderState(unsigned int State, unsigned int Value); // +0xe4
};

struct CDx9Context {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

struct CAuroraRendererState {
    unsigned char m_pad00[0x4b8];
    int m_nState4B8;
    int m_nState4BC;
};

struct CAuroraMaterial {
    int m_nMaterialType; // +0x00
    unsigned char m_pad04[0x1d];
    unsigned char m_bDoubleSided; // +0x21
};

struct CAuroraMeshGeom {
    unsigned char m_pad00[0xf4];
    CAuroraMaterial* m_pDefaultMat; // +0xf4
    void PrepareGeometry();
};

struct CAuroraMeshGeomHandle {
    CAuroraMeshGeom* ResolveGeom();
};

struct CAuroraRenderMesh {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual bool IsVisible(); // +0x8c (35*4)
    virtual void V36();
    virtual void ApplyWorldTransform(); // +0x94 (37*4)
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void BeginMeshPass(); // +0xd0 (52*4)
    virtual void EndMeshPass(); // +0xd4 (53*4)

    CAuroraMeshGeomHandle* m_pGeomHandle; // +0x04
    unsigned char m_pad08[0x30];
    void* m_pRenderObj; // +0x38
    unsigned char m_pad3c[0x34];
    CAuroraMaterial* m_pOverrideMat; // +0x70
    int m_nField74;
    int m_nSkipUnlitDraw; // +0x78

    void Render(bool bSkipPass);
};

extern CDx9Context* g_pDx9Context;
extern IDirect3DDevice9* g_pD3DDevice;
extern CAuroraRendererState* g_pRendererState;
extern unsigned int g_aGlStateMap[64];
extern unsigned int g_aRenderStateCache[256];
extern int g_nSkipMaterialType;
extern int g_nLightingOverride;
extern unsigned char g_bFallbackBlendState;
extern unsigned int g_nSlopeScaleDepthBias;
extern unsigned int g_nDepthBias;

enum {
    RS_ALPHATEST = 0,
    RS_CULLFACE = 2,
    RS_BLENDSTATE = 8
};

void __cdecl PushWorldMatrix();
void __cdecl PopWorldMatrix();
void __cdecl SetFallbackCullMode(int nState, int nValue);
void __cdecl CheckDxResult(long hr, const char* pszFile, int nLine);
void __cdecl SetColorWriteMask(unsigned int nMask);

void __cdecl RenderPassType16(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassType8(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassType14(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassType15(CAuroraRenderMesh* pMesh);
void __cdecl RenderEnvironmentMapped(CAuroraRenderMesh* pMesh, bool bSpecular);
void __cdecl RenderPassType10(CAuroraRenderMesh* pMesh, bool bFlag);
void __cdecl RenderPassType11(CAuroraRenderMesh* pMesh, bool bFlag);
void __cdecl RenderPassType9(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassType12A(CAuroraRenderMesh* pMesh, int nFlag);
void __cdecl RenderPassType12B(CAuroraRenderMesh* pMesh, int nFlag);
void __cdecl RenderPassType13A(CAuroraRenderMesh* pMesh, int nFlag);
void __cdecl RenderPassType13B(CAuroraRenderMesh* pMesh, int nFlag);
void __cdecl RenderPassType19(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassType18(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassType17(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassUnlit(CAuroraRenderMesh* pMesh);
void __cdecl RenderPassDefault(CAuroraRenderMesh* pMesh);

static __forceinline void SetD3DState(int nCap, unsigned int nValue) {
    unsigned int nState = g_aGlStateMap[nCap];
    if (nState != 0x7fffffff) {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nValue;
    }
}

static __forceinline void SetD3DStateDirect(unsigned int nState, unsigned int nValue) {
    long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
    CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_aRenderStateCache[nState] = nValue;
}

static __forceinline void SetCullState(unsigned int nEnable) {
    unsigned int nState = g_aGlStateMap[RS_CULLFACE];
    if (nState == 0x7fffffff) {
        SetFallbackCullMode(0x16, nEnable ? 2 : 1);
    } else {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nEnable);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nEnable;
    }
}

static __forceinline void SetBlendState(unsigned int nEnable) {
    unsigned int nState = g_aGlStateMap[RS_BLENDSTATE];
    if (nState == 0x7fffffff) {
        g_bFallbackBlendState = (unsigned char)nEnable;
    } else {
        long hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nEnable);
        CheckDxResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
        g_aRenderStateCache[nState] = nEnable;
    }
}

void CAuroraRenderMesh::Render(bool bSkipPass) {
    if (!m_pRenderObj) {
        if (!IsVisible()) {
            return;
        }
        PushWorldMatrix();
        ApplyWorldTransform();
    }

    CAuroraMeshGeom* pGeom = m_pGeomHandle->ResolveGeom();
    CAuroraMaterial* pMat = m_pOverrideMat ? m_pOverrideMat : pGeom->m_pDefaultMat;
    pGeom->PrepareGeometry();
    BeginMeshPass();

    if (pMat && pMat->m_bDoubleSided) {
        SetCullState(0);
    }

    if (!bSkipPass) {
        int nMatType = 1;
        if (pMat) {
            nMatType = pMat->m_nMaterialType;
        }
        if (nMatType == g_nSkipMaterialType) {
            return;
        }
        switch (nMatType) {
        case 16: {
            int nSaved = g_nLightingOverride;
            g_nLightingOverride = 0;
            RenderPassType16(this);
            g_nLightingOverride = nSaved;
            break;
        }
        case 8: {
            int nSaved = g_nLightingOverride;
            g_nLightingOverride = 0;
            RenderPassType8(this);
            g_nLightingOverride = nSaved;
            break;
        }
        case 14:
            RenderPassType14(this);
            break;
        case 15: {
            int nSaved = g_nLightingOverride;
            g_nLightingOverride = 0;
            RenderPassType15(this);
            g_nLightingOverride = nSaved;
            break;
        }
        case 7:
            RenderEnvironmentMapped(this, false);
            break;
        case 10:
            RenderPassType10(this, false);
            break;
        case 11: {
            int nSaved = g_nLightingOverride;
            g_nLightingOverride = 0;
            RenderPassType11(this, false);
            g_nLightingOverride = nSaved;
            break;
        }
        case 9: {
            int nSaved = g_nLightingOverride;
            g_nLightingOverride = 0;
            RenderPassType9(this);
            g_nLightingOverride = nSaved;
            break;
        }
        case 12:
            SetBlendState(1);
            SetD3DState(RS_ALPHATEST, 0);
            RenderPassType12A(this, 0);
            SetD3DStateDirect(0xe, 0);
            SetColorWriteMask(0);
            g_pD3DDevice->SetRenderState(0xc3, g_nSlopeScaleDepthBias);
            g_pD3DDevice->SetRenderState(0xaf, g_nDepthBias);
            RenderPassType12B(this, 0);
            g_pD3DDevice->SetRenderState(0xc3, 0);
            g_pD3DDevice->SetRenderState(0xaf, 0);
            SetD3DStateDirect(0xe, 1);
            SetColorWriteMask(0xff);
            SetD3DState(RS_ALPHATEST, 1);
            SetBlendState(0);
            break;
        case 13: {
            SetBlendState(1);
            SetD3DState(RS_ALPHATEST, 0);
            int nSaved = g_nLightingOverride;
            g_nLightingOverride = 0;
            RenderPassType13A(this, 0);
            SetD3DStateDirect(0xe, 0);
            SetColorWriteMask(0);
            g_pD3DDevice->SetRenderState(0xc3, g_nSlopeScaleDepthBias);
            g_pD3DDevice->SetRenderState(0xaf, g_nDepthBias);
            RenderPassType13B(this, 0);
            g_pD3DDevice->SetRenderState(0xc3, 0);
            g_pD3DDevice->SetRenderState(0xaf, 0);
            SetD3DStateDirect(0xe, 1);
            SetColorWriteMask(0xff);
            SetD3DState(RS_ALPHATEST, 1);
            SetBlendState(0);
            g_nLightingOverride = nSaved;
            break;
        }
        case 19:
            RenderPassType19(this);
            break;
        case 18:
            RenderPassType18(this);
            break;
        case 17:
            RenderPassType17(this);
            break;
        case 1:
            if (!pMat) {
                if (!m_nSkipUnlitDraw) {
                    RenderPassUnlit(this);
                } else {
                    g_pRendererState->m_nState4B8 = 0;
                    g_pRendererState->m_nState4BC = 0;
                }
            } else {
                RenderPassDefault(this);
            }
            break;
        }
    }

    if (pMat && pMat->m_bDoubleSided) {
        SetCullState(1);
    }

    EndMeshPass();
    if (!m_pRenderObj) {
        PopWorldMatrix();
    }
}
