// Function: je_render_006404d0
// Address:  0x006404d0 (402 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:29:46.291Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006404d0
/*
 * Notes:
 * SetupOverlayRenderStates (0x006404d0, 402 B) in Aurora_Renderer_D3D9.cpp configures a Direct3D 9 device for 2D/overlay fixed-function rendering (e.g., Bink/HUD/debug quads), optionally backing up the previous render states into static globals.
 * 
 * Parameters & Key State Globals:
 * - pDevice (IDirect3DDevice9*, [esp+4] -> ESI): active D3D9 device interface.
 * - bSaveState (int, [esp+8]): when equal to 1, captures current render states via IDirect3DDevice9::GetRenderState (vtable +0xe8) into static backup variables (0x007ee1f8..0x007ee224) and copies g_dwCurrentCullMode (0x0076cd10) into g_dwSavedCullMode (0x007ee214).
 * - g_pDx9RenderSystem (0x0076ea40) -> m_pDevice (+0x5e8): engine-cached D3D9 device used by the Dx9_State.h wrapper for D3DRS_CULLMODE (0x16).
 * 
 * Algorithm & Side Effects:
 * - If bSaveState == 1, queries and saves 10 D3D9 render states: D3DRS_ALPHABLENDENABLE (0x1b), D3DRS_SRCBLEND (0x13), D3DRS_DESTBLEND (0x14), D3DRS_ALPHATESTENABLE (0x0f), D3DRS_ALPHAREF (0x18), D3DRS_ALPHAFUNC (0x19), D3DRS_FILLMODE (0x08), cached cull mode, D3DRS_ZENABLE (0x07), D3DRS_STENCILENABLE (0x34), and D3DRS_LIGHTING (0x89).
 * - Unconditionally binds NULL pixel shader (SetPixelShader(0), vtable +0x1ac) and FVF 0x144 (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1 via SetFVF, vtable +0x164).
 * - Applies standard alpha-blended overlay states: alpha blend on (SRCALPHA=5 / INVSRCALPHA=6), alpha test on (ref=8, GREATER=7), solid fill (3), D3DCULL_NONE (1) via Dx9_State.h wrapper (line 0x6f error check via 0x596e00 + cache update to g_dwCurrentCullMode = 1), and disables Z-buffer, stencil, and lighting.
 * 
 * Compiler Codegen & Modding Notes:
 * - Declaring IDirect3DDevice9 COM methods as virtual long __stdcall matches MSVC 7.1's exact vtable dispatch register cycling (eax/ecx/edx) across all 24 calls and 129 instructions.
 * - Modders writing custom D3D9 overlays or post-processing passes can hook or mirror this state block (and its companion restore function) to avoid state-cache desync on g_dwCurrentCullMode.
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
    virtual long __stdcall GetRenderState(unsigned long State, unsigned long* pValue) = 0;
    virtual void Pad3b() = 0; virtual void Pad3c() = 0; virtual void Pad3d() = 0; virtual void Pad3e() = 0;
    virtual void Pad3f() = 0; virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0;
    virtual void Pad43() = 0; virtual void Pad44() = 0; virtual void Pad45() = 0; virtual void Pad46() = 0;
    virtual void Pad47() = 0; virtual void Pad48() = 0; virtual void Pad49() = 0; virtual void Pad4a() = 0;
    virtual void Pad4b() = 0; virtual void Pad4c() = 0; virtual void Pad4d() = 0; virtual void Pad4e() = 0;
    virtual void Pad4f() = 0; virtual void Pad50() = 0; virtual void Pad51() = 0; virtual void Pad52() = 0;
    virtual void Pad53() = 0; virtual void Pad54() = 0; virtual void Pad55() = 0; virtual void Pad56() = 0;
    virtual void Pad57() = 0; virtual void Pad58() = 0;
    virtual long __stdcall SetFVF(unsigned long FVF) = 0;
    virtual void Pad5a() = 0; virtual void Pad5b() = 0; virtual void Pad5c() = 0; virtual void Pad5d() = 0;
    virtual void Pad5e() = 0; virtual void Pad5f() = 0; virtual void Pad60() = 0; virtual void Pad61() = 0;
    virtual void Pad62() = 0; virtual void Pad63() = 0; virtual void Pad64() = 0; virtual void Pad65() = 0;
    virtual void Pad66() = 0; virtual void Pad67() = 0; virtual void Pad68() = 0; virtual void Pad69() = 0;
    virtual void Pad6a() = 0;
    virtual long __stdcall SetPixelShader(void* pShader) = 0;
};

struct CDx9RenderSystem {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9RenderSystem* g_pDx9RenderSystem;
extern unsigned long g_dwCurrentCullMode;

extern unsigned long g_dwSavedAlphaBlendEnable;
extern unsigned long g_dwSavedSrcBlend;
extern unsigned long g_dwSavedDestBlend;
extern unsigned long g_dwSavedAlphaTestEnable;
extern unsigned long g_dwSavedAlphaRef;
extern unsigned long g_dwSavedAlphaFunc;
extern unsigned long g_dwSavedFillMode;
extern unsigned long g_dwSavedCullMode;
extern unsigned long g_dwSavedZEnable;
extern unsigned long g_dwSavedStencilEnable;
extern unsigned long g_dwSavedLighting;

extern "C" void __cdecl CheckDx9Result(long hr, const char* szFile, int nLine);

void __cdecl SetupOverlayRenderStates(IDirect3DDevice9* pDevice, int bSaveState) {
    if (bSaveState == 1) {
        pDevice->GetRenderState(0x1b, &g_dwSavedAlphaBlendEnable);
        pDevice->GetRenderState(0x13, &g_dwSavedSrcBlend);
        pDevice->GetRenderState(0x14, &g_dwSavedDestBlend);
        pDevice->GetRenderState(0x0f, &g_dwSavedAlphaTestEnable);
        pDevice->GetRenderState(0x18, &g_dwSavedAlphaRef);
        pDevice->GetRenderState(0x19, &g_dwSavedAlphaFunc);
        pDevice->GetRenderState(0x08, &g_dwSavedFillMode);
        g_dwSavedCullMode = g_dwCurrentCullMode;
        pDevice->GetRenderState(0x07, &g_dwSavedZEnable);
        pDevice->GetRenderState(0x34, &g_dwSavedStencilEnable);
        pDevice->GetRenderState(0x89, &g_dwSavedLighting);
    }

    pDevice->SetPixelShader(0);
    pDevice->SetFVF(0x144);
    pDevice->SetRenderState(0x1b, 1);
    pDevice->SetRenderState(0x13, 5);
    pDevice->SetRenderState(0x14, 6);
    pDevice->SetRenderState(0x0f, 1);
    pDevice->SetRenderState(0x18, 8);
    pDevice->SetRenderState(0x19, 7);
    pDevice->SetRenderState(0x08, 3);

    long hr = g_pDx9RenderSystem->m_pDevice->SetRenderState(0x16, 1);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    g_dwCurrentCullMode = 1;

    pDevice->SetRenderState(0x07, 0);
    pDevice->SetRenderState(0x34, 0);
    pDevice->SetRenderState(0x89, 0);
}
