// Function: je_render_004046f0
// Address:  0x004046f0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:54.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004046f0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall teardown/reset method (VA 0x004046F0, 82 bytes, plain ret). Even though `this` is unused in the body, declaring it as a non-static member function (`__thiscall`) affects MSVC register allocation so `eax` holds the global renderer pointer and its sub-object at offset `+0xA0`, while `ecx` receives the virtual interface pointer at sub-object offset `+0x124` and invokes vtable slot `+0x10` (5th virtual function). Struct offsets: `Renderer+0xA0` -> `SubRenderer*`, `SubRenderer+0x124` -> `RenderTarget*` (with vtable slot `+0x10`). Edge cases: if any pointer along `g_pRenderer -> +0xA0 -> +0x124` is null, execution branches directly to `je_render_005d2ab0(0)`. Otherwise, after the virtual call, if the first global state flag is non-zero it calls `__cdecl je_render_005ca240(1)` (`add esp, 4`) and clears the flag, clears the second global state variable, and finally calls `__cdecl je_render_005d2ab0(0)` with `pop ecx; ret` tail cleanup.
 */

#include "je_common.h"

struct RenderTarget {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
};

struct SubRenderer {
    uint8_t pad00[0x124];
    RenderTarget *m_pTarget;
};

struct Renderer {
    uint8_t pad00[0xa0];
    SubRenderer *m_pSub;
};

extern Renderer *g_pRenderer;
extern int32_t g_nFlag1;
extern int32_t g_nFlag2;

void __cdecl je_render_005ca240(int32_t arg);
void __cdecl je_render_005d2ab0(int32_t arg);

struct AuroraRendererD3D9 {
    void sub_004046f0();
};

void AuroraRendererD3D9::sub_004046f0() {
    if (g_pRenderer != 0) {
        SubRenderer *sub = g_pRenderer->m_pSub;
        if (sub != 0) {
            RenderTarget *target = sub->m_pTarget;
            if (target != 0) {
                target->vfn_10();
                if (g_nFlag1 != 0) {
                    je_render_005ca240(1);
                    g_nFlag1 = 0;
                }
                g_nFlag2 = 0;
            }
        }
    }
    je_render_005d2ab0(0);
}
