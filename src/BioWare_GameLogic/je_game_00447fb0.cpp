// Function: je_game_00447fb0
// Address:  0x00447fb0 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:44:26.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447fb0
/*
 * Notes:
 * Subsystem & Role:
 * Combat-readiness predicate (`CCreatureAIController::IsOwnerCombatReady`, `__thiscall`, 55 bytes) in `BioWare_GameLogic.cpp`. Queries the owning creature's current health/vitality via virtual dispatch and checks its active combat/action state before allowing subsequent AI transitions.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX` -> `ESI`): pointer to `CCreatureAIController` holding `CCreature* m_pOwner` at byte offset `+0x38`.
 * - `CCreature`: exposes virtual method `float GetCurrentHealth()` at vtable slot 55 (byte offset `+0xdc`) and pointer `CCreatureCombatState* m_pCombatState` at byte offset `+0x524`.
 * - `CCreatureCombatState`: stores `int32_t m_nStateId` at byte offset `+0x04`.
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes `int32_t bResult = 0`.
 * 2. Calls `m_pOwner->GetCurrentHealth()` (returning a `float` on x87 `ST(0)`) and compares it against `1.0f` (`0x6e1910`).
 * 3. If health is at least `1.0f` (`>= 1.0f`, i.e., x87 `C0 == 0`), reloads `m_pOwner` and dereferences `m_pOwner->m_pCombatState->m_nStateId`.
 * 4. If `m_nStateId != 0x37` (55), sets `bResult = 1`; otherwise leaves `bResult = 0`.
 * 5. Returns `bResult` (`1` or `0`) in `EAX`. Assumes both `m_pOwner` and `m_pOwner->m_pCombatState` are non-null.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy`. Declaring `int32_t bResult = 0` before the virtual call causes MSVC to allocate `EDI` for `bResult`, hoist `xor edi, edi` prior to `call DWORD PTR [eax+0xdc]`, emit `fcomp DWORD PTR ds:<1.0f>; fnstsw ax; test ah, 0x1; jne` for `>= 1.0f`, and converge on a single epilogue (`mov eax, edi; pop edi; pop esi; ret`).
 */

#include "je_common.h"

struct CCreatureCombatState {
    int32_t m_nReserved00;
    int32_t m_nStateId;
};

class CCreature {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual float GetCurrentHealth();

    unsigned char m_pad04[0x520];
    CCreatureCombatState* m_pCombatState;
};

class CCreatureAIController {
public:
    unsigned char m_pad00[0x38];
    CCreature* m_pOwner;

    int32_t IsOwnerCombatReady();
};

int32_t CCreatureAIController::IsOwnerCombatReady() {
    int32_t bResult = 0;
    if (m_pOwner->GetCurrentHealth() >= 1.0f && m_pOwner->m_pCombatState->m_nStateId != 0x37) {
        bResult = 1;
    }
    return bResult;
}
