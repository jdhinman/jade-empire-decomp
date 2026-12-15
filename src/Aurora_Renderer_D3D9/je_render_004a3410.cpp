// Function: je_render_004a3410
// Address:  0x004a3410 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:21:23.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004a3410
/*
 * Notes:
 * Direct3D 9 render-state setter Dx9SetDepthFunc in Aurora_Renderer_D3D9.cpp (inlined from `../commoninclude\Lti\Dx9_State.h` line 111 / `0x6f`, called by `0x004a3a40`) that maps an engine depth-comparison enum to a D3D9 `D3DCMPFUNC` value, applies `D3DRS_ZFUNC` on the active `IDirect3DDevice9`, verifies the HRESULT, and updates the cached depth-function global.
 * 
 * Parameters & Key Offsets:
 * - `nCmpFunc` (`int`, `__cdecl` stack arg `[esp+4]`): engine comparison function enum index into `g_aD3DCmpFuncTable` (`0x00708d68`).
 * - `g_pDx9Renderer` (`0x0076ea40`): global D3D9 renderer context; `+0x5e8` holds `IDirect3DDevice9* m_pD3DDevice`.
 * - `IDirect3DDevice9::SetRenderState` (COM vtable slot 57 / `+0xe4`, `__stdcall`): invoked with state `23` (`0x17` = `D3DRS_ZFUNC`) and the mapped `D3DCMPFUNC`.
 * - `g_nCachedDepthFunc` (`0x0076cd14`): cached shadow copy of the active `D3DRS_ZFUNC` value.
 * 
 * Algorithm & Side Effects:
 * 1. Translates `nCmpFunc` via `g_aD3DCmpFuncTable[nCmpFunc]` into `ESI`.
 * 2. Calls `g_pDx9Renderer->m_pD3DDevice->SetRenderState(23, nD3DFunc)`.
 * 3. Passes the returned `HRESULT` to `Dx9CheckHResult(hr, "../commoninclude\\Lti\\Dx9_State.h", 111)` (`0x00596e00`).
 * 4. Stores `nD3DFunc` into `g_nCachedDepthFunc` to keep the state cache synchronized.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` caches the mapped `D3DCMPFUNC` in callee-saved `ESI` across both the COM `__stdcall` virtual call and the `__cdecl` `Dx9CheckHResult` call, then writes `ESI` directly to `g_nCachedDepthFunc`.
 */

#include "je_common.h"

struct ID3D9Device {
    virtual long __stdcall DummyVFunc00();
    virtual long __stdcall DummyVFunc01();
    virtual long __stdcall DummyVFunc02();
    virtual long __stdcall DummyVFunc03();
    virtual long __stdcall DummyVFunc04();
    virtual long __stdcall DummyVFunc05();
    virtual long __stdcall DummyVFunc06();
    virtual long __stdcall DummyVFunc07();
    virtual long __stdcall DummyVFunc08();
    virtual long __stdcall DummyVFunc09();
    virtual long __stdcall DummyVFunc10();
    virtual long __stdcall DummyVFunc11();
    virtual long __stdcall DummyVFunc12();
    virtual long __stdcall DummyVFunc13();
    virtual long __stdcall DummyVFunc14();
    virtual long __stdcall DummyVFunc15();
    virtual long __stdcall DummyVFunc16();
    virtual long __stdcall DummyVFunc17();
    virtual long __stdcall DummyVFunc18();
    virtual long __stdcall DummyVFunc19();
    virtual long __stdcall DummyVFunc20();
    virtual long __stdcall DummyVFunc21();
    virtual long __stdcall DummyVFunc22();
    virtual long __stdcall DummyVFunc23();
    virtual long __stdcall DummyVFunc24();
    virtual long __stdcall DummyVFunc25();
    virtual long __stdcall DummyVFunc26();
    virtual long __stdcall DummyVFunc27();
    virtual long __stdcall DummyVFunc28();
    virtual long __stdcall DummyVFunc29();
    virtual long __stdcall DummyVFunc30();
    virtual long __stdcall DummyVFunc31();
    virtual long __stdcall DummyVFunc32();
    virtual long __stdcall DummyVFunc33();
    virtual long __stdcall DummyVFunc34();
    virtual long __stdcall DummyVFunc35();
    virtual long __stdcall DummyVFunc36();
    virtual long __stdcall DummyVFunc37();
    virtual long __stdcall DummyVFunc38();
    virtual long __stdcall DummyVFunc39();
    virtual long __stdcall DummyVFunc40();
    virtual long __stdcall DummyVFunc41();
    virtual long __stdcall DummyVFunc42();
    virtual long __stdcall DummyVFunc43();
    virtual long __stdcall DummyVFunc44();
    virtual long __stdcall DummyVFunc45();
    virtual long __stdcall DummyVFunc46();
    virtual long __stdcall DummyVFunc47();
    virtual long __stdcall DummyVFunc48();
    virtual long __stdcall DummyVFunc49();
    virtual long __stdcall DummyVFunc50();
    virtual long __stdcall DummyVFunc51();
    virtual long __stdcall DummyVFunc52();
    virtual long __stdcall DummyVFunc53();
    virtual long __stdcall DummyVFunc54();
    virtual long __stdcall DummyVFunc55();
    virtual long __stdcall DummyVFunc56();
    virtual long __stdcall SetRenderState(uint32_t nState, uint32_t nValue);
};

struct CDx9RendererContext {
    unsigned char m_pad000[0x5e8];
    ID3D9Device* m_pD3DDevice;
};

extern CDx9RendererContext* g_pDx9Renderer;
extern const uint32_t g_aD3DCmpFuncTable[];
extern uint32_t g_nCachedDepthFunc;

extern "C" void Dx9CheckHResult(long hr, const char* sFile, int nLine);

void Dx9SetDepthFunc(int nCmpFunc) {
    uint32_t nD3DFunc = g_aD3DCmpFuncTable[nCmpFunc];
    long hr = g_pDx9Renderer->m_pD3DDevice->SetRenderState(23, nD3DFunc);
    Dx9CheckHResult(hr, "../commoninclude\\Lti\\Dx9_State.h", 111);
    g_nCachedDepthFunc = nD3DFunc;
}
