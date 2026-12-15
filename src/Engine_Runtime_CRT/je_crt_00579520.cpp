// Function: je_crt_00579520
// Address:  0x00579520 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:24:46.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579520
/*
 * Notes:
 * Applies an effect handler action to a server object if it resolves to a `CServerCreature`, synchronizing a 16-bit creature stat afterward (`CEffectHandler::ApplyEffect`, `Engine_Runtime_CRT.cpp`, VA 0x00579520, 68 bytes, __thiscall void).
 * 
 * Parameters & layout:
 * - `this` (ECX): `CEffectHandler` instance whose vtable slot 2 (+0x8) dispatches `OnEffectApplied(CServerObject*, int)`.
 * - `pObject` ([esp+4]): Target `CServerObject*` whose vtable slot 4 (+0x10) dispatches `AsServerCreature()`.
 * - `nUnusedParam` ([esp+8]): Unused second stack argument cleaned by `ret 8`.
 * - `CServerCreature`: Holds a signed 16-bit stat field `m_nCurrentValue` at offset +0x520 and exposes `SetStatValue(int nValue, int nFlags)` at VA 0x00523a40.
 * 
 * Algorithm & edge cases:
 * - Calls `pObject->AsServerCreature()`; if null, returns immediately with no side effects.
 * - Otherwise invokes virtual `this->OnEffectApplied(pObject, 0)`.
 * - Re-queries `pObject->AsServerCreature()` to read `int16_t nValue = m_nCurrentValue`, then queries `AsServerCreature()` a third time and calls `SetStatValue(nValue, 0)` with sign-extended `int`.
 * 
 * Codegen details:
 * - Holding `int16_t nValue` in a local variable before `SetStatValue(nValue, 0)` prevents MSVC 7.1 `/O2` from pushing `0` before the virtual call or folding the load into `movsx ecx, WORD PTR [eax+0x520]`, reproducing the exact `mov ax, WORD PTR [eax+0x520]; mov edx, [esi]; movsx ecx, ax; push 0; push ecx` sequence.
 */

#include "je_common.h"

class CServerCreature {
public:
    unsigned char m_pad000[0x520];
    int16_t m_nCurrentValue;

    void SetStatValue(int nValue, int nFlags);
};

class CServerObject {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual CServerCreature* AsServerCreature();
};

class CEffectHandler {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void OnEffectApplied(CServerObject* pObject, int nFlags);

    void ApplyEffect(CServerObject* pObject, int nUnusedParam);
};

void CEffectHandler::ApplyEffect(CServerObject* pObject, int nUnusedParam) {
    if (pObject->AsServerCreature()) {
        OnEffectApplied(pObject, 0);
        int16_t nValue = pObject->AsServerCreature()->m_nCurrentValue;
        pObject->AsServerCreature()->SetStatValue(nValue, 0);
    }
}
