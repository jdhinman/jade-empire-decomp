// Function: je_render_005a1a40
// Address:  0x005a1a40 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:22:28.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1a40
/*
 * Notes:
 * RendererObject::cleanup() is a __thiscall method (this in ECX, no stack args, ret). It reads the first member (void* m_ptr at offset 0), passes it as the sole argument to a __cdecl CRT function (je_crt_006b2306 at 0x006b2306), then cleans the 4-byte stack arg with 'pop ecx' (1-byte dummy pop equivalent to add esp,4). The CRT function likely frees or releases the resource pointed to by m_ptr. This pattern matches a destructor-like cleanup thunk in the Aurora D3D9 renderer.
 */

// Candidate for je_render_005a1a40 (sub_005a1a40)
// Aurora_Renderer_D3D9.cpp:10B method
// thiscall: this in ECX, 0 stack args, callee cleans (ret)
// Loads [this], passes to CRT function, cleans stack with pop ecx

#include "je_common.h"

extern "C" void __cdecl crt_006b2306(void* ptr);

struct RendererObject {
    void* m_ptr;
    void cleanup();
};

void RendererObject::cleanup() {
    crt_006b2306(m_ptr);
}
