// Function: je_render_005ca2d0
// Address:  0x005ca2d0 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:59:39.519Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca2d0
/*
 * Notes:
 * Role & Subsystem:
 * UnlockAndBindDynamicVertexBuffer (VA 0x005ca2d0, 65 bytes) is a D3D9 rendering helper in Aurora_Renderer_D3D9.cpp that unlocks the global dynamic vertex buffer and binds it to stream source 0 with a 24-byte vertex stride, verifying the D3D9 HRESULT via the LTI Dx9_State error handler. Its primary caller is 0x0062cb90.
 * 
 * Globals & Struct Layout:
 * - `g_pDynamicVertexBuffer` (0x0076f750): `IDirect3DVertexBuffer9*` COM interface pointer; `Unlock` is at vtable offset +0x30 (slot 12).
 * - `g_pD3D9RenderDevice` (0x0076ea40): renderer singleton pointer whose `IDirect3DDevice9* m_pD3DDevice` sits at byte offset +0x5E8; `SetStreamSource` is at vtable offset +0x190 (slot 100).
 * 
 * Algorithm & Side Effects:
 * - Calls `g_pDynamicVertexBuffer->Unlock()` without checking its return code.
 * - Fetches `m_pD3DDevice` from `g_pD3D9RenderDevice` and invokes `SetStreamSource(0, g_pDynamicVertexBuffer, 0, 0x18)` (stream 0, byte offset 0, 24-byte vertex stride).
 * - Passes the returned `HRESULT` to `CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99)` (VA 0x00596e00, cdecl with `add esp, 0xC`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` reloads `g_pDynamicVertexBuffer` after `Unlock` (since the indirect COM call may alias globals), evaluates `m_pD3DDevice` into EAX and its vtable into ECX, pushes the five `__stdcall` arguments in right-to-left order, and forwards EAX directly to `CheckDx9Result`.
 */

#include "je_common.h"

struct ID3DVertexBuffer9;
struct ID3DDevice9;

struct ID3DVertexBuffer9Vtbl
{
    void* m_pad00[12];
    long (__stdcall *Unlock)(ID3DVertexBuffer9* pSelf);
};

struct ID3DVertexBuffer9
{
    ID3DVertexBuffer9Vtbl* lpVtbl;
};

struct ID3DDevice9Vtbl
{
    void* m_pad00[100];
    long (__stdcall *SetStreamSource)(
        ID3DDevice9* pSelf,
        unsigned int nStreamNumber,
        ID3DVertexBuffer9* pStreamData,
        unsigned int nOffsetInBytes,
        unsigned int nStride);
};

struct ID3DDevice9
{
    ID3DDevice9Vtbl* lpVtbl;
};

struct CD3D9RenderDevice
{
    unsigned char m_pad00[0x5e8];
    ID3DDevice9* m_pD3DDevice;
};

extern ID3DVertexBuffer9* g_pDynamicVertexBuffer;
extern CD3D9RenderDevice* g_pD3D9RenderDevice;
extern "C" void CheckDx9Result(long hr, const char* szFile, int nLine);

void UnlockAndBindDynamicVertexBuffer()
{
    g_pDynamicVertexBuffer->lpVtbl->Unlock(g_pDynamicVertexBuffer);

    ID3DDevice9* pDevice = g_pD3D9RenderDevice->m_pD3DDevice;
    long hr = pDevice->lpVtbl->SetStreamSource(pDevice, 0, g_pDynamicVertexBuffer, 0, 0x18);
    CheckDx9Result(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x99);
}
