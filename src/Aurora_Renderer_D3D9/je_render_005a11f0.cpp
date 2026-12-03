// Function: je_render_005a11f0
// Address:  0x005a11f0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:55.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a11f0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005A11F0, 91 bytes, 2 stack arguments, callee cleanup ret 0x8). On entry it preserves `this` in ESI and `a` in EDI across a `__thiscall` call to `je_render_0061dd40(a, b)`. When `a == 0`, it reads the float at `+0x40` into an x87 register (`ST(0)`), tests it against `0.0f` via `fucompp`/`fnstsw ax`/`test ah, 0x44`/`jp`, and writes `0.0f` on zero (or NaN-ordered zero equality) or `1.0f / m_fField40` via `fdivr` to `+0x58`. It then multiplies `+0x4c` (an angle in degrees) by `pi/180` (`0.01745329f`), duplicates the radian value on the x87 stack (`fld st(0)`), overwrites `+0x4c` with `cos(rad)` (`fcos`), and writes `sin(rad) * [this+0x3c]` (`fsin`, `fmul`) to `+0x50`. Struct offsets accessed: `+0x3c` (scale/radius float), `+0x40` (divisor float), `+0x4c` (degree input overwritten with cosine), `+0x50` (scaled sine output), `+0x58` (safe reciprocal output). If `a != 0`, none of the object's float fields are updated.
 */

#include "je_common.h"
#include <math.h>

struct RendererObj {
    uint8_t pad00[0x3c];
    float m_fField3C;
    float m_fField40;
    uint8_t pad44[0x08];
    float m_fField4C;
    float m_fField50;
    uint8_t pad54[0x04];
    float m_fField58;

    void je_render_0061dd40(int32_t a, int32_t b);
    void sub_005a11f0(int32_t a, int32_t b);
};

void RendererObj::sub_005a11f0(int32_t a, int32_t b) {
    je_render_0061dd40(a, b);
    if (a == 0) {
        float f = m_fField40;
        m_fField58 = (f == 0.0f) ? 0.0f : (1.0f / f);
        float rad = m_fField4C * 0.01745329f;
        m_fField4C = (float)cos(rad);
        m_fField50 = (float)sin(rad) * m_fField3C;
    }
}
