// Function: je_render_005c87f0
// Address:  0x005c87f0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:09:10.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c87f0
/*
 * Notes:
 * Role & Subsystem:
 * Dx9StateSetStreamSource is a Direct3D 9 render-state wrapper defined in the Lti graphics abstraction layer (..\commoninclude\Lti\Dx9_State.h, line 153) within Aurora_Renderer_D3D9.cpp. It binds a vertex buffer stream onto the active IDirect3DDevice9 interface and checks the returned HRESULT.
 * 
 * Parameters & Layout:
 * - __cdecl free function taking 7 32-bit stack arguments (caller-cleaned):
 *   - nStride ([esp+0x04]): vertex stride in bytes passed as Stride to SetStreamSource.
 *   - nReserved1 ([esp+0x08]), nReserved2 ([esp+0x10]), nReserved3 ([esp+0x14]): unused interface arguments from the cross-platform stream descriptor signature.
 *   - nBufferHandle ([esp+0x0C]): internal vertex buffer handle resolved via Dx9LookupVertexBuffer.
 *   - nOffsetInBytes ([esp+0x18]): byte offset into the vertex buffer passed as OffsetInBytes.
 *   - nStreamNumber ([esp+0x1C]): stream index passed as StreamNumber.
 * - g_pDx9Renderer (global pointer): holds IDirect3DDevice9* m_pD3DDevice at offset +0x5E8.
 * - IDirect3DDevice9::SetStreamSource: COM __stdcall vtable slot 100 (offset +0x190).
 * 
 * Algorithm & Side Effects:
 * 1. Translates nBufferHandle to an IDirect3DVertexBuffer9* via Dx9LookupVertexBuffer(nBufferHandle).
 * 2. Loads g_pDx9Renderer->m_pD3DDevice and invokes IDirect3DDevice9::SetStreamSource(nStreamNumber, pStreamData, nOffsetInBytes, nStride).
 * 3. Passes the resulting HRESULT, source path "..\commoninclude\Lti\Dx9_State.h", and line number 153 (0x99) to Dx9CheckHResult for error reporting/logging.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 schedules loading nStride into ESI and resolving g_pDx9Renderer->m_pD3DDevice + vtable before cleaning up the 4-byte cdecl argument of Dx9LookupVertexBuffer, then pushes all five COM arguments (Stride, OffsetInBytes, pStreamData, StreamNumber, this) directly into the indirect call at [edx+0x190].
 */

#include "je_common.h"

struct IDirect3DVertexBuffer9;

struct IDirect3DDevice9Vtbl {
    void* m_pad000[100];
    long (__stdcall *SetStreamSource)(
        struct IDirect3DDevice9* pThis,
        uint32_t StreamNumber,
        IDirect3DVertexBuffer9* pStreamData,
        uint32_t OffsetInBytes,
        uint32_t Stride);
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

struct CLtiDx9Renderer {
    unsigned char m_pad000[0x5e8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CLtiDx9Renderer* g_pDx9Renderer;
extern IDirect3DVertexBuffer9* __cdecl Dx9LookupVertexBuffer(uint32_t nBufferHandle);
extern void __cdecl Dx9CheckHResult(long hr, const char* pszFile, int nLine);

void __cdecl Dx9StateSetStreamSource(
    uint32_t nStride,
    uint32_t nReserved1,
    uint32_t nBufferHandle,
    uint32_t nReserved2,
    uint32_t nReserved3,
    uint32_t nOffsetInBytes,
    uint32_t nStreamNumber)
{
    (void)nReserved1;
    (void)nReserved2;
    (void)nReserved3;
    IDirect3DVertexBuffer9* pStreamData = Dx9LookupVertexBuffer(nBufferHandle);
    long hr = g_pDx9Renderer->m_pD3DDevice->lpVtbl->SetStreamSource(
        g_pDx9Renderer->m_pD3DDevice,
        nStreamNumber,
        pStreamData,
        nOffsetInBytes,
        nStride);
    Dx9CheckHResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 153);
}
