// Function: je_render_005fa080
// Address:  0x005fa080 (116 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:14:52.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005fa080
/*
 * Notes:
 * CMaterialPass::BeginPass (0x005fa080, 116 B) in Aurora_Renderer_D3D9.cpp enables D3D9 fog rendering state when the global fog controller is active and then resolves and tail-calls ApplyShader() on the material pass's shader (falling back to its parent owner's default shader).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> EDI): CMaterialPass* (+0x04 CMaterialOwner* m_pOwner -> +0xf4 CShaderProgram* m_pDefaultShader; +0x70 CShaderProgram* m_pShader).
 * - Global fog & D3D9 state: g_pFogController (0x0079e124, +0x420 int m_bFogEnabled); g_nFogRenderStateId (0x00708cd8, D3DRS_FOGENABLE = 0x1c); g_pDx9RenderSystem (0x0076ea40 -> +0x5e8 IDirect3DDevice9*, vtable +0xe4 SetRenderState); g_aRenderStateCache (0x0076ccb8); CheckDx9Result (0x00596e00, Dx9_State.h line 0x6f).
 * - CShaderProgram::ApplyShader (0x005f4760).
 * 
 * Algorithm & Side Effects:
 * - If g_pFogController != NULL and g_pFogController->m_bFogEnabled != 0, loads nState = g_nFogRenderStateId; unless nState == 0x7fffffff, calls SetRenderState(nState, 1) on the D3D9 device, checks the HRESULT via CheckDx9Result, and records g_aRenderStateCache[nState] = 1.
 * - Resolves pShader via GetActiveShader() (m_pShader if non-NULL, otherwise m_pOwner->m_pDefaultShader).
 * - If pShader != NULL, invokes pShader->ApplyShader() via a sibling tail-call (jmp 0x005f4760).
 * 
 * Compiler Codegen & Modding Notes:
 * - Factoring the shader fallback into an inline GetActiveShader() helper keeps the returned pointer in EAX before mov ecx, eax; jmp 0x5f4760, matching all 36 instructions byte-for-byte.
 * - Modders disabling distance fog or overriding default shaders per material pass can patch g_nFogRenderStateId (0x00708cd8) or hook ApplyShader.
 */

class IDirect3DDevice9 {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0a() = 0; virtual void Pad0b() = 0;
    virtual void Pad0c() = 0; virtual void Pad0d() = 0; virtual void Pad0e() = 0; virtual void Pad0f() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1a() = 0; virtual void Pad1b() = 0;
    virtual void Pad1c() = 0; virtual void Pad1d() = 0; virtual void Pad1e() = 0; virtual void Pad1f() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad2a() = 0; virtual void Pad2b() = 0;
    virtual void Pad2c() = 0; virtual void Pad2d() = 0; virtual void Pad2e() = 0; virtual void Pad2f() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0; virtual void Pad33() = 0;
    virtual void Pad34() = 0; virtual void Pad35() = 0; virtual void Pad36() = 0; virtual void Pad37() = 0;
    virtual void Pad38() = 0;
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) = 0;
};

struct CDx9RenderSystem {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

struct CFogController {
    unsigned char m_pad00[0x420];
    int m_bFogEnabled;
};

class CShaderProgram {
public:
    void ApplyShader();
};

struct CMaterialOwner {
    unsigned char m_pad00[0xf4];
    CShaderProgram* m_pDefaultShader;
};

extern CFogController* g_pFogController;
extern int g_nFogRenderStateId;
extern CDx9RenderSystem* g_pDx9RenderSystem;
extern unsigned long g_aRenderStateCache[256];
extern "C" void __cdecl CheckDx9Result(long hr, const char* szFile, int nLine);

class CMaterialPass {
public:
    unsigned char m_pad00[0x4];
    CMaterialOwner* m_pOwner;
    unsigned char m_pad08[0x68];
    CShaderProgram* m_pShader;

    CShaderProgram* GetActiveShader() {
        if (m_pShader != 0) {
            return m_pShader;
        }
        return m_pOwner->m_pDefaultShader;
    }

    void BeginPass();
};

void CMaterialPass::BeginPass() {
    if (g_pFogController != 0 && g_pFogController->m_bFogEnabled != 0) {
        int nState = g_nFogRenderStateId;
        if (nState != 0x7fffffff) {
            long hr = g_pDx9RenderSystem->m_pDevice->SetRenderState((unsigned long)nState, 1);
            CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
            g_aRenderStateCache[nState] = 1;
        }
    }

    CShaderProgram* pShader = GetActiveShader();
    if (pShader != 0) {
        pShader->ApplyShader();
    }
}
