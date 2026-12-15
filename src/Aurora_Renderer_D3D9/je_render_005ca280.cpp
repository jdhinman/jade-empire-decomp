// Function: je_render_005ca280
// Address:  0x005ca280 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:26:23.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca280
/*
 * Notes:
 * Role and subsystem:
 * Dynamic vertex buffer lock helper in the D3D9 Aurora renderer (Aurora_Renderer_D3D9.cpp / `.\aurdxcore.cpp` line 0x3A01 / 14849). Locks the global dynamic D3D9 vertex buffer with `D3DLOCK_DISCARD` and returns the mapped CPU-writable vertex buffer pointer.
 * 
 * Globals and callees:
 * - g_pDynamicVertexBuffer (0x0076f750): Global `IDirect3DVertexBuffer9*` pointer.
 * - `IDirect3DVertexBuffer9::Lock` (COM vtable slot 11, offset +0x2C, `__stdcall`): Called with `OffsetToLock = 0`, `SizeToLock = 0` (entire buffer), `&pLockedData`, and `Flags = 0x2000` (`D3DLOCK_DISCARD`).
 * - `AurDXCheckError(long hr, const char* sFile, int nLine)` (0x00596e00, `__cdecl`): Logs/handles failed D3D9 HRESULTs with source file `".\\aurdxcore.cpp"` and line `0x3A01`, returning `true` on error.
 * 
 * Algorithm and return value:
 * Initializes `void* pLockedData = 0`. If `g_pDynamicVertexBuffer` is non-null, calls `Lock(0, 0, &pLockedData, 0x2000)` and passes the returned `HRESULT` to `AurDXCheckError`. If an error occurred, resets `pLockedData = 0`. Returns `pLockedData` (either the mapped buffer pointer or `NULL` if the buffer was null or `Lock` failed).
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) assigns `pLockedData = 0` on error and returns `pLockedData` at the single outer return, which causes it to hoist `xor eax, eax` into the prologue (`mov ecx, g_pDynamicVertexBuffer; xor eax, eax; test ecx, ecx; mov [esp], eax; je <pop ecx; ret>`), avoiding a redundant stack reload when the buffer is null and emitting a clean `test al, al; je <mov eax,[esp]>; xor eax, eax; pop ecx; ret` tail.
 */

#include "je_common.h"

struct IDirect3DVertexBuffer9
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetDevice(void** ppDevice) = 0;
    virtual long __stdcall SetPrivateData(const void* refguid, const void* pData, unsigned long SizeOfData, unsigned long Flags) = 0;
    virtual long __stdcall GetPrivateData(const void* refguid, void* pData, unsigned long* pSizeOfData) = 0;
    virtual long __stdcall FreePrivateData(const void* refguid) = 0;
    virtual unsigned long __stdcall SetPriority(unsigned long PriorityNew) = 0;
    virtual unsigned long __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual unsigned long __stdcall GetType() = 0;
    virtual long __stdcall Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) = 0;
};

extern IDirect3DVertexBuffer9* g_pDynamicVertexBuffer;
extern bool AurDXCheckError(long hr, const char* sFile, int nLine);

void* LockDynamicVertexBuffer()
{
    void* pLockedData = 0;
    if (g_pDynamicVertexBuffer)
    {
        long hr = g_pDynamicVertexBuffer->Lock(0, 0, &pLockedData, 0x2000);
        if (AurDXCheckError(hr, ".\\aurdxcore.cpp", 0x3A01))
        {
            pLockedData = 0;
        }
    }
    return pLockedData;
}
