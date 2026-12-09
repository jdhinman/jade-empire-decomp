// Function: je_render_005e7400
// Address:  0x005e7400 (970 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:01:22.302Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7400
/*
 * Notes:
 * CWaterMeshRenderer::RenderPass configures Direct3D 9 render states, uploads the active camera's transposed world-to-camera matrix to vertex shader constants c89-c92, draws the mesh geometry, and restores post-pass states.
 * 
 * Key offsets: m_pTexture (+0x28), embedded CSubTransform m_transform (+0x84, virtual +0x9C ComputeTransform), m_vOrigin (+0x478), m_fWaterParam (+0x4B0), and virtual DrawGeometry (+0x170). Globals include g_pDx9Renderer (device +0x5E8), g_pD3DDevice, g_pActiveCamera (m_vPosition +0x7C, m_qRot +0x88), and g_aRenderStateCache[256].
 * 
 * Algorithm:
 * 1. Writes m_fWaterParam to g_fGlobalWaterParam, calls m_transform.ComputeTransform(m_vOrigin), begins the render pass, and binds m_pTexture on stage 0.
 * 2. Applies mapped DX9 render states (ZEnable, ZFunc=0x17, AlphaTest, Lighting, Cull with fallback 0x16/2 when sentinel 0x7FFFFFFF) via Dx9_State.h macro expansion (SetRenderState +0xE4, CheckDx9Result line 0x6F, g_aRenderStateCache write), plus stage/blend calls.
 * 3. Converts g_pActiveCamera->m_qRot to a 3x3 matrix and uploads transposed rows plus m_vPosition into VS constants 0x5C, 0x5B, 0x5A and {0,0,0,1} into 0x59 via SetVertexShaderConstantF (+0x178).
 * 4. Applies shader state, calls DrawGeometry(), restores AlphaBlend, render mode, Fog, clip plane {0,0,0}/1.0f, and ZWriteEnable (0x0E).
 * 
 * Codegen: Expanding Dx9_State.h updates as do-while macros with local temporaries loads mapped state IDs directly into edi/esi, and block-scoping coalesces vNormal with vCamPos into the exact 0x44-byte frame.
 */

#include "je_common.h"

struct IDirect3DDevice9 {
    virtual void VFunc000() = 0;
    virtual void VFunc004() = 0;
    virtual void VFunc008() = 0;
    virtual void VFunc00C() = 0;
    virtual void VFunc010() = 0;
    virtual void VFunc014() = 0;
    virtual void VFunc018() = 0;
    virtual void VFunc01C() = 0;
    virtual void VFunc020() = 0;
    virtual void VFunc024() = 0;
    virtual void VFunc028() = 0;
    virtual void VFunc02C() = 0;
    virtual void VFunc030() = 0;
    virtual void VFunc034() = 0;
    virtual void VFunc038() = 0;
    virtual void VFunc03C() = 0;
    virtual void VFunc040() = 0;
    virtual void VFunc044() = 0;
    virtual void VFunc048() = 0;
    virtual void VFunc04C() = 0;
    virtual void VFunc050() = 0;
    virtual void VFunc054() = 0;
    virtual void VFunc058() = 0;
    virtual void VFunc05C() = 0;
    virtual void VFunc060() = 0;
    virtual void VFunc064() = 0;
    virtual void VFunc068() = 0;
    virtual void VFunc06C() = 0;
    virtual void VFunc070() = 0;
    virtual void VFunc074() = 0;
    virtual void VFunc078() = 0;
    virtual void VFunc07C() = 0;
    virtual void VFunc080() = 0;
    virtual void VFunc084() = 0;
    virtual void VFunc088() = 0;
    virtual void VFunc08C() = 0;
    virtual void VFunc090() = 0;
    virtual void VFunc094() = 0;
    virtual void VFunc098() = 0;
    virtual void VFunc09C() = 0;
    virtual void VFunc0A0() = 0;
    virtual void VFunc0A4() = 0;
    virtual void VFunc0A8() = 0;
    virtual void VFunc0AC() = 0;
    virtual void VFunc0B0() = 0;
    virtual void VFunc0B4() = 0;
    virtual void VFunc0B8() = 0;
    virtual void VFunc0BC() = 0;
    virtual void VFunc0C0() = 0;
    virtual void VFunc0C4() = 0;
    virtual void VFunc0C8() = 0;
    virtual void VFunc0CC() = 0;
    virtual void VFunc0D0() = 0;
    virtual void VFunc0D4() = 0;
    virtual void VFunc0D8() = 0;
    virtual void VFunc0DC() = 0;
    virtual void VFunc0E0() = 0;
    virtual int __stdcall SetRenderState(uint32_t dwState, uint32_t dwValue) = 0; // +0xE4
    virtual void VFunc0E8() = 0;
    virtual void VFunc0EC() = 0;
    virtual void VFunc0F0() = 0;
    virtual void VFunc0F4() = 0;
    virtual void VFunc0F8() = 0;
    virtual void VFunc0FC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc174() = 0;
    virtual int __stdcall SetVertexShaderConstantF(uint32_t nReg, const float* pData, uint32_t nCount) = 0; // +0x178
};

struct CDx9Renderer {
    uint8_t m_pad00[0x5E8];
    IDirect3DDevice9* m_pDevice; // +0x5E8
};

struct Matrix3 {
    float m[3][3];
};

struct CCameraQuaternion {
    void ToMatrix3(Matrix3* pOut);
};

struct CRenderCamera {
    uint8_t m_pad00[0x7C];
    Vector3 m_vPosition;       // +0x7C
    CCameraQuaternion m_qRot;  // +0x88
};

struct CSubTransform {
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual Vector3 ComputeTransform(Vector3 vPos); // +0x9C
};

extern CDx9Renderer* g_pDx9Renderer;
extern IDirect3DDevice9* g_pD3DDevice;
extern CRenderCamera* g_pActiveCamera;
extern uint32_t g_aRenderStateCache[256];
extern float g_fGlobalWaterParam;
extern uint32_t g_dwStateZEnable;
extern uint32_t g_dwZFuncValue;
extern uint32_t g_dwStateAlphaTest;
extern uint32_t g_dwBlendModeArg;
extern uint32_t g_dwStateLighting;
extern uint32_t g_dwStateCull;
extern uint32_t g_dwStateAlphaBlend;
extern uint32_t g_dwStateFog;

extern "C" {
    void BeginRenderPass();
    void SetTextureStage(int nStage, void* pTexture);
    void CheckDx9Result(int hr, const char* szFile, int nLine);
    void SetStageOptionA(int nVal);
    void SetStageOptionB(int nVal);
    void SetBlendState(int nMode, uint32_t dwArg);
    void SetFallbackState(int nKey, int nVal);
    void PushShaderState(int nFlag);
    void ApplyShaderState();
    void SetRenderModeFlag(int nSlot, int nVal);
    void SetClipPlaneParams(Vector3* pNormal, float* pDist);
}

#define SetD3DRenderState(dwState, dwValue) do { \
    uint32_t _s = (dwState); \
    uint32_t _v = (dwValue); \
    int _hr = g_pDx9Renderer->m_pDevice->SetRenderState(_s, _v); \
    CheckDx9Result(_hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f); \
    g_aRenderStateCache[_s] = _v; \
} while (0)

#define SetMappedRenderState(dwState, dwValue) do { \
    uint32_t _ms = (dwState); \
    if (_ms != 0x7fffffff) { \
        SetD3DRenderState(_ms, dwValue); \
    } \
} while (0)

struct CWaterMeshRenderer {
    virtual void VFunc000() = 0;
    virtual void VFunc004() = 0;
    virtual void VFunc008() = 0;
    virtual void VFunc00C() = 0;
    virtual void VFunc010() = 0;
    virtual void VFunc014() = 0;
    virtual void VFunc018() = 0;
    virtual void VFunc01C() = 0;
    virtual void VFunc020() = 0;
    virtual void VFunc024() = 0;
    virtual void VFunc028() = 0;
    virtual void VFunc02C() = 0;
    virtual void VFunc030() = 0;
    virtual void VFunc034() = 0;
    virtual void VFunc038() = 0;
    virtual void VFunc03C() = 0;
    virtual void VFunc040() = 0;
    virtual void VFunc044() = 0;
    virtual void VFunc048() = 0;
    virtual void VFunc04C() = 0;
    virtual void VFunc050() = 0;
    virtual void VFunc054() = 0;
    virtual void VFunc058() = 0;
    virtual void VFunc05C() = 0;
    virtual void VFunc060() = 0;
    virtual void VFunc064() = 0;
    virtual void VFunc068() = 0;
    virtual void VFunc06C() = 0;
    virtual void VFunc070() = 0;
    virtual void VFunc074() = 0;
    virtual void VFunc078() = 0;
    virtual void VFunc07C() = 0;
    virtual void VFunc080() = 0;
    virtual void VFunc084() = 0;
    virtual void VFunc088() = 0;
    virtual void VFunc08C() = 0;
    virtual void VFunc090() = 0;
    virtual void VFunc094() = 0;
    virtual void VFunc098() = 0;
    virtual void VFunc09C() = 0;
    virtual void VFunc0A0() = 0;
    virtual void VFunc0A4() = 0;
    virtual void VFunc0A8() = 0;
    virtual void VFunc0AC() = 0;
    virtual void VFunc0B0() = 0;
    virtual void VFunc0B4() = 0;
    virtual void VFunc0B8() = 0;
    virtual void VFunc0BC() = 0;
    virtual void VFunc0C0() = 0;
    virtual void VFunc0C4() = 0;
    virtual void VFunc0C8() = 0;
    virtual void VFunc0CC() = 0;
    virtual void VFunc0D0() = 0;
    virtual void VFunc0D4() = 0;
    virtual void VFunc0D8() = 0;
    virtual void VFunc0DC() = 0;
    virtual void VFunc0E0() = 0;
    virtual void VFunc0E4() = 0;
    virtual void VFunc0E8() = 0;
    virtual void VFunc0EC() = 0;
    virtual void VFunc0F0() = 0;
    virtual void VFunc0F4() = 0;
    virtual void VFunc0F8() = 0;
    virtual void VFunc0FC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void DrawGeometry() = 0; // +0x170

    uint8_t m_pad04[0x24];
    void* m_pTexture;          // +0x28
    uint8_t m_pad2C[0x58];
    CSubTransform m_transform; // +0x84 (size 4)
    uint8_t m_pad88[0x3F0];
    Vector3 m_vOrigin;         // +0x478
    uint8_t m_pad484[0x2C];
    float m_fWaterParam;       // +0x4B0

    void RenderPass();
};

void CWaterMeshRenderer::RenderPass() {
    g_fGlobalWaterParam = m_fWaterParam;
    (&m_transform)->ComputeTransform(m_vOrigin);
    BeginRenderPass();
    SetTextureStage(0, m_pTexture);

    SetMappedRenderState(g_dwStateZEnable, 1);
    SetD3DRenderState(0x17, g_dwZFuncValue);
    SetStageOptionA(1);
    SetStageOptionA(0);
    SetStageOptionA(3);
    SetStageOptionB(2);
    SetMappedRenderState(g_dwStateAlphaTest, 1);
    SetBlendState(4, g_dwBlendModeArg);
    SetMappedRenderState(g_dwStateLighting, 1);
    if (g_dwStateCull == 0x7fffffff) {
        SetFallbackState(0x16, 2);
    } else {
        SetD3DRenderState(g_dwStateCull, 1);
    }

    {
        Matrix3 mRot;
        g_pActiveCamera->m_qRot.ToMatrix3(&mRot);
        Vector3 vCamPos = g_pActiveCamera->m_vPosition;

        Vector4 vRow;
        vRow.x = mRot.m[0][0];
        vRow.y = mRot.m[1][0];
        vRow.z = mRot.m[2][0];
        vRow.w = vCamPos.x;
        g_pD3DDevice->SetVertexShaderConstantF(0x5c, &vRow.x, 1);

        vRow.x = mRot.m[0][1];
        vRow.y = mRot.m[1][1];
        vRow.z = mRot.m[2][1];
        vRow.w = vCamPos.y;
        g_pD3DDevice->SetVertexShaderConstantF(0x5b, &vRow.x, 1);

        vRow.x = mRot.m[0][2];
        vRow.y = mRot.m[1][2];
        vRow.z = mRot.m[2][2];
        vRow.w = vCamPos.z;
        g_pD3DDevice->SetVertexShaderConstantF(0x5a, &vRow.x, 1);

        vRow.x = 0.0f;
        vRow.y = 0.0f;
        vRow.z = 0.0f;
        vRow.w = 1.0f;
        g_pD3DDevice->SetVertexShaderConstantF(0x59, &vRow.x, 1);
    }

    PushShaderState(1);
    ApplyShaderState();
    DrawGeometry();

    SetMappedRenderState(g_dwStateAlphaBlend, 1);
    SetRenderModeFlag(0, 1);
    SetMappedRenderState(g_dwStateFog, 0);

    {
        float fDist = 1.0f;
        Vector3 vNormal;
        vNormal.x = 0.0f;
        vNormal.y = 0.0f;
        vNormal.z = 0.0f;
        SetClipPlaneParams(&vNormal, &fDist);
    }

    SetD3DRenderState(0x0E, 1);
}
