// Function: je_crt_00563550
// Address:  0x00563550 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:01:33.223Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563550
/*
 * Notes:
 * CCreatureCombatController::OnEffectStateChanged(CCombatTarget* pTarget, int nEventType) handles a state-change notification for an active timed or stacked combat/focus effect, advancing the effect counter and updating the controller's float scale factor between 1.0f (inactive) and 0.3f (reduced/active).
 * 
 * Parameters and object layout (this in ECX, __thiscall, 2 stack arguments, ret 0x8):
 * - pTarget (CCombatTarget*, [esp + 0x4]): polymorphic object queried via virtual slot +0x48 (vtable index 18, IsEffectBlocked()).
 * - nEventType (int, [esp + 0x8]): event/trigger code; only value 1 is processed.
 * - [this + 0x460c]: m_fEffectScale (float), set to 1.0f (0x3f800000) when no active effects remain, or 0.3f (0x3e99999a) while effects remain active.
 * - [this + 0x4d70]: m_nActiveEffectCount (int), signed count of active effect stacks.
 * 
 * Algorithm and side effects:
 * 1. Checks that nEventType == 1; otherwise returns immediately.
 * 2. Invokes pTarget->IsEffectBlocked() via virtual dispatch ([vtable + 0x48]). If non-zero, returns without modifying state.
 * 3. Checks that m_nActiveEffectCount > 0; if zero or negative, returns early.
 * 4. Calls StepActiveEffect(1) to process/decrement the active effect state.
 * 5. Re-reads m_nActiveEffectCount: if <= 0, assigns m_fEffectScale = 1.0f; otherwise assigns m_fEffectScale = 0.3f.
 * 
 * Edge cases and codegen notes:
 * - pTarget is assumed non-null whenever nEventType == 1.
 * - Under MSVC 7.1 (/O2 /Oy), the compiler compares [esp + 0x8] == 1 before saving ESI, reuses EAX (known 0 after test eax, eax) for the signed comparison against [esi + 0x4d70], and tail-duplicates the two-instruction epilogue (pop esi; ret 0x8) across the 1.0f and 0.3f branches with direct DWORD IEEE-754 immediate stores.
 */

#include "je_common.h"

class CCombatTarget {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual int IsEffectBlocked();
};

class CCreatureCombatController {
public:
    uint8_t m_pad00[0x460c];
    float m_fEffectScale;
    uint8_t m_pad4610[0x760];
    int m_nActiveEffectCount;

    void StepActiveEffect(int bDecrement);
    void OnEffectStateChanged(CCombatTarget* pTarget, int nEventType);
};

void CCreatureCombatController::OnEffectStateChanged(CCombatTarget* pTarget, int nEventType) {
    if (nEventType == 1 && !pTarget->IsEffectBlocked() && m_nActiveEffectCount > 0) {
        StepActiveEffect(1);
        if (m_nActiveEffectCount <= 0) {
            m_fEffectScale = 1.0f;
        } else {
            m_fEffectScale = 0.3f;
        }
    }
}
