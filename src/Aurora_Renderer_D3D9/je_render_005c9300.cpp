// Function: je_render_005c9300
// Address:  0x005c9300 (1135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:01.863Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9300
/*
 * Notes:
 * Purpose: Aurora_Renderer_D3D9.cpp gamma ramp and inverse color-lookup table updater (sub_005c9300, 1135 bytes, 280 instructions). Accepts three 256-byte input channel ramps (inRed, inGreen, inBlue) and a float gamma exponent. It lazily allocates three 256-byte backup buffers (g_pSavedRed/Green/Blue) via malloc(256), archives the previously active static 256-byte channel arrays (g_aCurrentRed/Green/Blue) into those backup buffers, copies the incoming ramps into g_aCurrent*, clamps and stores the hardware gamma ramp exponent (g_fGammaRampExp, floored at 0.0f when below 0.01f) and software LUT exponent (g_fGammaLutExp, clamped to [0.0f, g_fMaxGamma]), frees any prior inverse LUT buffers (g_pLutRed/Green/Blue) while clearing g_bLutDirty, builds a 1536-byte D3DGAMMARAMP where each 8-bit gamma-mapped entry v = (int)(pow(i / 255.0f, exp) * 255.0f) & 0xff is expanded to 16-bit (v << 8) | v across red/green/blue, copies entry [1] into [0] when g_fGammaRampExp < 0.01f to avoid a discontinuous pow(0, 0) black-level spike, and submits the ramp via g_pD3DDevice->SetGammaRamp(0, 0, &ramp). When g_nLutMode != 0, it builds 256-byte nearest-neighbor inverse LUTs per channel by minimizing squared error (src[j] - target)^2 with early exit on exact match (err == 0), tracks maxErr across all 3x256 entries, and if g_nLutMode != 1 or maxErr <= g_nMaxLutError, allocates and copies the three local LUTs into g_pLutRed/Green/Blue.
 * 
 * Struct offsets and stack layout (local frame 0x924 bytes + /GS cookie at [esp+0x92c]):
 * - IDirect3DDevice9 vtable +0x54 (slot 21, __stdcall): SetGammaRamp(UINT iSwapChain, DWORD Flags, const D3DGAMMARAMP* pRamp).
 * - D3DGAMMARAMP (0x600 bytes at [esp+0x32c]): red[256] (+0x000), green[256] (+0x200), blue[256] (+0x400).
 * - Local 256-byte LUT buffers: localGreen[256] at [esp+0x2c], localBlue[256] at [esp+0x12c], localRed[256] at [esp+0x22c].
 * - Shared double exponent spill slot at [esp+0x24] reused by both loops via local float fExp.
 * 
 * ABI and codegen rationale: Although initial heuristics guessed __thiscall, the function ends with plain ret and reads four stack arguments ([esp+0x934]..[esp+0x940]), proving __cdecl. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), calling pow(float, float) inlines to __CIpow with float * 255.0f (fmul DWORD PTR), casting to signed int32_t with & 0xff triggers the inline x87 truncation sequence (fnstcw / or ah, 0xc / fldcw / fistp DWORD PTR / fldcw) rather than calling __ftol2, assigning (uint16_t)((v << 8) | v) directly to red/green/blue matches xor ecx,ecx / mov ch,al / or ecx,eax and downstream register allocation, and the 255-iteration inner search loop (j = 1..255) automatically unrolls 5x (51 * 5 = 255) identically to the target binary.
 * 
 * Edge cases: Passing gamma < 0.01f clamps both exponents to 0.0f and copies ramp.*[1] to ramp.*[0] so black stays consistent when pow(0.0, 0.0) evaluates to 1.0. If g_nLutMode == 1 and maxErr exceeds g_nMaxLutError, g_pLutRed/Green/Blue remain null after the earlier free() calls.
 */

#include "je_common.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

struct D3DGAMMARAMP {
    uint16_t red[256];
    uint16_t green[256];
    uint16_t blue[256];
};

struct IDirect3DDevice9 {
    virtual void __stdcall vfn_00() = 0;
    virtual void __stdcall vfn_04() = 0;
    virtual void __stdcall vfn_08() = 0;
    virtual void __stdcall vfn_0c() = 0;
    virtual void __stdcall vfn_10() = 0;
    virtual void __stdcall vfn_14() = 0;
    virtual void __stdcall vfn_18() = 0;
    virtual void __stdcall vfn_1c() = 0;
    virtual void __stdcall vfn_20() = 0;
    virtual void __stdcall vfn_24() = 0;
    virtual void __stdcall vfn_28() = 0;
    virtual void __stdcall vfn_2c() = 0;
    virtual void __stdcall vfn_30() = 0;
    virtual void __stdcall vfn_34() = 0;
    virtual void __stdcall vfn_38() = 0;
    virtual void __stdcall vfn_3c() = 0;
    virtual void __stdcall vfn_40() = 0;
    virtual void __stdcall vfn_44() = 0;
    virtual void __stdcall vfn_48() = 0;
    virtual void __stdcall vfn_4c() = 0;
    virtual void __stdcall vfn_50() = 0;
    virtual void __stdcall SetGammaRamp(uint32_t iSwapChain, uint32_t Flags, const D3DGAMMARAMP *pRamp) = 0;
};

extern uint8_t *g_pSavedRed;
extern uint8_t *g_pSavedGreen;
extern uint8_t *g_pSavedBlue;
extern uint8_t g_aCurrentRed[256];
extern uint8_t g_aCurrentGreen[256];
extern uint8_t g_aCurrentBlue[256];
extern uint8_t *g_pLutRed;
extern uint8_t *g_pLutGreen;
extern uint8_t *g_pLutBlue;
extern uint8_t g_bLutDirty;
extern float g_fMaxGamma;
extern float g_fGammaRampExp;
extern float g_fGammaLutExp;
extern IDirect3DDevice9 *g_pD3DDevice;
extern int32_t g_nLutMode;
extern int32_t g_nMaxLutError;

void __cdecl sub_005c9300(uint8_t *inRed, uint8_t *inGreen, uint8_t *inBlue, float gamma) {
    if (g_pSavedRed == 0) {
        g_pSavedRed = (uint8_t *)malloc(256);
    }
    if (g_pSavedGreen == 0) {
        g_pSavedGreen = (uint8_t *)malloc(256);
    }
    if (g_pSavedBlue == 0) {
        g_pSavedBlue = (uint8_t *)malloc(256);
    }

    memcpy(g_pSavedRed, g_aCurrentRed, 256);
    memcpy(g_pSavedGreen, g_aCurrentGreen, 256);
    memcpy(g_pSavedBlue, g_aCurrentBlue, 256);

    memcpy(g_aCurrentRed, inRed, 256);
    memcpy(g_aCurrentGreen, inGreen, 256);
    memcpy(g_aCurrentBlue, inBlue, 256);

    if (0.01f > gamma) {
        g_fGammaRampExp = 0.0f;
    } else {
        g_fGammaRampExp = gamma;
    }

    if (gamma < 0.01f) {
        g_fGammaLutExp = 0.0f;
    } else if (gamma > g_fMaxGamma) {
        g_fGammaLutExp = g_fMaxGamma;
    } else {
        g_fGammaLutExp = gamma;
    }

    free(g_pLutRed);
    free(g_pLutGreen);
    free(g_pLutBlue);
    g_pLutRed = 0;
    g_pLutGreen = 0;
    g_pLutBlue = 0;
    g_bLutDirty = 0;

    D3DGAMMARAMP ramp;
    float fExp = g_fGammaRampExp;
    for (int32_t i = 0; i < 256; i++) {
        int32_t v = (int32_t)(pow((float)i / 255.0f, fExp) * 255.0f) & 0xff;
        ramp.red[i] = (uint16_t)((v << 8) | v);
        ramp.green[i] = (uint16_t)((v << 8) | v);
        ramp.blue[i] = (uint16_t)((v << 8) | v);
    }

    if (g_fGammaRampExp < 0.01f) {
        ramp.red[0] = ramp.red[1];
        ramp.green[0] = ramp.green[1];
        ramp.blue[0] = ramp.blue[1];
    }

    g_pD3DDevice->SetGammaRamp(0, 0, &ramp);

    if (g_nLutMode != 0) {
        uint8_t localRed[256];
        uint8_t localBlue[256];
        uint8_t localGreen[256];
        fExp = g_fGammaLutExp;
        int32_t maxErr = 0;

        for (int32_t ch = 0; ch < 3; ch++) {
            uint8_t *src;
            uint8_t *dst;
            switch (ch) {
                case 0:
                    src = inRed;
                    dst = localRed;
                    break;
                case 1:
                    src = inGreen;
                    dst = localGreen;
                    break;
                default:
                    src = inBlue;
                    dst = localBlue;
                    break;
            }
            for (int32_t i = 0; i < 256; i++) {
                int32_t target = (int32_t)(pow((float)i / 255.0f, fExp) * 255.0f) & 0xff;
                int32_t bestIdx = 0;
                int32_t d0 = (int32_t)src[0] - target;
                int32_t bestErr = d0 * d0;
                for (int32_t j = 1; j < 256; j++) {
                    int32_t d = (int32_t)src[j] - target;
                    int32_t err = d * d;
                    if (err < bestErr) {
                        bestErr = err;
                        bestIdx = j;
                        if (err == 0) {
                            break;
                        }
                    }
                }
                dst[i] = (uint8_t)bestIdx;
                if (maxErr <= bestErr) {
                    maxErr = bestErr;
                }
            }
        }

        if (g_nLutMode != 1 || maxErr <= g_nMaxLutError) {
            g_pLutRed = (uint8_t *)malloc(256);
            g_pLutGreen = (uint8_t *)malloc(256);
            g_pLutBlue = (uint8_t *)malloc(256);
            memcpy(g_pLutRed, localRed, 256);
            memcpy(g_pLutGreen, localGreen, 256);
            memcpy(g_pLutBlue, localBlue, 256);
        }
    }
}
