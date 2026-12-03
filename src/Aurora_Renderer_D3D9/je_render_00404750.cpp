// Function: je_render_00404750
// Address:  0x00404750 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:24.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00404750
/*
 * Notes:
 * Purpose: Constructor-style initializer (__thiscall, 1 stack argument, ret 0x4, returning this in eax) for an Aurora D3D9 renderer wrapper object in Aurora_Renderer_D3D9.cpp. Struct layout: AuroraRendererD3D9 stores a single 4-byte implementation pointer m_pImpl at offset +0x00, initialized to 0 before allocation and assigned the resulting RendererImpl* on completion. RendererImpl has size 0x10 bytes (allocated via operator new / je_crt_006b27aa and constructed by je_render_004045d0). RendererString is a 0x0C-byte (12-byte) value object constructed in-place by je_crt_006534b0. Global initialization: When the global renderer reference count is 0, the function backs up the active global renderer state pointer, resets the active slot to 0, and invokes je_render_004046f0(); it then unconditionally increments the reference count (add dword ptr [addr], 1). ABI and codegen rationale: Compiled with MSVC .NET 2003 /EHsc, the new expression installs a standard fs:0x0 SEH frame with try-state 0 so operator delete frees the 0x10-byte block if either RendererString or RendererImpl construction throws. Constructing the 12-byte by-value RendererString via implicit conversion with a copy constructor and destructor causes direct in-place stack-argument construction (sub esp, 0xc; mov ecx, esp; spill of esp into the dead parameter slot at [esp+0x2c]) with no local temporary or conditional teardown flag. Edge cases: If operator new(0x10) returns null, constructor calls are bypassed and m_pImpl remains 0 while returning this, though the global reference count has already been incremented.
 */

#include "je_common.h"

struct RendererString {
    uint32_t m_data[3];
    RendererString(const char* str);
    RendererString(const RendererString& other);
    ~RendererString();
};

struct RendererImpl {
    uint32_t m_data[4];
    RendererImpl(RendererString name, void* param);
};

extern int32_t g_nRendererRefCount;
extern void* g_pPrevRendererState;
extern void* g_pCurRendererState;
extern void InitRendererGlobals();

struct AuroraRendererD3D9 {
    RendererImpl* m_pImpl;
    AuroraRendererD3D9* sub_00404750(void* param);
};

AuroraRendererD3D9* AuroraRendererD3D9::sub_00404750(void* param) {
    m_pImpl = 0;
    if (g_nRendererRefCount == 0) {
        g_pPrevRendererState = g_pCurRendererState;
        g_pCurRendererState = 0;
        InitRendererGlobals();
    }
    g_nRendererRefCount++;
    m_pImpl = new RendererImpl("renderer", param);
    return this;
}
