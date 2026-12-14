// Function: je_render_00595da0
// Address:  0x00595da0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:29:34.269Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595da0
/*
 * Notes:
 * Role and Subsystem:
 * CRenderDevice::ReleaseResource is a __thiscall Direct3D 9 resource cleanup helper in .\Lti\RenderDevice.cpp (Aurora_Renderer_D3D9.cpp, called from device reset/shutdown paths at 0x00596C80, 0x00597600, and 0x00597C60). It conditionally releases and clears the Direct3D COM interface pointer stored at offset +0x5E8 of CRenderDevice.
 * 
 * Parameters and Struct Offsets:
 * - this (ECX): CRenderDevice instance containing IUnknown* (Direct3D 9 interface/surface/device resource) m_pD3DResource at byte offset +0x5E8.
 * - bRelease ([esp+0x4], 1-byte bool): flag controlling whether the COM interface should actually be released and cleared.
 * 
 * Algorithm and Side Effects:
 * 1. Loads m_pD3DResource from [this + 0x5E8] and checks if it is non-null.
 * 2. Checks if bRelease is non-zero (`cmp BYTE PTR [esp+0x8], 0x0`).
 * 3. When both conditions hold, invokes COM IUnknown::Release() through vtable slot 2 (+0x8, __stdcall with interface pointer pushed on stack) and sets m_pD3DResource to NULL.
 * 
 * Edge Cases and Compiler Codegen:
 * If m_pD3DResource is already NULL or bRelease is false, the function is a no-op and preserves m_pD3DResource unchanged. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), `this` is preserved across the COM __stdcall Release() invocation in callee-saved ESI, both guards branch directly to the shared `pop esi; ret 0x4` epilogue, and the COM vtable pointer is loaded into ECX for `call DWORD PTR [ecx+0x8]`.
 */

#include <windows.h>
#include "je_common.h"

class CRenderDevice {
public:
    unsigned char m_pad00[0x5E8];
    IUnknown* m_pD3DResource;

    void ReleaseResource(bool bRelease);
};

void CRenderDevice::ReleaseResource(bool bRelease) {
    if (m_pD3DResource != 0 && bRelease) {
        m_pD3DResource->Release();
        m_pD3DResource = 0;
    }
}
