// Function: je_render_0060ab40
// Address:  0x0060ab40 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:45:41.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060ab40
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0060AB40, 82 bytes, ret 0x4) taking one unused 4-byte stack argument. First checks the 32-bit global flag g_nEnableStats (`cmp DWORD PTR ds:<addr>, 0` scheduled before `push esi; mov esi, ecx; je`). When non-zero, it reads the sub-object pointer at `this+0x38` (`m_pTimer`) and invokes virtual method slot 119 (`+0x1DC`) returning a single-precision `float` on x87 `ST(0)`. That float is compared via `fcomp DWORD PTR ds:<addr>` against `0.05f` followed by `fnstsw ax; test ah, 0x1; jne` (branching around the first two calls when `< 0.05f`). If `>= 0.05f`, it calls `sub_00604550()` and `sub_00604b50()` on `this`. Whenever the global flag is non-zero, it unconditionally calls `sub_00604fa0()`, `sub_00605560()`, `sub_00605d20()`, and `sub_00605e80()` on `this`. Edge cases: when the global flag is zero, the `+0x1DC` virtual call and all six member calls are bypassed cleanly.
 */

#include "je_common.h"

struct RendererContext {
    virtual void v000(); virtual void v004(); virtual void v008(); virtual void v00c();
    virtual void v010(); virtual void v014(); virtual void v018(); virtual void v01c();
    virtual void v020(); virtual void v024(); virtual void v028(); virtual void v02c();
    virtual void v030(); virtual void v034(); virtual void v038(); virtual void v03c();
    virtual void v040(); virtual void v044(); virtual void v048(); virtual void v04c();
    virtual void v050(); virtual void v054(); virtual void v058(); virtual void v05c();
    virtual void v060(); virtual void v064(); virtual void v068(); virtual void v06c();
    virtual void v070(); virtual void v074(); virtual void v078(); virtual void v07c();
    virtual void v080(); virtual void v084(); virtual void v088(); virtual void v08c();
    virtual void v090(); virtual void v094(); virtual void v098(); virtual void v09c();
    virtual void v0a0(); virtual void v0a4(); virtual void v0a8(); virtual void v0ac();
    virtual void v0b0(); virtual void v0b4(); virtual void v0b8(); virtual void v0bc();
    virtual void v0c0(); virtual void v0c4(); virtual void v0c8(); virtual void v0cc();
    virtual void v0d0(); virtual void v0d4(); virtual void v0d8(); virtual void v0dc();
    virtual void v0e0(); virtual void v0e4(); virtual void v0e8(); virtual void v0ec();
    virtual void v0f0(); virtual void v0f4(); virtual void v0f8(); virtual void v0fc();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118(); virtual void v11c();
    virtual void v120(); virtual void v124(); virtual void v128(); virtual void v12c();
    virtual void v130(); virtual void v134(); virtual void v138(); virtual void v13c();
    virtual void v140(); virtual void v144(); virtual void v148(); virtual void v14c();
    virtual void v150(); virtual void v154(); virtual void v158(); virtual void v15c();
    virtual void v160(); virtual void v164(); virtual void v168(); virtual void v16c();
    virtual void v170(); virtual void v174(); virtual void v178(); virtual void v17c();
    virtual void v180(); virtual void v184(); virtual void v188(); virtual void v18c();
    virtual void v190(); virtual void v194(); virtual void v198(); virtual void v19c();
    virtual void v1a0(); virtual void v1a4(); virtual void v1a8(); virtual void v1ac();
    virtual void v1b0(); virtual void v1b4(); virtual void v1b8(); virtual void v1bc();
    virtual void v1c0(); virtual void v1c4(); virtual void v1c8(); virtual void v1cc();
    virtual void v1d0(); virtual void v1d4(); virtual void v1d8();
    virtual float GetThresholdValue();
};

extern int32_t g_bRendererEnabled;

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad00[0x38];
    RendererContext* m_pContext;

    void Step1();
    void Step2();
    void Step3();
    void Step4();
    void Step5();
    void Step6();
    void sub_0060ab40(uint32_t arg0);
};

void CAuroraRendererD3D9::sub_0060ab40(uint32_t arg0) {
    if (g_bRendererEnabled != 0) {
        if (m_pContext->GetThresholdValue() >= 0.05f) {
            Step1();
            Step2();
        }
        Step3();
        Step4();
        Step5();
        Step6();
    }
}
