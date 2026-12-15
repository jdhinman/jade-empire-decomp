// Function: je_render_005c9e80
// Address:  0x005c9e80 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:10:41.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9e80
/*
 * Notes:
 * Subsystem & Role:
 * Direct3D 9 render-state helper in Aurora_Renderer_D3D9.cpp (SetDx9VertexStreamSource, wrapping the LTI Direct3D 9 state layer declared in `..\commoninclude\Lti\Dx9_State.h` line 153). Prepares and binds a BioWare/LTI vertex buffer wrapper to D3D9 stream 0 with the supplied vertex stride and validates the resulting HRESULT.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses `__cdecl` with 4 32-bit stack arguments (caller cleans 16 bytes) and `void` return (`ret`):
 * - `uint32_t nStride` (`[esp+0x04]` on entry): vertex stride in bytes passed to `IDirect3DDevice9::SetStreamSource`.
 * - `uint32_t nVertexCount` (`[esp+0x08]` on entry): unused in the D3D9 stream-binding path.
 * - `void* pVertexBuffer` (`[esp+0x0C]` on entry): engine vertex buffer handle passed to both state-binding and native-buffer extraction helpers.
 * - `uint32_t nFlags` (`[esp+0x10]` on entry): unused 4th parameter (its presence in the 16-byte caller parameter block also prevents sibling tail-call elimination into the 12-byte `CheckDx9Result`).
 * 
 * Key Struct Offsets & Virtual Dispatch:
 * - Global `g_pDx9RenderContext`: pointer to the active Direct3D 9 render context singleton.
 * - `CDx9RenderContext + 0x5E8`: `IDirect3DDevice9* m_pD3DDevice` — active COM D3D9 device interface.
 * - `IDirect3DDevice9` vtable offset `0x190` (COM slot 100, `__stdcall`): `SetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride)`, invoked with `StreamNumber = 0`, `pStreamData = GetNativeVertexBuffer(pVertexBuffer)`, `OffsetInBytes = 0`, and `Stride = nStride`.
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Calls `BindVertexBufferState(pVertexBuffer)` to update LTI internal vertex-buffer tracking state.
 * 2. Calls `GetNativeVertexBuffer(pVertexBuffer)` to unwrap the underlying `IDirect3DVertexBuffer9*`.
 * 3. Dispatches `g_pDx9RenderContext->m_pD3DDevice->SetStreamSource(0, pNativeBuffer, 0, nStride)` via COM vtable offset `0x190`.
 * 4. Passes the returned `HRESULT`, source path `"..\commoninclude\Lti\Dx9_State.h"`, and line number `153` (`0x99`) to `CheckDx9Result`, which logs formatted DX9 diagnostics on failure.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (`/O2`) preserves `esi` to hold `pVertexBuffer` across the first two `__cdecl` calls, defers stack cleanup for both calls into a single `add esp, 0x8` interleaved after loading `nStride`, `g_pDx9RenderContext->m_pD3DDevice`, and its vtable pointer, and emits a direct `call` + `add esp, 0xc` for `CheckDx9Result` rather than a sibling `jmp` because the 4-argument caller frame differs from the 3-argument callee frame.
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
    virtual long __stdcall VFunc69();
    virtual long __stdcall VFunc70();
    virtual long __stdcall VFunc71();
    virtual long __stdcall VFunc72();
    virtual long __stdcall VFunc73();
    virtual long __stdcall VFunc74();
    virtual long __stdcall VFunc75();
    virtual long __stdcall VFunc76();
    virtual long __stdcall VFunc77();
    virtual long __stdcall VFunc78();
    virtual long __stdcall VFunc79();
    virtual long __stdcall VFunc80();
    virtual long __stdcall VFunc81();
    virtual long __stdcall VFunc82();
    virtual long __stdcall VFunc83();
    virtual long __stdcall VFunc84();
    virtual long __stdcall VFunc85();
    virtual long __stdcall VFunc86();
    virtual long __stdcall VFunc87();
    virtual long __stdcall VFunc88();
    virtual long __stdcall VFunc89();
    virtual long __stdcall VFunc90();
    virtual long __stdcall VFunc91();
    virtual long __stdcall VFunc92();
    virtual long __stdcall VFunc93();
    virtual long __stdcall VFunc94();
    virtual long __stdcall VFunc95();
    virtual long __stdcall VFunc96();
    virtual long __stdcall VFunc97();
    virtual long __stdcall VFunc98();
    virtual long __stdcall VFunc99();
    virtual long __stdcall SetStreamSource(uint32_t nStreamNumber, void* pStreamData, uint32_t nOffsetInBytes, uint32_t nStride);
};

struct CDx9RenderContext {
    unsigned char m_pad00[0x5E8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CDx9RenderContext* g_pDx9RenderContext;

extern void __cdecl BindVertexBufferState(void* pVertexBuffer);
extern void* __cdecl GetNativeVertexBuffer(void* pVertexBuffer);
extern bool __cdecl CheckDx9Result(long hr, const char* pFileName, int32_t nLineNumber);

void __cdecl SetDx9VertexStreamSource(uint32_t nStride, uint32_t nVertexCount, void* pVertexBuffer, uint32_t nFlags) {
    BindVertexBufferState(pVertexBuffer);
    void* pNativeBuffer = GetNativeVertexBuffer(pVertexBuffer);
    long hr = g_pDx9RenderContext->m_pD3DDevice->SetStreamSource(0, pNativeBuffer, 0, nStride);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 153);
}
