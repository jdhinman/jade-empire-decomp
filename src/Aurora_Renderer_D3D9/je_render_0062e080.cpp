// Function: je_render_0062e080
// Address:  0x0062e080 (88 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:17.373Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062e080
/*
 * Notes:
 * AuroraRenderer::sub_0062e080 (Aurora_Renderer_D3D9.cpp, 88 bytes) is a __thiscall method taking a single 1-byte bool argument (at [esp+0x8] after push esi, cleaned by ret 0x4). No struct fields of AuroraRenderer are dereferenced directly inside this function; instead, `this` is preserved in esi across calls. Purpose and control flow: it checks `this->je_render_0061d2a0()` (returning a 32-bit int tested via `test eax, eax`) and a global 32-bit flag (`g_renderFlag`, tested via `cmp DWORD PTR ds:<addr>, 0x0`). If both are non-zero, it invokes `__cdecl je_render_005c8840` with constants 4 and 5, conditionally invokes `__cdecl je_render_0062cb90(this)` only when `flag` is false (0), and then invokes `__cdecl je_render_005c88f0` with constants 4 and 5. Otherwise, when either guard fails, it skips the bracketed sequence and falls back to `__cdecl je_render_0062c280(this)`. Under MSVC 2003 `/O2`, consecutive `__cdecl` calls merge their stack cleanup into `add esp, 0x8`, while `je_render_0062cb90(this)` cleans its 4-byte stack argument immediately before the branch join target.
 */

#include "je_common.h"

class AuroraRenderer;
extern int g_renderFlag;
extern void __cdecl je_render_005c8840(int);
extern void __cdecl je_render_005c88f0(int);
extern void __cdecl je_render_0062cb90(AuroraRenderer*);
extern void __cdecl je_render_0062c280(AuroraRenderer*);

class AuroraRenderer {
public:
    int je_render_0061d2a0();
    void sub_0062e080(bool flag);
};

void AuroraRenderer::sub_0062e080(bool flag) {
    if (je_render_0061d2a0() && g_renderFlag) {
        je_render_005c8840(4);
        je_render_005c8840(5);
        if (!flag) {
            je_render_0062cb90(this);
        }
        je_render_005c88f0(4);
        je_render_005c88f0(5);
    } else {
        je_render_0062c280(this);
    }
}
