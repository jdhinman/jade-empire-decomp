// Function: je_crt_0050cc10
// Address:  0x0050cc10 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:06:57.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cc10
/*
 * Notes:
 * CNWSEffectListHandler::OnApplyEffectState is an effect-application callback in Engine_Runtime_CRT.cpp using the standard Aurora effect-handler signature (int OnApply*(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame), __thiscall with three stack arguments cleaned by ret 0xc; this and bLoadingGame are unused).
 * 
 * Algorithm and struct offsets:
 * - Initializes the return value nResult in EDI from the read-only global constant at 0x006f4e74 (value 1, indicating the effect was handled/processed).
 * - Guards on three null checks that all short-circuit to returning nResult: pObject != NULL, pObject->AsNWSCreature() != NULL (virtual dispatch at vtable offset +0x18, slot 6), and pEffect != NULL.
 * - Reads the 32-bit effect parameter/creator field at CGameEffect offset +0xd8 into a local variable (allocated to EAX), then invokes pObject->AsNWSCreature() a second time to obtain the CNWSCreature* receiver in ECX.
 * - Calls CNWSCreature::SetCombatEffectState (0x004be030) with state ID 0x5b (91), enable flag 1, the +0xd8 effect parameter, and float duration 2.0f (0x40000000), then returns nResult.
 * 
 * Codegen and invariants:
 * - Binding pEffect->m_nCreatorOrParam to a local variable (or inline getter) before the second virtual call causes MSVC 7.1 (/O2) to reuse EAX rather than allocating ECX for the load and push.
 * - Calling AsNWSCreature() twice preserves the exact vtable dispatch pattern seen in the binary without caching the creature pointer across the null check.
 */

#include "je_common.h"

extern const int g_nEffectHandledDefault;

class CNWSCreature {
public:
    void SetCombatEffectState(int nStateId, int bEnable, uint32_t nParam, float fDuration);
};

class CNWSObject {
public:
    virtual void VSlot0() = 0;
    virtual void VSlot1() = 0;
    virtual void VSlot2() = 0;
    virtual void VSlot3() = 0;
    virtual void VSlot4() = 0;
    virtual void VSlot5() = 0;
    virtual CNWSCreature* AsNWSCreature() = 0;
};

struct CGameEffect {
    uint8_t m_pad00[0xd8];
    uint32_t m_nCreatorOrParam;
};

class CNWSEffectListHandler {
public:
    int OnApplyEffectState(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame);
};

int CNWSEffectListHandler::OnApplyEffectState(CNWSObject* pObject, CGameEffect* pEffect, int bLoadingGame) {
    int nResult = g_nEffectHandledDefault;
    if (pObject != 0 && pObject->AsNWSCreature() != 0 && pEffect != 0) {
        uint32_t nParam = pEffect->m_nCreatorOrParam;
        pObject->AsNWSCreature()->SetCombatEffectState(0x5b, 1, nParam, 2.0f);
    }
    return nResult;
}
