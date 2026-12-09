// Function: je_render_006323f0
// Address:  0x006323f0 (847 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:25:27.769Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006323f0
/*
 * Notes:
 * CAuroraRenderMesh::BeginShadowVolumePass (VA 0x006323f0, 847 bytes, Aurora_Renderer_D3D9.cpp) configures the Direct3D 9 render state block prior to drawing a shadow or translucent mesh pass in Jade Empire's Aurora renderer.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CAuroraRenderMesh*` containing `m_pMaterial` (+0x04), `m_nGeometryMode` (+0x130), `m_nBlendMode` (+0x138), embedded `CAuroraShaderPass m_shaderPass` (+0x1cc), and `m_pDebugMarker` (+0x208).
 * - `pbOutPrevFog` (`bool*`, stack arg +0x04): output flag set to `false` initially and populated with the prior D3D9 fog enable state when the pass disables fog.
 * - `CAuroraRenderMaterial`: holds `m_pDesc` (+0x08, with `m_bEnableFog` at +0x52), `m_nTwoSided` (+0xec), and `m_nFlags` (+0x1e4, bit 13 = stencil mask pass flag).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `*pbOutPrevFog = false` and computes `bDisableFog = (m_pMaterial->m_pDesc->m_bEnableFog == 0)`. If `g_bDebugMarkersEnabled` is set, pushes `m_pDebugMarker`.
 * 2. Binds `m_shaderPass` and applies its pass blend state, then disables depth writes (`D3DRS_ZWRITEENABLE` = 0) through the LTI D3D9 wrapper (`Dx9_State.h:111`), updating `g_anRenderStateCache`.
 * 3. If `m_nGeometryMode == 0`, in `(2, 6]`, or `m_pMaterial->m_nTwoSided != 0`, switches fill mode to solid (`D3DRS_FILLMODE`) and disables backface culling (falling back to `D3DRS_CULLMODE = D3DCULL_NONE` when the LTI cull-enable state maps to `0x7fffffff`).
 * 4. Dispatches `m_nBlendMode`: mode 0 selects standard blend `(0, 1)`; mode 1 disables alpha blend and enables alpha test; mode 2 selects additive blend `(0, 2)` and forces `bDisableFog = true`.
 * 5. Applies active shader state and configures texture stage color operations for stages 0 and 1.
 * 6. If material bit 13 (`IsStencil()`) is set, disables color writes (`D3DRS_COLORWRITEENABLE` = 0), configures stencil comparison (`func=4, ref=1, mask=1`), stencil ops `(0, 0, 2)`, write mask `1`, enables stencil testing, and sets `g_bStencilMaskActive = 1`.
 * 7. Finally, if `bDisableFog` is true, queries the current D3D9 fog state into `*pbOutPrevFog` (defaulting to `true` when mapped to `0x7fffffff`) and disables fog.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` inlines the LTI table-lookup state helpers so the mapped D3D9 state IDs live directly in `esi` across COM `SetRenderState` calls; the `ShouldDisableCulling` inline bool helper reproduces the short-circuit branches plus trailing `setne al; cmp al, bl`, and the `IsStencil()` inline accessor preserves `shr edx, 0xd; test dl, 1`.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual long __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual void __stdcall Pad03() = 0;
    virtual void __stdcall Pad04() = 0;
    virtual void __stdcall Pad05() = 0;
    virtual void __stdcall Pad06() = 0;
    virtual void __stdcall Pad07() = 0;
    virtual void __stdcall Pad08() = 0;
    virtual void __stdcall Pad09() = 0;
    virtual void __stdcall Pad10() = 0;
    virtual void __stdcall Pad11() = 0;
    virtual void __stdcall Pad12() = 0;
    virtual void __stdcall Pad13() = 0;
    virtual void __stdcall Pad14() = 0;
    virtual void __stdcall Pad15() = 0;
    virtual void __stdcall Pad16() = 0;
    virtual void __stdcall Pad17() = 0;
    virtual void __stdcall Pad18() = 0;
    virtual void __stdcall Pad19() = 0;
    virtual void __stdcall Pad20() = 0;
    virtual void __stdcall Pad21() = 0;
    virtual void __stdcall Pad22() = 0;
    virtual void __stdcall Pad23() = 0;
    virtual void __stdcall Pad24() = 0;
    virtual void __stdcall Pad25() = 0;
    virtual void __stdcall Pad26() = 0;
    virtual void __stdcall Pad27() = 0;
    virtual void __stdcall Pad28() = 0;
    virtual void __stdcall Pad29() = 0;
    virtual void __stdcall Pad30() = 0;
    virtual void __stdcall Pad31() = 0;
    virtual void __stdcall Pad32() = 0;
    virtual void __stdcall Pad33() = 0;
    virtual void __stdcall Pad34() = 0;
    virtual void __stdcall Pad35() = 0;
    virtual void __stdcall Pad36() = 0;
    virtual void __stdcall Pad37() = 0;
    virtual void __stdcall Pad38() = 0;
    virtual void __stdcall Pad39() = 0;
    virtual void __stdcall Pad40() = 0;
    virtual void __stdcall Pad41() = 0;
    virtual void __stdcall Pad42() = 0;
    virtual void __stdcall Pad43() = 0;
    virtual void __stdcall Pad44() = 0;
    virtual void __stdcall Pad45() = 0;
    virtual void __stdcall Pad46() = 0;
    virtual void __stdcall Pad47() = 0;
    virtual void __stdcall Pad48() = 0;
    virtual void __stdcall Pad49() = 0;
    virtual void __stdcall Pad50() = 0;
    virtual void __stdcall Pad51() = 0;
    virtual void __stdcall Pad52() = 0;
    virtual void __stdcall Pad53() = 0;
    virtual void __stdcall Pad54() = 0;
    virtual void __stdcall Pad55() = 0;
    virtual void __stdcall Pad56() = 0;
    virtual long __stdcall SetRenderState(uint32_t state, uint32_t value) = 0;
    virtual long __stdcall GetRenderState(uint32_t state, uint32_t* pValue) = 0;
};

struct CDx9Context {
    uint8_t m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9Context* g_pDx9Context;
extern IDirect3DDevice9* g_pDirect3DDevice;
extern uint32_t g_anRenderStateCache[256];

extern uint32_t g_anLtiRenderStateMap[32];
extern uint32_t g_anLtiFillModeMap[8];

extern uint8_t g_bDebugMarkersEnabled;
extern uint8_t g_bStencilMaskActive;

extern "C" {
    void PushRenderDebugMarker(void* pObject);
    uint8_t CheckDx9Result(long hr, const char* pszFile, int nLine);
    void SetDx9RenderStateExternal(uint32_t state, uint32_t value);
    void SetRenderBlendMode(uint32_t nSrcMode, uint32_t nDstMode);
    void ApplyRenderShaderState();
    void SetTextureStageColorOp(uint32_t nStage, uint32_t nOpType, uint32_t nValue);
    void SetStencilCompareFunc(uint32_t nFunc, uint32_t nRef, uint32_t nMask);
    void SetStencilOperation(uint32_t nFail, uint32_t nZFail, uint32_t nPass);
}

static __forceinline void SetDx9RenderState(uint32_t state, uint32_t value) {
    long hr = g_pDx9Context->m_pDevice->SetRenderState(state, value);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    g_anRenderStateCache[state] = value;
}

static __forceinline void SetLtiRenderState(int eState, uint32_t value) {
    uint32_t state = g_anLtiRenderStateMap[eState];
    if (state != 0x7fffffff) {
        SetDx9RenderState(state, value);
    }
}

static __forceinline void SetLtiFillMode(int eFillMode) {
    uint32_t val = g_anLtiFillModeMap[eFillMode];
    SetDx9RenderState(0x8, val);
}

static __forceinline bool GetLtiRenderStateBool(int eState) {
    uint32_t state = g_anLtiRenderStateMap[eState];
    if (state == 0x7fffffff) {
        return true;
    }
    uint32_t value;
    long hr = g_pDirect3DDevice->GetRenderState(state, &value);
    CheckDx9Result(hr, "c:\\backup\\bioware\\jadepc\\aurora\\aurrenderdx.cpp", 0x23f);
    return value != 0;
}

struct CAuroraMaterialDesc {
    uint8_t m_pad00[0x52];
    uint8_t m_bEnableFog;
};

struct CAuroraRenderMaterial {
    uint8_t m_pad00[0x8];
    CAuroraMaterialDesc* m_pDesc;
    uint8_t m_pad0c[0xe0];
    uint32_t m_nTwoSided;
    uint8_t m_padf0[0xf4];
    uint32_t m_nFlags; inline bool IsStencil() const { return ((m_nFlags >> 13) & 1) != 0; }
};

struct CAuroraShaderPass {
    void BindPass();
    void ApplyPassBlend();
};

class CAuroraRenderMesh {
public:
    uint8_t m_pad00[0x4];
    CAuroraRenderMaterial* m_pMaterial;
    uint8_t m_pad08[0x128];
    int m_nGeometryMode;
    uint8_t m_pad134[0x4];
    int m_nBlendMode;
    uint8_t m_pad13c[0x90];
    CAuroraShaderPass m_shaderPass;
    uint8_t m_pad1cd[0x3b];
    void* m_pDebugMarker;

    inline bool ShouldDisableCulling(CAuroraRenderMaterial* pMat) const {
        if (m_nGeometryMode == 0 || (m_nGeometryMode > 2 && m_nGeometryMode <= 6)) return true;
        return pMat->m_nTwoSided != 0;
    }
    void BeginShadowVolumePass(bool* pbOutPrevFog);
};

void CAuroraRenderMesh::BeginShadowVolumePass(bool* pbOutPrevFog) {
    CAuroraRenderMaterial* pMaterial = m_pMaterial;
    *pbOutPrevFog = false;

    bool bDisableFog = (m_pMaterial->m_pDesc->m_bEnableFog == 0);

    if (g_bDebugMarkersEnabled) {
        PushRenderDebugMarker(m_pDebugMarker);
    }

    m_shaderPass.BindPass();
    m_shaderPass.ApplyPassBlend();

    SetDx9RenderState(0xe, 0);

    if (ShouldDisableCulling(pMaterial)) {
        SetLtiFillMode(2);
        uint32_t nCullState = g_anLtiRenderStateMap[3];
        if (nCullState == 0x7fffffff) {
            SetDx9RenderStateExternal(0x16, 1);
        } else {
            SetDx9RenderState(nCullState, 0);
        }
    }

    int nBlendMode = m_nBlendMode;
    if (nBlendMode == 0) {
        SetRenderBlendMode(0, 1);
    } else if (nBlendMode == 1) {
        SetLtiRenderState(0, 0);
        SetLtiRenderState(1, 1);
    } else if (nBlendMode == 2) {
        SetRenderBlendMode(0, 2);
        bDisableFog = true;
    }

    ApplyRenderShaderState();
    SetTextureStageColorOp(0, 0, 2);
    SetTextureStageColorOp(0, 1, 2);

    if (pMaterial->IsStencil()) {
        SetDx9RenderState(0xa8, 0);
        SetStencilCompareFunc(4, 1, 1);
        SetStencilOperation(0, 0, 2);
        SetDx9RenderState(0x3b, 1);
        SetLtiRenderState(10, 1);
        g_bStencilMaskActive = 1;
    }

    if (bDisableFog) {
        *pbOutPrevFog = (GetLtiRenderStateBool(2) != 0);
        SetLtiRenderState(2, 0);
    }
}
