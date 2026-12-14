// Function: je_render_005e5100
// Address:  0x005e5100 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:42:55.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5100
/*
 * Notes:
 * Subsystem: Direct3D 9 Rendering / Lti Stencil State (`SetDx9StencilFunction`).
 * 
 * Role:
 * Configures the Direct3D 9 stencil comparison function, stencil reference value, and stencil read mask in a single batch call. Translates the engine's abstract comparison enum through a static lookup table into a `D3DCMPFUNC` value, applies `D3DRS_STENCILFUNC`, `D3DRS_STENCILREF`, and `D3DRS_STENCILMASK` on the global DX9 device with error checking, and updates the corresponding render-state shadow cache entries.
 * 
 * Parameters & Key Offsets:
 * - `int nCompareFunc` (`[esp+0x4]`): engine comparison enum index into `g_aCompareFuncTable` (`0x708d68`).
 * - `unsigned long nRef` (`[esp+0x8]`): stencil reference value written to `D3DRS_STENCILREF` (`0x39`).
 * - `unsigned long nMask` (`[esp+0xc]`): stencil read bitmask written to `D3DRS_STENCILMASK` (`0x3a`).
 * - Global `g_pDx9Context` (`0x76ea40`): `+0x5e8` holds `IDirect3DDevice9*` (vtable `+0xe4` = `SetRenderState`).
 * - Global `g_aRenderStateCache` (`0x76ccb8`): updated at `0x38` (`0x76cd98`), `0x39` (`0x76cd9c`), and `0x3a` (`0x76cda0`).
 * 
 * Algorithm & Side Effects:
 * 1. Looks up `nD3DFunc = g_aCompareFuncTable[nCompareFunc]` and calls `SetRenderState(0x38, nD3DFunc)`, `CheckDx9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111)`, and caches the value at `0x76cd98`.
 * 2. Repeats for `D3DRS_STENCILREF` (`0x39`, `nRef`, cache `0x76cd9c`) and `D3DRS_STENCILMASK` (`0x3a`, `nMask`, cache `0x76cda0`).
 * 
 * Edge Cases & Codegen:
 * - Straight-line `__cdecl` routine with zero branches; caller must pass a valid `nCompareFunc` index.
 * - MSVC 7.1 `/O2` inlines all three `SetDx9RenderState` calls and reuses `ESI` to carry each state value across `SetRenderState` and `CheckDx9Error` into the shadow-table store.
 */

struct IDirect3DDevice9 {
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13(); virtual void Pad14(); virtual void Pad15();
    virtual void Pad16(); virtual void Pad17(); virtual void Pad18(); virtual void Pad19();
    virtual void Pad20(); virtual void Pad21(); virtual void Pad22(); virtual void Pad23();
    virtual void Pad24(); virtual void Pad25(); virtual void Pad26(); virtual void Pad27();
    virtual void Pad28(); virtual void Pad29(); virtual void Pad30(); virtual void Pad31();
    virtual void Pad32(); virtual void Pad33(); virtual void Pad34(); virtual void Pad35();
    virtual void Pad36(); virtual void Pad37(); virtual void Pad38(); virtual void Pad39();
    virtual void Pad40(); virtual void Pad41(); virtual void Pad42(); virtual void Pad43();
    virtual void Pad44(); virtual void Pad45(); virtual void Pad46(); virtual void Pad47();
    virtual void Pad48(); virtual void Pad49(); virtual void Pad50(); virtual void Pad51();
    virtual void Pad52(); virtual void Pad53(); virtual void Pad54(); virtual void Pad55();
    virtual void Pad56();
    virtual long __stdcall SetRenderState(unsigned long State, unsigned long Value) = 0;
};

struct CDx9RenderContext {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9RenderContext* g_pDx9Context;
extern unsigned long g_aRenderStateCache[256];
extern unsigned long g_aCompareFuncTable[16];

extern void __cdecl CheckDx9Error(long hr, const char* szFile, int nLine);

static inline void SetDx9RenderState(unsigned long nState, unsigned long nValue) {
    long hr = g_pDx9Context->m_pD3DDevice->SetRenderState(nState, nValue);
    CheckDx9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 111);
    g_aRenderStateCache[nState] = nValue;
}

void __cdecl SetDx9StencilFunction(int nCompareFunc, unsigned long nRef, unsigned long nMask) {
    SetDx9RenderState(0x38, g_aCompareFuncTable[nCompareFunc]);
    SetDx9RenderState(0x39, nRef);
    SetDx9RenderState(0x3a, nMask);
}
