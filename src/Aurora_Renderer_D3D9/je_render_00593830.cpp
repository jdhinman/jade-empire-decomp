// Function: je_render_00593830
// Address:  0x00593830 (478 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:33:08.648Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593830
/*
 * Notes:
 * Dx9_ResetStates initializes and resets all Direct3D 9 render states, texture stage states, and sampler states to their engine defaults, synchronizing the software state-shadowing caches in .\Lti\Dx9_State.cpp.
 * 
 * Parameters and key globals/fields:
 * - No parameters; operates on the global CDx9Context* g_pDx9Context (m_nMinDynamicStage at +0x510, IDirect3DDevice9* m_pDevice at +0x5e8).
 * - g_abRenderStateValid[256], g_anDefaultRenderState[256], g_anCachedRenderState[256]: validity masks, defaults, and cached values for D3DRENDERSTATETYPE 0..255.
 * - g_abStageStateValid[36], g_anDefaultStageState[36], g_anCachedStageState[8][36]: validity masks, defaults, and per-stage caches for 8 texture stages.
 * - g_abSamplerStateValid[16], g_anDefaultSamplerState[16], g_anCachedSamplerState[8][16]: validity masks, defaults, and per-stage caches for 8 samplers.
 * 
 * Algorithm and side effects:
 * 1. Loops i from 0 to 255: for every valid render state, calls IDirect3DDevice9::SetRenderState(i, g_anDefaultRenderState[i]) (vtable +0xe4), checks the HRESULT via Dx9_CheckHR, and updates g_anCachedRenderState[i].
 * 2. Loops nStage from 0 to 7:
 *    a. For each valid texture stage state nType in 0..35, if nStage > m_nMinDynamicStage, calls SetTextureStageState(nStage, nType, default) (vtable +0x10c) and validates the HRESULT; always records the default in g_anCachedStageState[nStage][nType].
 *    b. If nStage > m_nMinDynamicStage: for stage 0, explicitly sets D3DTSS_COLOROP (1) = D3DTOP_MODULATE (4) and D3DTSS_ALPHAOP (4) = D3DTOP_SELECTARG1 (2); for all active stages, binds D3DTSS_TEXCOORDINDEX (11) = nStage; then iterates nSamplerType 0..15 and applies every valid default sampler state via SetSamplerState (vtable +0x114), updating g_anCachedSamplerState[nStage][nSamplerType].
 * 
 * Compiler codegen notes:
 * Uses only two callee-saved registers (esi for outer loop/stage index, edi for inner state/sampler index) with zero stack frame allocation; MSVC 7.1 folds the 2D array stride [8][36] into lea ecx,[esi+esi*8]; lea edx,[edi+ecx*4].
 */

struct IDirect3DDevice9 {
    virtual long __stdcall Pad000(); virtual long __stdcall Pad004(); virtual long __stdcall Pad008(); virtual long __stdcall Pad00C();
    virtual long __stdcall Pad010(); virtual long __stdcall Pad014(); virtual long __stdcall Pad018(); virtual long __stdcall Pad01C();
    virtual long __stdcall Pad020(); virtual long __stdcall Pad024(); virtual long __stdcall Pad028(); virtual long __stdcall Pad02C();
    virtual long __stdcall Pad030(); virtual long __stdcall Pad034(); virtual long __stdcall Pad038(); virtual long __stdcall Pad03C();
    virtual long __stdcall Pad040(); virtual long __stdcall Pad044(); virtual long __stdcall Pad048(); virtual long __stdcall Pad04C();
    virtual long __stdcall Pad050(); virtual long __stdcall Pad054(); virtual long __stdcall Pad058(); virtual long __stdcall Pad05C();
    virtual long __stdcall Pad060(); virtual long __stdcall Pad064(); virtual long __stdcall Pad068(); virtual long __stdcall Pad06C();
    virtual long __stdcall Pad070(); virtual long __stdcall Pad074(); virtual long __stdcall Pad078(); virtual long __stdcall Pad07C();
    virtual long __stdcall Pad080(); virtual long __stdcall Pad084(); virtual long __stdcall Pad088(); virtual long __stdcall Pad08C();
    virtual long __stdcall Pad090(); virtual long __stdcall Pad094(); virtual long __stdcall Pad098(); virtual long __stdcall Pad09C();
    virtual long __stdcall Pad0A0(); virtual long __stdcall Pad0A4(); virtual long __stdcall Pad0A8(); virtual long __stdcall Pad0AC();
    virtual long __stdcall Pad0B0(); virtual long __stdcall Pad0B4(); virtual long __stdcall Pad0B8(); virtual long __stdcall Pad0BC();
    virtual long __stdcall Pad0C0(); virtual long __stdcall Pad0C4(); virtual long __stdcall Pad0C8(); virtual long __stdcall Pad0CC();
    virtual long __stdcall Pad0D0(); virtual long __stdcall Pad0D4(); virtual long __stdcall Pad0D8(); virtual long __stdcall Pad0DC();
    virtual long __stdcall Pad0E0();
    virtual long __stdcall SetRenderState(unsigned int nState, unsigned int nValue);                        // +0xe4
    virtual long __stdcall Pad0E8(); virtual long __stdcall Pad0EC();
    virtual long __stdcall Pad0F0(); virtual long __stdcall Pad0F4(); virtual long __stdcall Pad0F8(); virtual long __stdcall Pad0FC();
    virtual long __stdcall Pad100(); virtual long __stdcall Pad104(); virtual long __stdcall Pad108();
    virtual long __stdcall SetTextureStageState(unsigned int nStage, unsigned int nType, unsigned int nVal);// +0x10c
    virtual long __stdcall Pad110();
    virtual long __stdcall SetSamplerState(unsigned int nSampler, unsigned int nType, unsigned int nVal);   // +0x114
};

struct CDx9Context {
    unsigned char m_pad00[0x510];
    unsigned int m_nMinDynamicStage;
    unsigned char m_pad514[0xd4];
    IDirect3DDevice9* m_pDevice;
};

extern CDx9Context* g_pDx9Context;
extern int g_abRenderStateValid[0x100];
extern unsigned int g_anDefaultRenderState[0x100];
extern unsigned int g_anCachedRenderState[0x100];
extern int g_abStageStateValid[0x24];
extern unsigned int g_anDefaultStageState[0x24];
extern unsigned int g_anCachedStageState[8][0x24];
extern int g_abSamplerStateValid[0x10];
extern unsigned int g_anDefaultSamplerState[0x10];
extern unsigned int g_anCachedSamplerState[8][0x10];

extern "C" {
    void __cdecl Dx9_CheckHR(long hr, const char* szFile, int nLine);
}

void Dx9_ResetStates() {
    for (unsigned int i = 0; i < 0x100; ++i) {
        if (g_abRenderStateValid[i] != 0) {
            long hr = g_pDx9Context->m_pDevice->SetRenderState(i, g_anDefaultRenderState[i]);
            Dx9_CheckHR(hr, ".\\Lti\\Dx9_State.cpp", 0x1b5);
            g_anCachedRenderState[i] = g_anDefaultRenderState[i];
        }
    }

    for (unsigned int nStage = 0; nStage < 8; ++nStage) {
        for (unsigned int nType = 0; nType < 0x24; ++nType) {
            if (g_abStageStateValid[nType] != 0) {
                if (g_pDx9Context->m_nMinDynamicStage < nStage) {
                    long hr = g_pDx9Context->m_pDevice->SetTextureStageState(nStage, nType, g_anDefaultStageState[nType]);
                    Dx9_CheckHR(hr, ".\\Lti\\Dx9_State.cpp", 0x1c5);
                }
                g_anCachedStageState[nStage][nType] = g_anDefaultStageState[nType];
            }
        }

        if (g_pDx9Context->m_nMinDynamicStage < nStage) {
            if (nStage == 0) {
                g_anCachedStageState[0][1] = 4;
                long hr = g_pDx9Context->m_pDevice->SetTextureStageState(nStage, 1, 4);
                Dx9_CheckHR(hr, ".\\Lti\\Dx9_State.cpp", 0x1d3);

                g_anCachedStageState[0][4] = 2;
                hr = g_pDx9Context->m_pDevice->SetTextureStageState(nStage, 4, 2);
                Dx9_CheckHR(hr, ".\\Lti\\Dx9_State.cpp", 0x1d7);
            }

            g_anCachedStageState[nStage][0xb] = nStage;
            long hr = g_pDx9Context->m_pDevice->SetTextureStageState(nStage, 0xb, nStage);
            Dx9_CheckHR(hr, ".\\Lti\\Dx9_State.cpp", 0x1dc);

            for (unsigned int nSamplerType = 0; nSamplerType < 0x10; ++nSamplerType) {
                if (g_abSamplerStateValid[nSamplerType] != 0) {
                    long hr2 = g_pDx9Context->m_pDevice->SetSamplerState(nStage, nSamplerType, g_anDefaultSamplerState[nSamplerType]);
                    Dx9_CheckHR(hr2, ".\\Lti\\Dx9_State.cpp", 0x1e3);
                    g_anCachedSamplerState[nStage][nSamplerType] = g_anDefaultSamplerState[nSamplerType];
                }
            }
        }
    }
}
