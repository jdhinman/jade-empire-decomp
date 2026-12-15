// Function: je_render_005c9ed0
// Address:  0x005c9ed0 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:10:29.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9ed0
/*
 * Notes:
 * Binds a secondary vertex buffer to Direct3D 9 vertex stream 1 (`SetSecondaryVertexStreamSource`) in the Aurora D3D9 renderer state layer (`..\\commoninclude\\Lti\\Dx9_State.h`, line 153 / `0x99`).
 * 
 * Parameters & Globals (`__cdecl`):
 * - `streamInfo` (12-byte `SVertexStreamInfo` passed by value on the stack):
 *   - `+0x00` (`m_nStride`): vertex stride in bytes passed to `IDirect3DDevice9::SetStreamSource`.
 *   - `+0x04` (`m_nFlags`): stream descriptor metadata (unused by this binding path).
 *   - `+0x08` (`m_pVertexBuffer`): engine vertex buffer handle/wrapper pointer.
 * - `g_pDx9Renderer`: global `CDx9RendererContext*` singleton holding `IDirect3DDevice9* m_pD3DDevice` at offset `+0x5e8`.
 * 
 * Algorithm & Side Effects:
 * - Calls `ValidateVertexBufferHandle(streamInfo.m_pVertexBuffer)` and `ResolveD3D9VertexBuffer(streamInfo.m_pVertexBuffer)` to obtain the underlying `IDirect3DVertexBuffer9*`.
 * - Invokes `IDirect3DDevice9::SetStreamSource(1, pD3DBuffer, 0, streamInfo.m_nStride)` via COM vtable slot 100 (`vtable + 0x190`, `__stdcall`).
 * - Passes the returned `HRESULT` to `CheckDx9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 153)`.
 * 
 * Compiler Codegen:
 * - Passing `SVertexStreamInfo` by value explains both the unused middle stack dword and why MSVC 7.1 `/O2` emits a normal `call CheckDx9Error; add esp, 0xc; pop esi; ret` instead of sibling tail-call optimization. MSVC also defers stack cleanup (`add esp, 8`) across the two preceding `__cdecl` helper calls.
 */

#include "je_common.h"

struct IDirect3DVertexBuffer9;

struct IDirect3DDevice9Vtbl {
    virtual long __stdcall Slot000() = 0;
    virtual long __stdcall Slot001() = 0;
    virtual long __stdcall Slot002() = 0;
    virtual long __stdcall Slot003() = 0;
    virtual long __stdcall Slot004() = 0;
    virtual long __stdcall Slot005() = 0;
    virtual long __stdcall Slot006() = 0;
    virtual long __stdcall Slot007() = 0;
    virtual long __stdcall Slot008() = 0;
    virtual long __stdcall Slot009() = 0;
    virtual long __stdcall Slot010() = 0;
    virtual long __stdcall Slot011() = 0;
    virtual long __stdcall Slot012() = 0;
    virtual long __stdcall Slot013() = 0;
    virtual long __stdcall Slot014() = 0;
    virtual long __stdcall Slot015() = 0;
    virtual long __stdcall Slot016() = 0;
    virtual long __stdcall Slot017() = 0;
    virtual long __stdcall Slot018() = 0;
    virtual long __stdcall Slot019() = 0;
    virtual long __stdcall Slot020() = 0;
    virtual long __stdcall Slot021() = 0;
    virtual long __stdcall Slot022() = 0;
    virtual long __stdcall Slot023() = 0;
    virtual long __stdcall Slot024() = 0;
    virtual long __stdcall Slot025() = 0;
    virtual long __stdcall Slot026() = 0;
    virtual long __stdcall Slot027() = 0;
    virtual long __stdcall Slot028() = 0;
    virtual long __stdcall Slot029() = 0;
    virtual long __stdcall Slot030() = 0;
    virtual long __stdcall Slot031() = 0;
    virtual long __stdcall Slot032() = 0;
    virtual long __stdcall Slot033() = 0;
    virtual long __stdcall Slot034() = 0;
    virtual long __stdcall Slot035() = 0;
    virtual long __stdcall Slot036() = 0;
    virtual long __stdcall Slot037() = 0;
    virtual long __stdcall Slot038() = 0;
    virtual long __stdcall Slot039() = 0;
    virtual long __stdcall Slot040() = 0;
    virtual long __stdcall Slot041() = 0;
    virtual long __stdcall Slot042() = 0;
    virtual long __stdcall Slot043() = 0;
    virtual long __stdcall Slot044() = 0;
    virtual long __stdcall Slot045() = 0;
    virtual long __stdcall Slot046() = 0;
    virtual long __stdcall Slot047() = 0;
    virtual long __stdcall Slot048() = 0;
    virtual long __stdcall Slot049() = 0;
    virtual long __stdcall Slot050() = 0;
    virtual long __stdcall Slot051() = 0;
    virtual long __stdcall Slot052() = 0;
    virtual long __stdcall Slot053() = 0;
    virtual long __stdcall Slot054() = 0;
    virtual long __stdcall Slot055() = 0;
    virtual long __stdcall Slot056() = 0;
    virtual long __stdcall Slot057() = 0;
    virtual long __stdcall Slot058() = 0;
    virtual long __stdcall Slot059() = 0;
    virtual long __stdcall Slot060() = 0;
    virtual long __stdcall Slot061() = 0;
    virtual long __stdcall Slot062() = 0;
    virtual long __stdcall Slot063() = 0;
    virtual long __stdcall Slot064() = 0;
    virtual long __stdcall Slot065() = 0;
    virtual long __stdcall Slot066() = 0;
    virtual long __stdcall Slot067() = 0;
    virtual long __stdcall Slot068() = 0;
    virtual long __stdcall Slot069() = 0;
    virtual long __stdcall Slot070() = 0;
    virtual long __stdcall Slot071() = 0;
    virtual long __stdcall Slot072() = 0;
    virtual long __stdcall Slot073() = 0;
    virtual long __stdcall Slot074() = 0;
    virtual long __stdcall Slot075() = 0;
    virtual long __stdcall Slot076() = 0;
    virtual long __stdcall Slot077() = 0;
    virtual long __stdcall Slot078() = 0;
    virtual long __stdcall Slot079() = 0;
    virtual long __stdcall Slot080() = 0;
    virtual long __stdcall Slot081() = 0;
    virtual long __stdcall Slot082() = 0;
    virtual long __stdcall Slot083() = 0;
    virtual long __stdcall Slot084() = 0;
    virtual long __stdcall Slot085() = 0;
    virtual long __stdcall Slot086() = 0;
    virtual long __stdcall Slot087() = 0;
    virtual long __stdcall Slot088() = 0;
    virtual long __stdcall Slot089() = 0;
    virtual long __stdcall Slot090() = 0;
    virtual long __stdcall Slot091() = 0;
    virtual long __stdcall Slot092() = 0;
    virtual long __stdcall Slot093() = 0;
    virtual long __stdcall Slot094() = 0;
    virtual long __stdcall Slot095() = 0;
    virtual long __stdcall Slot096() = 0;
    virtual long __stdcall Slot097() = 0;
    virtual long __stdcall Slot098() = 0;
    virtual long __stdcall Slot099() = 0;
    virtual long __stdcall SetStreamSource(unsigned int nStreamNumber, IDirect3DVertexBuffer9* pStreamData, unsigned int nOffsetInBytes, unsigned int nStride) = 0;
};

struct CDx9RendererContext {
    unsigned char m_pad00[0x5e8];
    IDirect3DDevice9Vtbl* m_pD3DDevice; // +0x5e8
};

extern CDx9RendererContext* g_pDx9Renderer;
extern void ValidateVertexBufferHandle(void* pBuffer);
extern IDirect3DVertexBuffer9* ResolveD3D9VertexBuffer(void* pBuffer);
extern void CheckDx9Error(long nHResult, const char* sFile, int nLine);

struct SVertexStreamInfo {
    unsigned int m_nStride;
    unsigned int m_nFlags;
    void* m_pVertexBuffer;
};

void SetSecondaryVertexStreamSource(SVertexStreamInfo streamInfo) {
    ValidateVertexBufferHandle(streamInfo.m_pVertexBuffer);
    IDirect3DVertexBuffer9* pD3DBuffer = ResolveD3D9VertexBuffer(streamInfo.m_pVertexBuffer);
    long hr = g_pDx9Renderer->m_pD3DDevice->SetStreamSource(1, pD3DBuffer, 0, streamInfo.m_nStride);
    CheckDx9Error(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 153);
}
