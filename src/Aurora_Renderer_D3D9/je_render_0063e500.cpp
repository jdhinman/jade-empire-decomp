// Function: je_render_0063e500
// Address:  0x0063e500 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:49:02.446Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e500
/*
 * Notes:
 * CVertexShaderProgram::Bind uploads skinning shader constants to Direct3D 9 and binds the compiled hardware vertex shader when the shader cache misses or shader constants are dirty.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CVertexShaderProgram`, storing `void* m_pShaderHandle` at `+0x10`, `int m_nBoneCount` at `+0x14`, `bool m_bUsesSkinning` at `+0x18`, and `bool m_bCompactBones` at `+0x19`.
 * - Global `g_pSceneEngine` (`0x79e124`) holds `CShaderConstantManager* m_pShaderConstants` at `+0x440` (`float m_fBlendWeight` at `+0x4`).
 * - Global `g_pD3DDevice` (`0x76f4f8`) points to `IDirect3DDevice9` (`SetVertexShaderConstantF` at vtable `+0x178`, slot 94, `__stdcall`).
 * - Globals `g_bEnableShaderCache` (`0x7ee1ec`) and `g_pCurrentVertexShader` (`0x7ee1f0`) implement redundant-bind filtering.
 * 
 * Algorithm & Side Effects:
 * - If `m_bUsesSkinning` is true, constructs a 4-float vector `{ 0, 0, 0, m_fBlendWeight }` and uploads it to vertex shader constant register `0xd` via `SetVertexShaderConstantF(0xd, aConst, 1)`.
 * - If shader caching is disabled, `g_pCurrentVertexShader != this`, or `g_pSceneEngine != 0 && m_pShaderConstants->IsConstantDirty()`, updates `g_pCurrentVertexShader = this`, uploads skinning matrices via `UploadSkinningConstants(m_nBoneCount, m_bCompactBones, 0)` when skinned, and calls `ApplyHardwareVertexShader(m_pShaderHandle)`.
 * 
 * Compiler Codegen:
 * - Assigning `aConst[3]` before zeroing `aConst[0..2]` schedules the three zero stores after `push 0xd` (`49/49`, `sub esp, 0x10`).
 */

#include "je_common.h"

class IDirect3DDevice9 {
public:
    virtual int __stdcall QueryInterface();
    virtual int __stdcall AddRef();
    virtual int __stdcall Release();
    virtual int __stdcall TestCooperativeLevel();
    virtual int __stdcall GetAvailableTextureMem();
    virtual int __stdcall EvictManagedResources();
    virtual int __stdcall GetDirect3D();
    virtual int __stdcall GetDeviceCaps();
    virtual int __stdcall GetDisplayMode();
    virtual int __stdcall GetCreationParameters();
    virtual int __stdcall SetCursorProperties();
    virtual int __stdcall SetCursorPosition();
    virtual int __stdcall ShowCursor();
    virtual int __stdcall CreateAdditionalSwapChain();
    virtual int __stdcall GetSwapChain();
    virtual int __stdcall GetNumberOfSwapChains();
    virtual int __stdcall Reset();
    virtual int __stdcall Present();
    virtual int __stdcall GetBackBuffer();
    virtual int __stdcall GetRasterStatus();
    virtual int __stdcall SetDialogBoxMode();
    virtual int __stdcall SetGammaRamp();
    virtual int __stdcall GetGammaRamp();
    virtual int __stdcall CreateTexture();
    virtual int __stdcall CreateVolumeTexture();
    virtual int __stdcall CreateCubeTexture();
    virtual int __stdcall CreateVertexBuffer();
    virtual int __stdcall CreateIndexBuffer();
    virtual int __stdcall CreateRenderTarget();
    virtual int __stdcall CreateDepthStencilSurface();
    virtual int __stdcall UpdateSurface();
    virtual int __stdcall UpdateTexture();
    virtual int __stdcall GetRenderTargetData();
    virtual int __stdcall GetFrontBufferData();
    virtual int __stdcall StretchRect();
    virtual int __stdcall ColorFill();
    virtual int __stdcall CreateOffscreenPlainSurface();
    virtual int __stdcall SetRenderTarget();
    virtual int __stdcall GetRenderTarget();
    virtual int __stdcall SetDepthStencilSurface();
    virtual int __stdcall GetDepthStencilSurface();
    virtual int __stdcall BeginScene();
    virtual int __stdcall EndScene();
    virtual int __stdcall Clear();
    virtual int __stdcall SetTransform();
    virtual int __stdcall GetTransform();
    virtual int __stdcall MultiplyTransform();
    virtual int __stdcall SetViewport();
    virtual int __stdcall GetViewport();
    virtual int __stdcall SetMaterial();
    virtual int __stdcall GetMaterial();
    virtual int __stdcall SetLight();
    virtual int __stdcall GetLight();
    virtual int __stdcall LightEnable();
    virtual int __stdcall GetLightEnable();
    virtual int __stdcall SetClipPlane();
    virtual int __stdcall GetClipPlane();
    virtual int __stdcall SetRenderState();
    virtual int __stdcall GetRenderState();
    virtual int __stdcall CreateStateBlock();
    virtual int __stdcall BeginStateBlock();
    virtual int __stdcall EndStateBlock();
    virtual int __stdcall SetClipStatus();
    virtual int __stdcall GetClipStatus();
    virtual int __stdcall GetTexture();
    virtual int __stdcall SetTexture();
    virtual int __stdcall GetTextureStageState();
    virtual int __stdcall SetTextureStageState();
    virtual int __stdcall GetSamplerState();
    virtual int __stdcall SetSamplerState();
    virtual int __stdcall ValidateDevice();
    virtual int __stdcall SetPaletteEntries();
    virtual int __stdcall GetPaletteEntries();
    virtual int __stdcall SetCurrentTexturePalette();
    virtual int __stdcall GetCurrentTexturePalette();
    virtual int __stdcall SetScissorRect();
    virtual int __stdcall GetScissorRect();
    virtual int __stdcall SetSoftwareVertexProcessing();
    virtual int __stdcall GetSoftwareVertexProcessing();
    virtual int __stdcall SetNPatchMode();
    virtual int __stdcall GetNPatchMode();
    virtual int __stdcall DrawPrimitive();
    virtual int __stdcall DrawIndexedPrimitive();
    virtual int __stdcall DrawPrimitiveUP();
    virtual int __stdcall DrawIndexedPrimitiveUP();
    virtual int __stdcall ProcessVertices();
    virtual int __stdcall CreateVertexDeclaration();
    virtual int __stdcall SetVertexDeclaration();
    virtual int __stdcall GetVertexDeclaration();
    virtual int __stdcall SetFVF();
    virtual int __stdcall GetFVF();
    virtual int __stdcall CreateVertexShader();
    virtual int __stdcall SetVertexShader();
    virtual int __stdcall GetVertexShader();
    virtual int __stdcall SetVertexShaderConstantF(unsigned int nStartRegister, const float* pConstantData, unsigned int nVector4fCount);
};

class CShaderConstantManager {
public:
    bool IsConstantDirty();
    void UploadSkinningConstants(int nBoneCount, bool bCompact, int nOffset);

    unsigned char m_pad[4];
    float m_fBlendWeight;
};

class CSceneRenderEngine {
public:
    unsigned char m_pad[0x440];
    CShaderConstantManager* m_pShaderConstants;
};

class CVertexShaderProgram;

extern CSceneRenderEngine* g_pSceneEngine;
extern IDirect3DDevice9* g_pD3DDevice;
extern bool g_bEnableShaderCache;
extern CVertexShaderProgram* g_pCurrentVertexShader;

extern "C" void ApplyHardwareVertexShader(void* pShaderHandle);

class CVertexShaderProgram {
public:
    void Bind();

    unsigned char m_pad[0x10];
    void* m_pShaderHandle;
    int m_nBoneCount;
    bool m_bUsesSkinning;
    bool m_bCompactBones;
};

void CVertexShaderProgram::Bind() {
    if (m_bUsesSkinning) {
        float aConst[4];
        aConst[3] = g_pSceneEngine->m_pShaderConstants->m_fBlendWeight;
        aConst[0] = 0.0f;
        aConst[1] = 0.0f;
        aConst[2] = 0.0f;
        g_pD3DDevice->SetVertexShaderConstantF(0xd, aConst, 1);
    }

    if (!g_bEnableShaderCache || g_pCurrentVertexShader != this ||
        (g_pSceneEngine != 0 && g_pSceneEngine->m_pShaderConstants->IsConstantDirty())) {
        g_pCurrentVertexShader = this;
        if (m_bUsesSkinning) {
            g_pSceneEngine->m_pShaderConstants->UploadSkinningConstants(m_nBoneCount, m_bCompactBones, 0);
        }
        ApplyHardwareVertexShader(m_pShaderHandle);
    }
}
