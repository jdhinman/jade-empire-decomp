// Function: je_game_0047a1a0
// Address:  0x0047a1a0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:44:55.954Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a1a0
/*
 * Notes:
 * CPlayerControl::GetControlledTargetObjectId() is a __thiscall method in BioWare_GameLogic.cpp (VA 0x0047a1a0, 70 B) that returns the 32-bit CObjectId of the player-controlled creature's current target, or OBJECT_INVALID if no creature or target is active.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): player control / party controller instance.
 * - Hidden return pointer ([esp+0x4], ret 0x4): caller-allocated 4-byte CObjectId return slot (non-POD struct with user-defined constructors).
 * - this +0x1F8: CGameCreature* m_pControlledCreature.
 * - CGameCreature vtable +0x7C (slot 31): virtual CCombatData* GetCombatData().
 * - CCombatData +0x74: CTargetObject* m_pTarget.
 * - CTargetObject +0x5C: uint32_t m_nObjectId.
 * - OBJECT_INVALID (0x006e832c): global const CObjectId (0xFFFFFFFF).
 * 
 * Behavior:
 * If m_pControlledCreature is NULL, copies OBJECT_INVALID into the return slot. Otherwise calls m_pControlledCreature->GetCombatData(), loads m_pTarget (+0x74), and returns CObjectId(pTarget != NULL ? pTarget->m_nObjectId : 0xFFFFFFFF).
 * 
 * Codegen:
 * The ternary inside CObjectId(...) makes MSVC 7.1 (/O2 /Oy) tail-duplicate the constructor store (mov ecx, [esp+4]; mov [ecx], eax; mov eax, ecx; ret 4) on both branches and emit `or eax, 0xffffffff` when pTarget (EAX) tests zero.
 */

#include "je_common.h"

class CObjectId {
public:
    uint32_t m_nId;

    CObjectId() : m_nId(0xFFFFFFFF) {}
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

extern const CObjectId OBJECT_INVALID;

class CTargetObject {
public:
    uint8_t m_pad00[0x5C];
    uint32_t m_nObjectId;
};

class CCombatData {
public:
    uint8_t m_pad00[0x74];
    CTargetObject* m_pTarget;
};

class CGameCreature {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual CCombatData* GetCombatData() = 0; // vtable + 0x7C (slot 31)
};

class CPlayerControl {
public:
    uint8_t m_pad00[0x1F8];
    CGameCreature* m_pControlledCreature;

    CObjectId GetControlledTargetObjectId();
};

CObjectId CPlayerControl::GetControlledTargetObjectId() {
    if (m_pControlledCreature != 0) {
        CTargetObject* pTarget = m_pControlledCreature->GetCombatData()->m_pTarget;
        return CObjectId(pTarget != 0 ? pTarget->m_nObjectId : 0xFFFFFFFF);
    }
    return OBJECT_INVALID;
}
