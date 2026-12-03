// Function: je_render_006351f0
// Address:  0x006351f0 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:57:54.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006351f0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method sub_006351f0 (je_render_006351f0, 137 bytes, 46 instructions, 2 stack args, ret 0x8, returns void) that computes a clamped, scaled per-frame delta and forwards it to helper method je_render_00633ab0 on this. Entry checks a 32-bit global enable flag and returns immediately when zero. Otherwise it loads the sub-controller pointer at this+0x38 into esi before calling pNode->vfn_0x5c (vtable slot 23, returning bool); if false, the method exits early. When active, it clamps the float argument fDeltaTime to 0.1f (0x3dcccccd) using `(fDeltaTime < 0.1f) ? fDeltaTime : 0.1f`. Because x87 fcomp with `test ah, 0x5; jp` branches on >= or unordered, both frame spikes (>= 0.1f) and NaN safely clamp to 0.1f. If this+0x38 is non-null, it multiplies vtable +0x1dc (slot 119) by vtable +0x1d4 (slot 117) on that controller; otherwise it falls back to pNode->vfn_0xfc (slot 63). Codegen notes: hoisting this+0x38 into a local before the virtual call matches MSVC 2003 register/load scheduling around virtual-call aliasing, and passing the final float product as a 4-byte value struct (or 32-bit D3D9 payload) to je_render_00633ab0 produces `fstp [esp+0x14]; mov eax, [esp+0x14]; push eax` and prevents tail duplication of the shared epilogue.
 */

#include "je_common.h"

struct RenderNodeInterface {
    virtual void vfn_000();
    virtual void vfn_004();
    virtual void vfn_008();
    virtual void vfn_00c();
    virtual void vfn_010();
    virtual void vfn_014();
    virtual void vfn_018();
    virtual void vfn_01c();
    virtual void vfn_020();
    virtual void vfn_024();
    virtual void vfn_028();
    virtual void vfn_02c();
    virtual void vfn_030();
    virtual void vfn_034();
    virtual void vfn_038();
    virtual void vfn_03c();
    virtual void vfn_040();
    virtual void vfn_044();
    virtual void vfn_048();
    virtual void vfn_04c();
    virtual void vfn_050();
    virtual void vfn_054();
    virtual void vfn_058();
    virtual bool IsActive();
    virtual void vfn_060();
    virtual void vfn_064();
    virtual void vfn_068();
    virtual void vfn_06c();
    virtual void vfn_070();
    virtual void vfn_074();
    virtual void vfn_078();
    virtual void vfn_07c();
    virtual void vfn_080();
    virtual void vfn_084();
    virtual void vfn_088();
    virtual void vfn_08c();
    virtual void vfn_090();
    virtual void vfn_094();
    virtual void vfn_098();
    virtual void vfn_09c();
    virtual void vfn_0a0();
    virtual void vfn_0a4();
    virtual void vfn_0a8();
    virtual void vfn_0ac();
    virtual void vfn_0b0();
    virtual void vfn_0b4();
    virtual void vfn_0b8();
    virtual void vfn_0bc();
    virtual void vfn_0c0();
    virtual void vfn_0c4();
    virtual void vfn_0c8();
    virtual void vfn_0cc();
    virtual void vfn_0d0();
    virtual void vfn_0d4();
    virtual void vfn_0d8();
    virtual void vfn_0dc();
    virtual void vfn_0e0();
    virtual void vfn_0e4();
    virtual void vfn_0e8();
    virtual void vfn_0ec();
    virtual void vfn_0f0();
    virtual void vfn_0f4();
    virtual void vfn_0f8();
    virtual float GetFallbackScale();
};

struct RenderTimingController {
    virtual void vfn_000();
    virtual void vfn_004();
    virtual void vfn_008();
    virtual void vfn_00c();
    virtual void vfn_010();
    virtual void vfn_014();
    virtual void vfn_018();
    virtual void vfn_01c();
    virtual void vfn_020();
    virtual void vfn_024();
    virtual void vfn_028();
    virtual void vfn_02c();
    virtual void vfn_030();
    virtual void vfn_034();
    virtual void vfn_038();
    virtual void vfn_03c();
    virtual void vfn_040();
    virtual void vfn_044();
    virtual void vfn_048();
    virtual void vfn_04c();
    virtual void vfn_050();
    virtual void vfn_054();
    virtual void vfn_058();
    virtual void vfn_05c();
    virtual void vfn_060();
    virtual void vfn_064();
    virtual void vfn_068();
    virtual void vfn_06c();
    virtual void vfn_070();
    virtual void vfn_074();
    virtual void vfn_078();
    virtual void vfn_07c();
    virtual void vfn_080();
    virtual void vfn_084();
    virtual void vfn_088();
    virtual void vfn_08c();
    virtual void vfn_090();
    virtual void vfn_094();
    virtual void vfn_098();
    virtual void vfn_09c();
    virtual void vfn_0a0();
    virtual void vfn_0a4();
    virtual void vfn_0a8();
    virtual void vfn_0ac();
    virtual void vfn_0b0();
    virtual void vfn_0b4();
    virtual void vfn_0b8();
    virtual void vfn_0bc();
    virtual void vfn_0c0();
    virtual void vfn_0c4();
    virtual void vfn_0c8();
    virtual void vfn_0cc();
    virtual void vfn_0d0();
    virtual void vfn_0d4();
    virtual void vfn_0d8();
    virtual void vfn_0dc();
    virtual void vfn_0e0();
    virtual void vfn_0e4();
    virtual void vfn_0e8();
    virtual void vfn_0ec();
    virtual void vfn_0f0();
    virtual void vfn_0f4();
    virtual void vfn_0f8();
    virtual void vfn_0fc();
    virtual void vfn_100();
    virtual void vfn_104();
    virtual void vfn_108();
    virtual void vfn_10c();
    virtual void vfn_110();
    virtual void vfn_114();
    virtual void vfn_118();
    virtual void vfn_11c();
    virtual void vfn_120();
    virtual void vfn_124();
    virtual void vfn_128();
    virtual void vfn_12c();
    virtual void vfn_130();
    virtual void vfn_134();
    virtual void vfn_138();
    virtual void vfn_13c();
    virtual void vfn_140();
    virtual void vfn_144();
    virtual void vfn_148();
    virtual void vfn_14c();
    virtual void vfn_150();
    virtual void vfn_154();
    virtual void vfn_158();
    virtual void vfn_15c();
    virtual void vfn_160();
    virtual void vfn_164();
    virtual void vfn_168();
    virtual void vfn_16c();
    virtual void vfn_170();
    virtual void vfn_174();
    virtual void vfn_178();
    virtual void vfn_17c();
    virtual void vfn_180();
    virtual void vfn_184();
    virtual void vfn_188();
    virtual void vfn_18c();
    virtual void vfn_190();
    virtual void vfn_194();
    virtual void vfn_198();
    virtual void vfn_19c();
    virtual void vfn_1a0();
    virtual void vfn_1a4();
    virtual void vfn_1a8();
    virtual void vfn_1ac();
    virtual void vfn_1b0();
    virtual void vfn_1b4();
    virtual void vfn_1b8();
    virtual void vfn_1bc();
    virtual void vfn_1c0();
    virtual void vfn_1c4();
    virtual void vfn_1c8();
    virtual void vfn_1cc();
    virtual void vfn_1d0();
    virtual float GetScaleB();
    virtual void vfn_1d8();
    virtual float GetScaleA();
};

extern int32_t g_bRendererActive;

struct FloatValue {
    float v;
};

struct AuroraRendererD3D9 {
    uint8_t m_pad00[0x38];
    RenderTimingController *m_pTimingController;

    void ApplyScaledDelta(FloatValue val);
    void sub_006351f0(RenderNodeInterface *pNode, float fDeltaTime);
};

void AuroraRendererD3D9::sub_006351f0(RenderNodeInterface *pNode, float fDeltaTime) {
    if (!g_bRendererActive) {
        return;
    }
    RenderTimingController *pCtrl = m_pTimingController;
    if (!pNode->IsActive()) {
        return;
    }
    float fClamped = (fDeltaTime < 0.1f) ? fDeltaTime : 0.1f;
    float fScale;
    if (pCtrl) {
        fScale = pCtrl->GetScaleA() * pCtrl->GetScaleB();
    } else {
        fScale = pNode->GetFallbackScale();
    }
    FloatValue fv;
    fv.v = fScale * fClamped;
    ApplyScaledDelta(fv);
}
