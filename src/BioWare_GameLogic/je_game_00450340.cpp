// Function: je_game_00450340
// Address:  0x00450340 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:35:38.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00450340
/*
 * Notes:
 * CGameActionNode::Execute performs a one-shot action activation on a target object resolved via its owning object provider.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`, 0 stack args): `CGameActionNode*` instance with `CGameObjectProvider* m_pProvider` at offset `0x00` and `int32_t m_nExecuted` at offset `0x24`.
 * - `CGameObjectProvider`: polymorphic interface whose vtable slot 3 (offset `0x0C`) implements `GetTargetBySlot(uint32_t nSlotId)`.
 * - `CGameTargetObject`: polymorphic game object interface whose vtable slot 75 (offset `0x12C`) implements `ActivateTarget()`.
 * 
 * Algorithm & Edge Cases:
 * - Checks whether `m_nExecuted == 1`; if already executed, short-circuits and immediately returns `1`.
 * - Otherwise sets `m_nExecuted = 1` before invoking `m_pProvider->GetTargetBySlot(0xFF)`.
 * - If the returned `CGameTargetObject*` is null, returns `0` (leaving `m_nExecuted` set to `1`).
 * - If non-null, calls `pTarget->ActivateTarget()` (vtable `+0x12C`) and returns `1`.
 * 
 * Codegen Details:
 * - MSVC 7.1 `/O2` compiles the entire method without a stack frame or callee-saved spills.
 * - When `pTarget` is null (`test eax, eax; jne`), `eax` is already `0`, so MSVC emits an inline `ret` directly instead of `xor eax, eax; ret`.
 */

#include "je_common.h"

class CGameTargetObject {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0;
    virtual void ActivateTarget() = 0;
};

class CGameObjectProvider {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual CGameTargetObject* GetTargetBySlot(uint32_t nSlotId) = 0;
};

class CGameActionNode {
public:
    CGameObjectProvider* m_pProvider;
    uint8_t m_pad04[0x20];
    int32_t m_nExecuted;

    int32_t Execute();
};

int32_t CGameActionNode::Execute() {
    if (m_nExecuted != 1) {
        m_nExecuted = 1;
        CGameTargetObject* pTarget = m_pProvider->GetTargetBySlot(0xFF);
        if (!pTarget) {
            return 0;
        }
        pTarget->ActivateTarget();
    }
    return 1;
}
