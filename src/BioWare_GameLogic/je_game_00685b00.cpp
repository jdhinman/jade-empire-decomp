// Function: je_game_00685b00
// Address:  0x00685b00 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:54:29.095Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00685b00
/*
 * Notes:
 * Implements `CVisibilityTrigger::UpdateVisibility(float fDeltaTime)` (`__thiscall`, `ret 0x4`, 129 bytes) in `BioWare_GameLogic.cpp`.
 * 
 * Role & Struct Layout:
 * Updates per-frame visibility tracking and countdown expiration for a target scene object. Key fields on `CVisibilityTrigger`:
 * - `+0x04`: `int32_t m_nState` (`0` = inactive/unbound, `2` = actively visible)
 * - `+0x0c`: `int32_t m_nAttachmentIndex` (passed to target's position query)
 * - `+0x10`: `CSceneObject* m_pTarget` (polymorphic target with vtable slots `+0xac` `GetAttachmentPosition(int32_t)` returning `Vector3` by value via hidden sret pointer, and `+0x1e8` `OnVisibilityTimeout()`)
 * - `+0x25`: `bool m_bVisible` (cached frustum visibility result)
 * - `+0x28`: `int32_t m_nCountdown` (remaining update ticks before timeout notification)
 * 
 * Algorithm & Side Effects:
 * If `m_pTarget` is null, resets `m_nState` to `0` and returns. Otherwise queries `m_pTarget->GetAttachmentPosition(m_nAttachmentIndex)` into a temporary 12-byte `Vector3` stack slot (`sub esp, 0xc`) and passes its address directly to `g_pViewFrustum->IsPointVisible(const Vector3&)`, storing the boolean result in `m_bVisible`. When `m_nState == 2` and `!m_bVisible`, dispatches `this->OnLostVisibility()` (vtable `+0x20`) and returns immediately. When `m_nState != 2` and `m_bVisible` is true, transitions `m_nState` to `2`. Finally, if `m_nCountdown > 0`, decrements `m_nCountdown` and invokes `m_pTarget->OnVisibilityTimeout()` when it reaches `<= 0`.
 * 
 * Compiler Codegen Notes:
 * Passing the by-value `Vector3` temporary directly to `IsPointVisible` lets MSVC 7.1 reuse the sret `eax` pointer without an extra `lea`. Caching `m_nAttachmentIndex` in a local variable shifts the scratch register phase (`eax`/`edx`) to match all three virtual call dispatches, and `/G7` tuning emits `add eax, 0xffffffff` for the countdown decrement.
 */

#include "je_common.h"

class CSceneObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual Vector3 GetAttachmentPosition(int32_t nIndex) = 0; // +0xac
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc174() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc17C() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc184() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc18C() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc194() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc19C() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A4() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1AC() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B4() = 0;
    virtual void VFunc1B8() = 0;
    virtual void VFunc1BC() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C4() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1CC() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D4() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1DC() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E4() = 0;
    virtual void OnVisibilityTimeout() = 0; // +0x1e8
};

class CViewFrustum {
public:
    bool IsPointVisible(const Vector3& vPoint);
};

extern CViewFrustum* g_pViewFrustum;

class CVisibilityTrigger {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void OnLostVisibility() = 0; // +0x20

    int32_t m_nState;           // +0x04
    uint32_t m_nPad08;          // +0x08
    int32_t m_nAttachmentIndex; // +0x0c
    CSceneObject* m_pTarget;    // +0x10
    uint8_t m_pad14[0x11];      // +0x14
    bool m_bVisible;            // +0x25
    uint8_t m_pad26[2];         // +0x26
    int32_t m_nCountdown;       // +0x28

    void UpdateVisibility(float fDeltaTime);
};

void CVisibilityTrigger::UpdateVisibility(float fDeltaTime) {
    if (m_pTarget) {
        int32_t nAttachmentIndex = m_nAttachmentIndex;
        m_bVisible = g_pViewFrustum->IsPointVisible(m_pTarget->GetAttachmentPosition(nAttachmentIndex));

        if (m_nState == 2) {
            if (!m_bVisible) {
                OnLostVisibility();
                return;
            }
        } else if (m_bVisible) {
            m_nState = 2;
        }

        if (m_nCountdown > 0) {
            --m_nCountdown;
            if (m_nCountdown <= 0) {
                m_pTarget->OnVisibilityTimeout();
            }
        }
    } else {
        m_nState = 0;
    }
}
