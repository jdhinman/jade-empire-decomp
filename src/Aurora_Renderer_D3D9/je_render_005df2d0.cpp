// Function: je_render_005df2d0
// Address:  0x005df2d0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:27:13.429Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df2d0
/*
 * Notes:
 * Purpose: ends a playback step on an Aurora effect controller (Aurora_Renderer_D3D9.cpp). It pushes the current playback state to the attached render target, fires the controller's completion callback (vtable slot 43) when a non-looping effect has reached state 2, and always resets the state to 0. Layout: render target pointer +0x6c (may be null), looping flag byte +0x304, playback state +0x308. State 2 is the only case that does anything extra; looping effects in state 2 are reset without the callback. Ordering: the target sees the state before the reset, and the state is re-read after that call, so a target that changes the state changes the switch. A mod that wants a looping effect to fire the callback each cycle should hook here.
 * 
 * Matching lesson for the whole project: when the only diff is `cmp BYTE/DWORD PTR [mem],0` (target) vs `mov reg,[mem]; test reg,reg` (candidate), rewrite `!x` or `if (x)` as `x == 0` / `x != 0` (or `== false` for bools). MSVC .NET 2003 /O2 does not fold the logical forms into a memory compare but does fold explicit comparisons. The earlier /G7 flags on this function (flg_0c700907a62b and the correction flg_b7d5c11eadeb) are wrong.
 */

#include "je_common.h"

struct AuroraRenderTarget {
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual void ApplyPlaybackState(int32_t state);
};

struct AuroraEffectController {
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42();
    virtual void OnEffectCompleted();

    uint32_t m_fields04[0x1a];
    AuroraRenderTarget* m_renderTarget;
    uint32_t m_fields70[0xa5];
    bool m_looping;
    uint8_t m_pad305[3];
    int32_t m_playbackState;

    void FinishPlayback();
};

void AuroraEffectController::FinishPlayback()
{
    if (m_renderTarget != 0) {
        m_renderTarget->ApplyPlaybackState(m_playbackState);
    }
    switch (m_playbackState) {
    case 2:
        if (m_looping == false) {
            OnEffectCompleted();
        }
        break;
    }
    m_playbackState = 0;
}
