// Function: je_game_00450310
// Address:  0x00450310 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:35:32.447Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00450310
/*
 * Notes:
 * CEntityStateController::Deactivate (BioWare_GameLogic.cpp) transitions an entity state controller from active to inactive and notifies the associated target entity via virtual dispatch.
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CEntityStateController instance containing:
 *   - m_pProvider (CGameEntityProvider*) at byte offset +0x00: polymorphic owner/resolver exposing GetTargetEntity(int nTypeMask) at vtable slot 3 (+0x0C).
 *   - m_bActive (int) at byte offset +0x24: current active state flag (0 = inactive, 1 = active).
 * - CGameTargetEntity virtual slot 76 (+0x130): OnDeactivate() (paired with OnActivate() at slot 75 / +0x12C used by the adjacent Activate() method).
 * 
 * Algorithm and edge cases:
 * - If m_bActive == 0 (already inactive), does nothing and returns 1.
 * - Otherwise clears m_bActive to 0 before calling m_pProvider->GetTargetEntity(0xFF) (mask 255).
 * - If GetTargetEntity returns NULL, returns 0 to signal failure (note that m_bActive remains cleared to 0).
 * - Otherwise calls pEntity->OnDeactivate() via vtable +0x130 and returns 1.
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /Oy), no callee-saved registers are needed because this is not used after loading m_pProvider. When GetTargetEntity returns NULL in EAX, the compiler emits "test eax, eax; jne <call>; ret" to reuse EAX == 0 directly, matching all 15 instructions exactly.
 */

#include "je_common.h"

class CGameTargetEntity {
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
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void OnActivate();
    virtual void OnDeactivate();
};

class CGameEntityProvider {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual CGameTargetEntity* GetTargetEntity(int nTypeMask);
};

class CEntityStateController {
public:
    CGameEntityProvider* m_pProvider;
    unsigned char m_pad4[0x20];
    int m_bActive;

    int Deactivate();
};

int CEntityStateController::Deactivate() {
    if (m_bActive != 0) {
        m_bActive = 0;
        CGameTargetEntity* pEntity = m_pProvider->GetTargetEntity(0xff);
        if (!pEntity) {
            return 0;
        }
        pEntity->OnDeactivate();
    }
    return 1;
}
