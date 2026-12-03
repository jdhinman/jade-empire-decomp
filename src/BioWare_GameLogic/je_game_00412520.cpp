// Function: je_game_00412520
// Address:  0x00412520 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:47.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412520
/*
 * Notes:
 * Purpose: sub_00412520 (je_game_00412520 in BioWare_GameLogic.cpp) is a boolean-like integer predicate returning 1 when a game actor is eligible for an action/state transition and 0 otherwise.
 * 
 * Struct offsets and callees:
 * - CGameActor* (stack arg 1, preserved in esi): vtable at +0x000 with virtual slot 51 (+0xcc) returning a controller/sub-object pointer; member pointer at +0x358 pointing to a UI/combat state object whose __thiscall method je_ui_0043fa50() must return non-zero; non-virtual __thiscall method je_game_004b81f0(int) queried for exclusion IDs 0x1B (27) and 0x07 (7), both of which must return 0.
 * - Controller (returned by actor->vtable+0xcc): virtual slot 3 (+0x0c) takes int index 0xFF (255) and returns an entry pointer.
 * - Entry (returned by controller->vtable+0x0c): virtual slot 93 (+0x174) returns bool (tested with test al, al) indicating whether the action is allowed.
 * 
 * ABI and codegen rationale: Declared as int __stdcall (1 stack arg, ret 0x4) returning int so MSVC .NET 2003 (/O2 /Oy /Ob2) emits mov eax, 1 / xor eax, eax rather than byte-sized bool returns. Calling GetActionController() three times and GetEntry(0xFF) twice without caching in locals reproduces the exact repeated virtual dispatch sequence and vtable register allocation (eax, edx, eax) in the binary.
 * 
 * Edge cases and modding guidance: If the controller or slot 0xFF entry is null, the vtable+0x174 check is bypassed and evaluation proceeds directly to the +0x358 UI state check. Notably, the original code guards actor != NULL only around the first block and still branches to [esi+0x358] if null, so callers must pass a valid actor pointer. Modders adjusting eligibility conditions can hook sub_00412520 or alter status IDs 0x1B and 0x07 in je_game_004b81f0.
 */

#include "je_common.h"

class CActionEntry {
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
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0;
    virtual bool IsActionAllowed() = 0;
};

class CActionController {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual CActionEntry* GetEntry(int slotIndex) = 0;
};

class CUiCombatState {
public:
    int IsAvailable();
};

class CGameActor {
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
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0;
    virtual CActionController* GetActionController() = 0;

    int HasStatusEffect(int effectId);

    uint8_t m_pad004[0x354];
    CUiCombatState* m_uiState;
};

int __stdcall sub_00412520(CGameActor* actor) {
    if (actor && actor->GetActionController() && actor->GetActionController()->GetEntry(0xFF)) {
        if (!actor->GetActionController()->GetEntry(0xFF)->IsActionAllowed()) {
            return 0;
        }
    }
    if (!actor->m_uiState->IsAvailable()) {
        return 0;
    }
    if (actor->HasStatusEffect(0x1B) || actor->HasStatusEffect(0x07)) {
        return 0;
    }
    return 1;
}
