// Function: je_render_005ca3e0
// Address:  0x005ca3e0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:28.752Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ca3e0
/*
 * Notes:
 * Purpose: sub_005ca3e0 (je_render_005ca3e0 in Aurora_Renderer_D3D9.cpp, called by je_render_005d4740) performs D3D9 renderer teardown. It lazily acquires a renderer subsystem pointer through je_render_0063dbd0 into a function-local static, calls its __thiscall cleanup method je_render_0063d150, and if the global renderer device/state pointer is non-null, invokes its non-virtual destructor je_render_0063d9d0, frees the memory via CRT operator delete (je_crt_006b2306), and clears the global pointer to null.
 * 
 * Struct offsets & layout: No member fields are directly dereferenced inside sub_005ca3e0; both RendererSubsys and RendererDevice are passed opaquely via ECX (this) to __thiscall methods Shutdown() and ~RendererDevice().
 * 
 * ABI & codegen rationale: Compiled under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) with 0 stack arguments and plain ret (no incoming ECX use). The function-local static initialization (`static RendererSubsys* s_pSubsys = GetRendererSubsys();`) causes VC7.1 to emit the 1-bit guard test/set (`test BYTE PTR [guard], al` / `or DWORD PTR [guard], eax`) protected by an fs:0x0 SEH frame transitioning state 0 -> -1 so an exception in je_render_0063dbd0 rolls back the guard bit. Because ~RendererDevice() is non-virtual and out-of-line, `if (g_pRendererDevice != 0) { delete g_pRendererDevice; g_pRendererDevice = 0; }` collapses the redundant null check, inlines the destructor call + operator delete using preserved ESI, and keeps the null assignment inside the taken branch before the je target.
 * 
 * Edge cases & modding: Safe to call when the global pointer is already null (destructor, free, and null write are all skipped). Because s_pSubsys is cached on first execution via a static guard bit, mods hooking je_render_0063dbd0 must attach before the first call to sub_005ca3e0, and Shutdown() will still execute on the cached subsystem pointer even if the global device pointer is already null.
 */

#include "je_common.h"

struct RendererSubsystem {
    void Shutdown();
};

struct RendererObject {
    ~RendererObject();
};

RendererSubsystem* GetRendererSubsystem();
extern RendererObject* g_pRendererObject;

void sub_005ca3e0()
{
    static RendererSubsystem* s_pSubsystem = GetRendererSubsystem();
    s_pSubsystem->Shutdown();
    if (g_pRendererObject) {
        delete g_pRendererObject;
        g_pRendererObject = 0;
    }
}
