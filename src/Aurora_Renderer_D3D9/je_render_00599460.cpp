// Function: je_render_00599460
// Address:  0x00599460 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:18:53.896Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599460
/*
 * Notes:
 * Subsystem: Direct3D 9 Renderer / Shader Pass & Texture Stage State (`CDx9ShaderPass`, `Dx9_State.h`).
 * 
 * Role: `CDx9ShaderPass::ApplyPass()` (`__thiscall`, 0 stack parameters) binds a DirectX 9 rendering pass: if `IsNullPass()` is true, it unbinds the active texture stage, sets render state `4` to `0`, and increments `g_nPassCount`; otherwise it binds the pixel shader and state block whenever the shader is null or differs from the currently active shader.
 * 
 * Parameters & Key Struct Offsets & Globals:
 * - `this` (`ecx`, preserved in `esi`): Shader pass instance.
 *   - vtable `+0x34` (slot 13): `bool IsNullPass()`.
 *   - `+0x2c`: `CDx9StateBlock* m_pStateBlock` (virtual `Apply()` at vtable `+0x4`).
 *   - `+0x4c`: `void* m_pShader` (cached in `edi`).
 *   - `+0xb0`: `unsigned char m_bShaderFlag`.
 *   - `+0xc0`: `unsigned char m_bBound` (set to `1` on bind).
 * - Globals: `g_nCurrentTextureStage` (`0x708d00`, sentinel `0x7fffffff`), `g_pDx9Context` (`0x76ea40`, `IDirect3DDevice9* m_pDevice` at `+0x5e8`, COM `SetTexture` at vtable `+0xe4`), `g_apBoundTextures[]` (`0x76ccb8`), `g_nPassCount` (`0x76ec64`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `IsNullPass()`. If true:
 *    - If `g_nCurrentTextureStage != 0x7fffffff`, calls `IDirect3DDevice9::SetTexture(nStage, NULL)`, validates the `HRESULT` via `CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f)` (`0x596e00`), and clears `g_apBoundTextures[nStage] = NULL`.
 *    - Calls `SetDx9RenderState(4, 0)` (`0x5ce9f0`) and increments `g_nPassCount`.
 * 2. Else: if `m_pShader == NULL || m_pShader != GetActivePixelShader()` (`0x5c8f90`), calls `BindPixelShader(m_pShader, m_bShaderFlag)` (`0x598f70`), invokes `m_pStateBlock->Apply()` if non-null, and sets `m_bBound = 1`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` shrink-wraps `push edi` inside the `else` branch and reuses `esi` to hold `g_nCurrentTextureStage` inside the `IsNullPass()` branch because `this` is dead there.
 */

struct IDirect3DDevice9 {
    virtual long __stdcall vfn00();
    virtual long __stdcall vfn04();
    virtual long __stdcall vfn08();
    virtual long __stdcall vfn0c();
    virtual long __stdcall vfn10();
    virtual long __stdcall vfn14();
    virtual long __stdcall vfn18();
    virtual long __stdcall vfn1c();
    virtual long __stdcall vfn20();
    virtual long __stdcall vfn24();
    virtual long __stdcall vfn28();
    virtual long __stdcall vfn2c();
    virtual long __stdcall vfn30();
    virtual long __stdcall vfn34();
    virtual long __stdcall vfn38();
    virtual long __stdcall vfn3c();
    virtual long __stdcall vfn40();
    virtual long __stdcall vfn44();
    virtual long __stdcall vfn48();
    virtual long __stdcall vfn4c();
    virtual long __stdcall vfn50();
    virtual long __stdcall vfn54();
    virtual long __stdcall vfn58();
    virtual long __stdcall vfn5c();
    virtual long __stdcall vfn60();
    virtual long __stdcall vfn64();
    virtual long __stdcall vfn68();
    virtual long __stdcall vfn6c();
    virtual long __stdcall vfn70();
    virtual long __stdcall vfn74();
    virtual long __stdcall vfn78();
    virtual long __stdcall vfn7c();
    virtual long __stdcall vfn80();
    virtual long __stdcall vfn84();
    virtual long __stdcall vfn88();
    virtual long __stdcall vfn8c();
    virtual long __stdcall vfn90();
    virtual long __stdcall vfn94();
    virtual long __stdcall vfn98();
    virtual long __stdcall vfn9c();
    virtual long __stdcall vfna0();
    virtual long __stdcall vfna4();
    virtual long __stdcall vfna8();
    virtual long __stdcall vfnac();
    virtual long __stdcall vfnb0();
    virtual long __stdcall vfnb4();
    virtual long __stdcall vfnb8();
    virtual long __stdcall vfnbc();
    virtual long __stdcall vfnc0();
    virtual long __stdcall vfnc4();
    virtual long __stdcall vfnc8();
    virtual long __stdcall vfncc();
    virtual long __stdcall vfnd0();
    virtual long __stdcall vfnd4();
    virtual long __stdcall vfnd8();
    virtual long __stdcall vfndc();
    virtual long __stdcall vfne0();
    virtual long __stdcall SetTexture(unsigned int nStage, void* pTexture);
};

struct CDx9Context {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9Context* g_pDx9Context;
extern int g_nCurrentTextureStage;
extern void* g_apBoundTextures[16];
extern int g_nPassCount;

extern void CheckDx9Result(long hr, const char* szFile, int nLine);
extern void SetDx9RenderState(int nState, int nValue);
extern void* GetActivePixelShader();
extern void BindPixelShader(void* pShader, unsigned char bFlag);

struct CDx9StateBlock {
    virtual void vfn00();
    virtual void Apply();
};

class CDx9ShaderPass {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual bool IsNullPass();

    unsigned char m_pad04[0x28];
    CDx9StateBlock* m_pStateBlock;
    unsigned char m_pad30[0x1c];
    void* m_pShader;
    unsigned char m_pad50[0x60];
    unsigned char m_bShaderFlag;
    unsigned char m_padB1[0xf];
    unsigned char m_bBound;

    void ApplyPass();
};

void CDx9ShaderPass::ApplyPass() {
    if (IsNullPass()) {
        int nStage = g_nCurrentTextureStage;
        if (nStage != 0x7fffffff) {
            long hr = g_pDx9Context->m_pDevice->SetTexture(nStage, 0);
            CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
            g_apBoundTextures[nStage] = 0;
        }
        SetDx9RenderState(4, 0);
        ++g_nPassCount;
    } else {
        void* pShader = m_pShader;
        if (!pShader || pShader != GetActivePixelShader()) {
            BindPixelShader(pShader, m_bShaderFlag);
            if (m_pStateBlock) {
                m_pStateBlock->Apply();
            }
            m_bBound = 1;
        }
    }
}
