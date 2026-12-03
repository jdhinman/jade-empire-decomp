// Function: je_render_005e1be0
// Address:  0x005e1be0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:38:41.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1be0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x005E1BE0, 135 bytes, ret 0x8) that computes the unit direction vector from a 3D origin stored in the receiver object to a target 3D point. Struct layout: the receiver (`ecx`) stores a 12-byte 3D position vector (`m_vOrigin`) at offsets +0x44 (x), +0x48 (y), and +0x4C (z). Because the function returns a 12-byte `Vec3` by value, MSVC .NET 2003 passes a hidden return-value buffer pointer (`__$ReturnUdt`) as the first stack argument (`[esp+0x10]` after `sub esp, 0xC`) and the `const Vec3&` input point as the second stack argument (`[esp+0x14]`), returning the hidden buffer pointer in `eax`. It computes `delta = point - m_vOrigin` into the 12-byte local stack frame `[esp+0x00..0x0B]`, calls `__cdecl` `je_render_005c09a0(&delta)` to evaluate vector magnitude in x87 `ST(0)`, and spills the resulting `float len` into the now-dead second parameter slot (`[esp+0x14]`) via `fst` before comparing against a 32-bit float epsilon threshold (`fcomp; fnstsw ax; test ah, 0x5; jp`). Edge case: if `len < epsilon` (degenerate or coincident point), it avoids division by zero and copies a global fallback `Vec3` (`g_vZeroVector`, three 32-bit `mov edx, ds:<addr>` stores) directly into `__$ReturnUdt`. Otherwise, it forwards `__$ReturnUdt` (saved in `esi`), `&delta`, and `len` to `__cdecl` `je_game_004185c0` (`VectorDiv` / `operator/(const Vec3&, float)`). Codegen note: defining `Vec3` with a user-defined default constructor (`Vec3() {}`) makes it non-POD while keeping copy construction trivial, enabling MSVC 7.1 direct RVO into `__$ReturnUdt` without allocating an intermediate 12-byte stack temporary.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
};

extern float VectorLength(const Vec3 &v);
extern Vec3 VectorDiv(const Vec3 &v, float s);
extern const Vec3 g_vZeroVector;

struct RendererCamera {
    uint8_t m_pad00[0x44];
    Vec3 m_vOrigin;

    Vec3 sub_005e1be0(const Vec3 &point);
};

Vec3 RendererCamera::sub_005e1be0(const Vec3 &point) {
    Vec3 delta;
    delta.x = point.x - m_vOrigin.x;
    delta.y = point.y - m_vOrigin.y;
    delta.z = point.z - m_vOrigin.z;
    float len = VectorLength(delta);
    if (len < 0.0001f) {
        return g_vZeroVector;
    }
    return VectorDiv(delta, len);
}
