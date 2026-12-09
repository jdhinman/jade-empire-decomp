// Function: je_render_005c7a80
// Address:  0x005c7a80 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:08:49.309Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7a80
/*
 * Notes:
 * Free function Dx9_SetBlendModes(int nSrcBlend, int nDstBlend) in the Direct3D 9 render-state wrapper (0x005c7a80, 201 bytes, __cdecl, 0-byte local frame, Dx9_State.h line 0x6f).
 * 
 * Role and Algorithm:
 * Configures source and destination alpha-blending factors on the active IDirect3DDevice9 (g_pDx9Context at 0x0076ea40 -> m_pDevice at offset 0x5E8) with redundant-state filtering.
 * If nSrcBlend matches g_nCachedSrcBlend (0x0075d3c0) and nDstBlend matches g_nCachedDstBlend (0x0075d3c4), returns immediately without touching D3D.
 * Otherwise, updates both cached engine blend enums and executes three checked SetRenderState calls (vtable offset 0xE4 = slot 57), validating each HRESULT via Dx9_CheckResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f) (0x00596e00) and caching the resulting D3D state:
 * 1. D3DRS_ALPHABLENDENABLE (0x1B) = 1 -> g_nCachedAlphaBlendEnable (0x0076cd24).
 * 2. D3DRS_SRCBLEND (0x13) = g_aD3DBlendMap[nSrcBlend] (table at 0x00708d3c) -> g_nCachedD3DSrcBlend (0x0076cd04).
 * 3. D3DRS_DESTBLEND (0x14) = g_aD3DBlendMap[nDstBlend] -> g_nCachedD3DDstBlend (0x0076cd08).
 * 
 * Compiler Codegen Notes:
 * Capturing the SetRenderState HRESULT in a local variable before invoking Dx9_CheckResult inside the __forceinline SetDx9RenderState helper ensures push 0x6f / push file / push eax are emitted after each virtual COM call rather than hoisted before it.
 */

class IDirect3DDevice9 {
public:
    virtual int V00(); virtual int V01(); virtual int V02(); virtual int V03();
    virtual int V04(); virtual int V05(); virtual int V06(); virtual int V07();
    virtual int V08(); virtual int V09(); virtual int V10(); virtual int V11();
    virtual int V12(); virtual int V13(); virtual int V14(); virtual int V15();
    virtual int V16(); virtual int V17(); virtual int V18(); virtual int V19();
    virtual int V20(); virtual int V21(); virtual int V22(); virtual int V23();
    virtual int V24(); virtual int V25(); virtual int V26(); virtual int V27();
    virtual int V28(); virtual int V29(); virtual int V30(); virtual int V31();
    virtual int V32(); virtual int V33(); virtual int V34(); virtual int V35();
    virtual int V36(); virtual int V37(); virtual int V38(); virtual int V39();
    virtual int V40(); virtual int V41(); virtual int V42(); virtual int V43();
    virtual int V44(); virtual int V45(); virtual int V46(); virtual int V47();
    virtual int V48(); virtual int V49(); virtual int V50(); virtual int V51();
    virtual int V52(); virtual int V53(); virtual int V54(); virtual int V55();
    virtual int V56();
    virtual int __stdcall SetRenderState(unsigned int State, unsigned int Value);
};

struct CDx9Context {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9Context* g_pDx9Context;
extern int g_nCachedSrcBlend;
extern int g_nCachedDstBlend;
extern unsigned int g_aD3DBlendMap[];
extern unsigned int g_nCachedAlphaBlendEnable;
extern unsigned int g_nCachedD3DSrcBlend;
extern unsigned int g_nCachedD3DDstBlend;

extern void Dx9_CheckResult(int hr, const char* szFile, int nLine);

static __forceinline void SetDx9RenderState(unsigned int nState, unsigned int nValue, unsigned int* pCache) {
    int hr = g_pDx9Context->m_pDevice->SetRenderState(nState, nValue);
    Dx9_CheckResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f);
    *pCache = nValue;
}

void Dx9_SetBlendModes(int nSrcBlend, int nDstBlend) {
    if (nSrcBlend == g_nCachedSrcBlend && nDstBlend == g_nCachedDstBlend) {
        return;
    }

    g_nCachedSrcBlend = nSrcBlend;
    g_nCachedDstBlend = nDstBlend;

    SetDx9RenderState(0x1b, 1, &g_nCachedAlphaBlendEnable);
    SetDx9RenderState(0x13, g_aD3DBlendMap[nSrcBlend], &g_nCachedD3DSrcBlend);
    SetDx9RenderState(0x14, g_aD3DBlendMap[nDstBlend], &g_nCachedD3DDstBlend);
}
