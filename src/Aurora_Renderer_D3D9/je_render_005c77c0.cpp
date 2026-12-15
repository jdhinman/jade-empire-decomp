// Function: je_render_005c77c0
// Address:  0x005c77c0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:18:02.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c77c0
/*
 * Notes:
 * Subsystem & Role:
 * Direct3D 9 sampler-state wrapper in Aurora_Renderer_D3D9.cpp (`SetDx9SamplerState`, corresponding to the LTI Direct3D 9 state helper at `..\commoninclude\Lti\Dx9_State.h` line 139). Applies a sampler state value directly to the active `IDirect3DDevice9`, validates the returned `HRESULT`, and mirrors the new value into the renderer's global 2D sampler-state shadow cache.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses `__cdecl` with 3 32-bit stack arguments (caller cleans 12 bytes) and `void` return (`ret`):
 * - `uint32_t nSampler` (`[esp+0x04]` on entry): D3D9 texture sampler stage index.
 * - `uint32_t nStateType` (`[esp+0x08]` on entry): `D3DSAMPLERSTATETYPE` enum index (0..15).
 * - `uint32_t nValue` (`[esp+0x0C]` on entry): new 32-bit sampler state value.
 * 
 * Key Struct Offsets, Globals & Virtual Dispatch:
 * - Global `g_pDx9RenderContext`: pointer to the active Direct3D 9 render context singleton.
 * - `CDx9RenderContext + 0x5E8`: `IDirect3DDevice9* m_pD3DDevice` — active COM D3D9 device interface.
 * - `IDirect3DDevice9` vtable offset `0x114` (COM slot 69, `__stdcall`): `SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)`.
 * - Global `g_aSamplerStateCache[8][16]`: 2D array of `uint32_t` shadow values indexed as `[nSampler][nStateType]` (row stride 16 DWORDs = 64 bytes).
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Calls `g_pDx9RenderContext->m_pD3DDevice->SetSamplerState(nSampler, nStateType, nValue)`.
 * 2. Passes the `HRESULT`, `"..\commoninclude\Lti\Dx9_State.h"`, and line `139` (`0x8B`) to `CheckDx9Result`.
 * 3. Unconditionally updates `g_aSamplerStateCache[nSampler][nStateType] = nValue` regardless of whether `SetSamplerState` reported an error.
 * No bounds check is performed on `nSampler` or `nStateType`; callers are expected to pass valid D3D9 sampler indices and `D3DSAMPLERSTATETYPE` values (< 16).
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (`/O2`) loads `g_pDx9RenderContext->m_pD3DDevice` and its vtable pointer before pushing `ebx`, `esi`, and `edi` (holding `nStateType`, `nSampler`, and `nValue` across both calls). After `CheckDx9Result`, it computes `((nSampler << 4) + nStateType)` in `esi`, interleaves `add esp, 0xc`, and stores `edi` via scaled SIB addressing `[esi*4 + g_aSamplerStateCache]`.
 */

#include <stddef.h>

class IDirect3DDevice9 {
public:
    virtual long __stdcall VFunc00();
    virtual long __stdcall VFunc01();
    virtual long __stdcall VFunc02();
    virtual long __stdcall VFunc03();
    virtual long __stdcall VFunc04();
    virtual long __stdcall VFunc05();
    virtual long __stdcall VFunc06();
    virtual long __stdcall VFunc07();
    virtual long __stdcall VFunc08();
    virtual long __stdcall VFunc09();
    virtual long __stdcall VFunc10();
    virtual long __stdcall VFunc11();
    virtual long __stdcall VFunc12();
    virtual long __stdcall VFunc13();
    virtual long __stdcall VFunc14();
    virtual long __stdcall VFunc15();
    virtual long __stdcall VFunc16();
    virtual long __stdcall VFunc17();
    virtual long __stdcall VFunc18();
    virtual long __stdcall VFunc19();
    virtual long __stdcall VFunc20();
    virtual long __stdcall VFunc21();
    virtual long __stdcall VFunc22();
    virtual long __stdcall VFunc23();
    virtual long __stdcall VFunc24();
    virtual long __stdcall VFunc25();
    virtual long __stdcall VFunc26();
    virtual long __stdcall VFunc27();
    virtual long __stdcall VFunc28();
    virtual long __stdcall VFunc29();
    virtual long __stdcall VFunc30();
    virtual long __stdcall VFunc31();
    virtual long __stdcall VFunc32();
    virtual long __stdcall VFunc33();
    virtual long __stdcall VFunc34();
    virtual long __stdcall VFunc35();
    virtual long __stdcall VFunc36();
    virtual long __stdcall VFunc37();
    virtual long __stdcall VFunc38();
    virtual long __stdcall VFunc39();
    virtual long __stdcall VFunc40();
    virtual long __stdcall VFunc41();
    virtual long __stdcall VFunc42();
    virtual long __stdcall VFunc43();
    virtual long __stdcall VFunc44();
    virtual long __stdcall VFunc45();
    virtual long __stdcall VFunc46();
    virtual long __stdcall VFunc47();
    virtual long __stdcall VFunc48();
    virtual long __stdcall VFunc49();
    virtual long __stdcall VFunc50();
    virtual long __stdcall VFunc51();
    virtual long __stdcall VFunc52();
    virtual long __stdcall VFunc53();
    virtual long __stdcall VFunc54();
    virtual long __stdcall VFunc55();
    virtual long __stdcall VFunc56();
    virtual long __stdcall VFunc57();
    virtual long __stdcall VFunc58();
    virtual long __stdcall VFunc59();
    virtual long __stdcall VFunc60();
    virtual long __stdcall VFunc61();
    virtual long __stdcall VFunc62();
    virtual long __stdcall VFunc63();
    virtual long __stdcall VFunc64();
    virtual long __stdcall VFunc65();
    virtual long __stdcall VFunc66();
    virtual long __stdcall VFunc67();
    virtual long __stdcall VFunc68();
    virtual long __stdcall SetSamplerState(uint32_t nSampler, uint32_t nStateType, uint32_t nValue);
};

struct CDx9RenderContext {
    unsigned char m_pad00[0x5E8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9RenderContext* g_pDx9RenderContext;
extern uint32_t g_aSamplerStateCache[8][16];
extern bool __cdecl CheckDx9Result(long hr, const char* pFileName, int32_t nLineNumber);

void __cdecl SetDx9SamplerState(uint32_t nSampler, uint32_t nStateType, uint32_t nValue) {
    long hr = g_pDx9RenderContext->m_pD3DDevice->SetSamplerState(nSampler, nStateType, nValue);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 139);
    g_aSamplerStateCache[nSampler][nStateType] = nValue;
}
