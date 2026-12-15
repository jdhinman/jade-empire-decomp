// Function: je_render_00593a10
// Address:  0x00593a10 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:24:39.369Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593a10
/*
 * Notes:
 * Function Role & Subsystem:
 * Thin Direct3D 9 state wrapper in Aurora_Renderer_D3D9.cpp (inlined/declared via ../commoninclude\Lti\Dx9_State.h at line 153) that binds a vertex buffer to a device data stream and validates the returned HRESULT.
 * 
 * Parameters & Data Structures:
 * - nStreamNumber (UINT, [esp+0x04]): Target vertex stream index passed to Direct3D 9.
 * - pStreamData (IDirect3DVertexBuffer9*, [esp+0x08]): Vertex buffer pointer to bind (or NULL to unbind).
 * - nOffsetInBytes (UINT, [esp+0x0C]): Byte offset from the start of the vertex buffer.
 * - nStride (UINT, [esp+0x10]): Vertex stride in bytes.
 * - Global g_pRenderer (CAuroraRendererD3D9*) holds the active IDirect3DDevice9* at offset 0x5E8.
 * 
 * Algorithm & Side Effects:
 * Loads the active IDirect3DDevice9 pointer from g_pRenderer->m_pD3DDevice, dispatches the COM virtual method IDirect3DDevice9::SetStreamSource (vtable index 100, offset 0x190, __stdcall), and forwards the returned HRESULT to CheckD3D9Error along with the source path "../commoninclude\\Lti\\Dx9_State.h" and line number 153 (0x99) for diagnostic logging on failure.
 * 
 * Edge Cases & Codegen Notes:
 * Assumes g_pRenderer and its m_pD3DDevice pointer are non-null. Uses standard __cdecl linkage with frame-pointer omission (/Oy); MSVC 7.1 loads the fourth argument into edx before fetching g_pRenderer->m_pD3DDevice into eax and its vtable into ecx, then pushes the remaining three arguments in right-to-left order via repeated edx reloads from [esp+0x10] as esp decrements.
 */

#include <windows.h>

struct IDirect3DVertexBuffer9;

struct IDirect3DDevice9Vtbl {
    void* m_pReserved[100];
    HRESULT (__stdcall *SetStreamSource)(
        struct IDirect3DDevice9* pThis,
        unsigned int nStreamNumber,
        IDirect3DVertexBuffer9* pStreamData,
        unsigned int nOffsetInBytes,
        unsigned int nStride
    );
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

struct CAuroraRendererD3D9 {
    unsigned char m_pad000[0x5E8];
    IDirect3DDevice9* m_pD3DDevice;
};

extern CAuroraRendererD3D9* g_pRenderer;
extern "C" bool CheckD3D9Error(HRESULT hr, const char* szFile, int nLine);

void SetStreamSource(
    unsigned int nStreamNumber,
    IDirect3DVertexBuffer9* pStreamData,
    unsigned int nOffsetInBytes,
    unsigned int nStride
) {
    IDirect3DDevice9* pDevice = g_pRenderer->m_pD3DDevice;
    HRESULT hr = pDevice->lpVtbl->SetStreamSource(
        pDevice,
        nStreamNumber,
        pStreamData,
        nOffsetInBytes,
        nStride
    );
    CheckD3D9Error(hr, "../commoninclude\\Lti\\Dx9_State.h", 153);
}
