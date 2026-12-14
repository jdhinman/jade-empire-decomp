// Function: je_crt_00512cb0
// Address:  0x00512cb0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:17:39.991Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512cb0
/*
 * Notes:
 * Visual effect playback helper (`CNWCCreatureEffect::StartCastAnimation`) in `Engine_Runtime_CRT.cpp` (VA 0x00512cb0, 39 bytes) invoked by `0x00513000` to initialize a spell/ability cast effect and immediately trigger its `"cast01"` model animation.
 * 
 * Calling convention & layout: Standard `__thiscall` with `this` in `ECX` and no stack arguments (`ret`). The object stores a pointer to an Aurora/Odyssey model interface (`CAurModel* m_pModel`) at offset `+0x50`. Its virtual method table exposes `PlayAnimation` at slot 6 (`vtable + 0x18`), taking six `__thiscall` stack arguments.
 * 
 * Algorithm & side effects: Preserves `this` in `ESI` across a direct `__thiscall` invocation of `InitializeBaseEffect()` (VA 0x00511df0). Next, dereferences `m_pModel` from `[esi+0x50]`, loads its vtable pointer into `EAX`, and invokes virtual slot `+0x18` (`PlayAnimation`) with arguments `("cast01", 1.0f, 0, 0, -1.0f, 0)` — playing the `"cast01"` animation at normal speed (`1.0f`), non-looping (`0`), non-overlay (`0`), default blend time (`-1.0f`), and zero flags (`0`). Restores `ESI` and returns.
 * 
 * Edge cases & invariants: Assumes `m_pModel` at `[this+0x50]` is non-null after `InitializeBaseEffect()` completes; there is no null check before dereferencing the vtable. The string literal `"cast01"` is read-only static data (VA 0x006f5a94).
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), `this` is saved in `ESI`, the two float literals `1.0f` and `-1.0f` are pushed directly as immediate 32-bit IEEE-754 bit patterns (`0x3f800000` and `0xbf800000`) in right-to-left order without touching the x87 FPU, and the virtual callee cleans its 24 bytes of stack arguments.
 */

#include "je_common.h"

class CAurModel {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void PlayAnimation(const char* szAnimName, float fSpeed, int32_t bLooping, int32_t bOverlay, float fBlendTime, int32_t nFlags);
};

class CNWCCreatureEffect {
public:
    uint8_t m_aPad00[0x50];
    CAurModel* m_pModel;

    void InitializeBaseEffect();
    void StartCastAnimation();
};

void CNWCCreatureEffect::StartCastAnimation() {
    InitializeBaseEffect();
    m_pModel->PlayAnimation("cast01", 1.0f, 0, 0, -1.0f, 0);
}
