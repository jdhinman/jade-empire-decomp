// Function: je_render_0067f0e0
// Address:  0x0067f0e0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:37:40.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0067f0e0
/*
 * Notes:
 * Purpose: Entry wrapper in Aurora_Renderer_D3D9.cpp that validates renderer initialization and normalizes rectangle bounds (x, y, width, height) before delegating to CAuroraRendererD3D9::sub_0067f060 with pTarget. Struct offsets: CAuroraRendererD3D9 +0x44 holds a pointer/handle guard (m_pDevice) tested non-zero on entry; no other class fields are accessed directly in this wrapper. ABI and codegen rationale: Both sub_0067f0e0 and sub_0067f060 use __thiscall (this in ECX, 5 stack arguments cleaned by callee via ret 0x14). Keeping sub_0067f060 as a member method preserves ECX across the function, preventing the compiler from using ECX as a scratch register and yielding push esi; push edi with edi/esi/edx/eax for x/y/width/height. Using sequential if-statements instead of ternary operators avoids branchless setl/dec/and sequences, and wrapping the call inside if (m_pDevice) with a trailing return 0 matches the je to xor eax, eax; ret 0x14. Edge cases: Returns 0 immediately when [this+0x44] is null; clamps x < 0 or y < 0 to 0; substitutes 32-bit global defaults when width <= 0 or height <= 0.
 */

#include "je_common.h"

extern int g_defaultWidth;
extern int g_defaultHeight;

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad[0x44];
    void* m_pDevice;

    int sub_0067f060(void* pTarget, int x, int y, int width, int height);
    int sub_0067f0e0(void* pTarget, int x, int y, int width, int height);
};

int CAuroraRendererD3D9::sub_0067f0e0(void* pTarget, int x, int y, int width, int height) {
    if (m_pDevice) {
        if (x < 0) {
            x = 0;
        }
        if (y < 0) {
            y = 0;
        }
        if (width <= 0) {
            width = g_defaultWidth;
        }
        if (height <= 0) {
            height = g_defaultHeight;
        }
        return sub_0067f060(pTarget, x, y, width, height);
    }
    return 0;
}
