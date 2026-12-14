// Function: je_render_00593ad0
// Address:  0x00593ad0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:49:38.193Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593ad0
/*
 * Notes:
 * Role & Subsystem:
 * Direct3D 9 vertex/index buffer teardown routine (`CAuroraD3D9Buffer::ReleaseBuffer`, `Aurora_Renderer_D3D9.cpp`), called from `0x005d27a0` and `0x005d4890` during device reset or mesh/buffer destruction to unlock any active lock and release the underlying COM resource.
 * 
 * Parameters & Layout:
 * Uses x86 `__thiscall` (`this` in `ECX`, zero stack arguments, plain `ret`):
 * - `this + 0x04`: `ID3D9BufferResource* m_pD3DBuffer` — COM interface pointer (`IDirect3DVertexBuffer9*` or `IDirect3DIndexBuffer9*`).
 * - `this + 0x08`: `void* m_pLockedData` — non-null pointer (or lock state) indicating the buffer is currently locked.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_pLockedData != NULL` (`cmp DWORD PTR [esi+0x8], 0`). If locked, invokes COM vtable slot 12 (`+0x30`, `IDirect3DVertexBuffer9::Unlock` / `IDirect3DIndexBuffer9::Unlock`) via `__stdcall` (`push eax; call [ecx+0x30]`) and clears `m_pLockedData = NULL`.
 * 2. Reloads `m_pD3DBuffer` and checks `m_pD3DBuffer != NULL`. If non-null, invokes COM vtable slot 2 (`+0x08`, `IUnknown::Release`) via `__stdcall` and clears `m_pD3DBuffer = NULL`.
 * Assumes `m_pD3DBuffer` is non-null whenever `m_pLockedData` is non-null.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across both `__stdcall` COM calls; the first branch tests `[esi+0x8]` directly in memory while the second loads `[esi+0x4]` into `eax` so it can be reused for `test eax, eax`, vtable dereference, and `push eax`.
 */

struct ID3D9BufferResource {
    virtual long __stdcall QueryInterface(void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetDevice(void** ppDevice) = 0;
    virtual long __stdcall SetPrivateData(void* refguid, const void* pData, unsigned long SizeOfData, unsigned long Flags) = 0;
    virtual long __stdcall GetPrivateData(void* refguid, void* pData, unsigned long* pSizeOfData) = 0;
    virtual long __stdcall FreePrivateData(void* refguid) = 0;
    virtual unsigned long __stdcall SetPriority(unsigned long PriorityNew) = 0;
    virtual unsigned long __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual int __stdcall GetType() = 0;
    virtual long __stdcall Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) = 0;
    virtual long __stdcall Unlock() = 0;
};

class CAuroraD3D9Buffer {
public:
    unsigned char m_pad00[4];
    ID3D9BufferResource* m_pD3DBuffer;
    void* m_pLockedData;

    void ReleaseBuffer();
};

void CAuroraD3D9Buffer::ReleaseBuffer() {
    if (m_pLockedData != 0) {
        m_pD3DBuffer->Unlock();
        m_pLockedData = 0;
    }
    if (m_pD3DBuffer != 0) {
        m_pD3DBuffer->Release();
        m_pD3DBuffer = 0;
    }
}
