// Function: je_render_005f46f0
// Address:  0x005f46f0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:10:41.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f46f0
/*
 * Notes:
 * CAurEffectMaterial::ApplyBlendRenderState (0x005F46F0, 111 bytes, Aurora_Renderer_D3D9.cpp) configures the D3D9 blending and depth-write render states for an Aurora effect material.
 * 
 * Parameters & Layout:
 * - this (CAurEffectMaterial*): material state descriptor holding m_nBlendType at offset +0x54 (int) and m_nBlendSubMode at offset +0x58 (int).
 * - Global g_pRenderContext (0x0076EA40): active DX9 renderer context holding IDirect3DDevice9* m_pD3DDevice at offset +0x5E8.
 * - Global g_bZWriteEnabled (0x0076CCF0): cached boolean mirroring D3DRS_ZWRITEENABLE.
 * 
 * Algorithm & Side Effects:
 * First calls SetBlendModeState(m_nBlendType, m_nBlendSubMode) (0x005C7A80) to configure the base blend factors. Next, if m_nBlendType == 0 and m_nBlendSubMode == 2, it directly calls IDirect3DDevice9::SetRenderState(D3DRS_ZWRITEENABLE (14), 0) via vtable slot +0xE4, validates the HRESULT through CheckDx9HResult (0x00596E00, "..\\commoninclude\\Lti\\Dx9_State.h", line 0x6F), and clears g_bZWriteEnabled to 0. Finally, if m_nBlendType == 2 and m_nBlendSubMode == 3, it calls SetShaderParamFloat(4, 0.35f) (0x005E4F00, 0x3EB33333) to configure the shader blend constant.
 * 
 * Modding & Codegen Notes:
 * Controls transparency Z-write suppression and the 0.35f shader fade parameter for special particle/additive effect materials. Adjusting the 0.35f constant or the (0,2) depth-write guard lets graphics mods tweak translucent VFX sorting and intensity.
 */

#include "je_common.h"

class ID3D9RenderDevice {
public:
    virtual void QueryInterfaceStub() = 0;
    virtual void AddRefStub() = 0;
    virtual void ReleaseStub() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad20() = 0;
    virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void Pad27() = 0; virtual void Pad28() = 0; virtual void Pad29() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0;
    virtual void Pad33() = 0; virtual void Pad34() = 0; virtual void Pad35() = 0;
    virtual void Pad36() = 0; virtual void Pad37() = 0; virtual void Pad38() = 0;
    virtual void Pad39() = 0; virtual void Pad40() = 0; virtual void Pad41() = 0;
    virtual void Pad42() = 0; virtual void Pad43() = 0; virtual void Pad44() = 0;
    virtual void Pad45() = 0; virtual void Pad46() = 0; virtual void Pad47() = 0;
    virtual void Pad48() = 0; virtual void Pad49() = 0; virtual void Pad50() = 0;
    virtual void Pad51() = 0; virtual void Pad52() = 0; virtual void Pad53() = 0;
    virtual void Pad54() = 0; virtual void Pad55() = 0; virtual void Pad56() = 0;
    virtual long __stdcall SetRenderState(unsigned long nState, unsigned long nValue) = 0;
};

struct CDx9RenderContext {
    unsigned char m_pad00[0x5E8];
    ID3D9RenderDevice* m_pD3DDevice;
};

extern CDx9RenderContext* g_pRenderContext;
extern int g_bZWriteEnabled;

void __cdecl SetBlendModeState(int nBlendType, int nSubMode);
void __cdecl CheckDx9HResult(long hr, const char* szFile, int nLine);
void __cdecl SetShaderParamFloat(int nSlot, float fValue);

class CAurEffectMaterial {
public:
    unsigned char m_pad00[0x54];
    int m_nBlendType;
    int m_nBlendSubMode;

    void ApplyBlendRenderState();
};

void CAurEffectMaterial::ApplyBlendRenderState() {
    SetBlendModeState(m_nBlendType, m_nBlendSubMode);
    if (m_nBlendType == 0 && m_nBlendSubMode == 2) {
        long hr = g_pRenderContext->m_pD3DDevice->SetRenderState(14, 0);
        CheckDx9HResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6F);
        g_bZWriteEnabled = 0;
    }
    if (m_nBlendType == 2 && m_nBlendSubMode == 3) {
        SetShaderParamFloat(4, 0.35f);
    }
}
