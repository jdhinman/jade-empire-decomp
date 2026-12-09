// Function: je_render_005c9cf0
// Address:  0x005c9cf0 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:07:22.838Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9cf0
/*
 * Notes:
 * Converts a 3-float normalized RGB color vector `[0..1]` into a packed 24-bit `0x00RRGGBB` Direct3D color integer and submits it to `IDirect3DDevice9::SetRenderState` via a render-state lookup table.
 * 
 * Subsystem & Role:
 * Part of the Direct3D 9 render-state wrapper subsystem (`SetD3DColorRenderState`). Translates engine render-state indices (such as fog color or texture factor) and floating-point RGB triples into hardware `D3DCOLOR` render-state calls.
 * 
 * Parameters & Globals:
 * - `nStateIndex` (`int`): index into `g_aD3DRenderStateMap[]` (`0x708cd0`) mapping engine state IDs to `D3DRENDERSTATETYPE` constants.
 * - `pfRgbColor` (`const float*`): pointer to three floats `[R, G, B]` scaled by `255.0f`.
 * - Global `g_pD3DDevice` (`0x76f4f8`): `IDirect3DDevice9*` with `SetRenderState` at vtable `+0xe4`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `nPackedColor = 0`.
 * 2. Truncates each channel `(int)(pfRgbColor[i] * 255.0f) & 0xff` in R, G, B order, shifting `nPackedColor` left by 8 bits between channels (`(R << 16) | (G << 8) | B`).
 * 3. Invokes `g_pD3DDevice->SetRenderState(g_aD3DRenderStateMap[nStateIndex], nPackedColor)`.
 * 
 * Edge Cases & Invariants:
 * - No clamping is performed before masking `& 0xff`; callers are expected to pass `[0.0f, 1.0f]` floats.
 * 
 * Compiler Codegen:
 * Using `((int)(f * 255.0f) & 0xff)` rather than `(unsigned char)` causes MSVC 7.1 to emit three inline x87 truncation sequences (`fnstcw/or ah,0xc/fldcw/fistp/fldcw`) and pack R/G into `bh`/`bl` before `shl ebx, 8; or ebx, eax`.
 */

struct ID3DDevice9Stub {
    virtual long __stdcall V00() = 0; virtual long __stdcall V04() = 0; virtual long __stdcall V08() = 0; virtual long __stdcall V0C() = 0;
    virtual long __stdcall V10() = 0; virtual long __stdcall V14() = 0; virtual long __stdcall V18() = 0; virtual long __stdcall V1C() = 0;
    virtual long __stdcall V20() = 0; virtual long __stdcall V24() = 0; virtual long __stdcall V28() = 0; virtual long __stdcall V2C() = 0;
    virtual long __stdcall V30() = 0; virtual long __stdcall V34() = 0; virtual long __stdcall V38() = 0; virtual long __stdcall V3C() = 0;
    virtual long __stdcall V40() = 0; virtual long __stdcall V44() = 0; virtual long __stdcall V48() = 0; virtual long __stdcall V4C() = 0;
    virtual long __stdcall V50() = 0; virtual long __stdcall V54() = 0; virtual long __stdcall V58() = 0; virtual long __stdcall V5C() = 0;
    virtual long __stdcall V60() = 0; virtual long __stdcall V64() = 0; virtual long __stdcall V68() = 0; virtual long __stdcall V6C() = 0;
    virtual long __stdcall V70() = 0; virtual long __stdcall V74() = 0; virtual long __stdcall V78() = 0; virtual long __stdcall V7C() = 0;
    virtual long __stdcall V80() = 0; virtual long __stdcall V84() = 0; virtual long __stdcall V88() = 0; virtual long __stdcall V8C() = 0;
    virtual long __stdcall V90() = 0; virtual long __stdcall V94() = 0; virtual long __stdcall V98() = 0; virtual long __stdcall V9C() = 0;
    virtual long __stdcall VA0() = 0; virtual long __stdcall VA4() = 0; virtual long __stdcall VA8() = 0; virtual long __stdcall VAC() = 0;
    virtual long __stdcall VB0() = 0; virtual long __stdcall VB4() = 0; virtual long __stdcall VB8() = 0; virtual long __stdcall VBC() = 0;
    virtual long __stdcall VC0() = 0; virtual long __stdcall VC4() = 0; virtual long __stdcall VC8() = 0; virtual long __stdcall VCC() = 0;
    virtual long __stdcall VD0() = 0; virtual long __stdcall VD4() = 0; virtual long __stdcall VD8() = 0; virtual long __stdcall VDC() = 0;
    virtual long __stdcall VE0() = 0;
    virtual long __stdcall SetRenderState(unsigned int nState, unsigned int nValue) = 0;
};

extern ID3DDevice9Stub* g_pD3DDevice;
extern unsigned int g_aD3DRenderStateMap[];

void SetD3DColorRenderState(int nStateIndex, const float* pfRgbColor) {
    unsigned int nPackedColor = 0;
    nPackedColor |= ((int)(pfRgbColor[0] * 255.0f) & 0xff);
    nPackedColor <<= 8;
    nPackedColor |= ((int)(pfRgbColor[1] * 255.0f) & 0xff);
    nPackedColor <<= 8;
    nPackedColor |= ((int)(pfRgbColor[2] * 255.0f) & 0xff);
    g_pD3DDevice->SetRenderState(g_aD3DRenderStateMap[nStateIndex], nPackedColor);
}
