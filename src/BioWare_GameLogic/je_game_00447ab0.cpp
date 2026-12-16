// Function: je_game_00447ab0
// Address:  0x00447ab0 (407 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:49:38.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447ab0
/*
 * Notes:
 * CAttackAction::ComputeComboDuration (VA 0x00447ab0, 407 bytes, BioWare_GameLogic.cpp) computes the total animation duration in seconds for a chained combat/movement animation sequence starting from this->m_nMoveId under the owning creature's active skeleton/combat style.
 * 
 * Calling Convention & Stack Frame:
 * - __thiscall with `this` (CAttackAction*) in ECX (saved into EBX), 0 stack arguments, returning `float` on the x87 FPU stack ST(0) via plain `ret`.
 * - Local frame is 8 bytes (`sub esp, 0x8`) holding two float locals: `fTempDuration` (address-taken, zero-initialized before GetActiveCombatStyle) at the lower slot and `fTotalDuration` at the upper slot. Callee-saved registers EBX (`this`), EDI (`nStyleId`), ESI (`sAnimName`, then `nNextMove`), and EBP (`sNextAnim`, pushed lazily only when entering the follow-up loop) are used.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CAttackAction: +0x38 CCombatCreature* m_pCreature; +0x44 int m_nMoveId.
 * - CCombatCreature: vtable +0xcc GetAnimController() -> CAnimController*; vtable +0x11c GetActiveCombatStyle() -> unsigned int.
 * - CAnimController: vtable +0x0c GetAnimTable(int nSlot) (called with 0xff) -> CAnimTable*.
 * - CAnimTable: vtable +0x1c GetAnimDuration(const char* sAnimName, float* pOutDuration, int nParam).
 * - g_pRules (global CRulesManager*): +0xac CStyleSystem* m_pStyleSystem.
 * - CStyleSystem: +0x0c CMoveTable* m_pMoveTable; GetMoveAnimName(int, unsigned int) (0x0043f410).
 * - CMoveTable: +0x4c CStyleTableEntry* m_pStyles (stride 0xbc = 188 bytes, +0x00 CStyleAnimSet* m_pAnimSet), +0x50 unsigned int m_nStyleCount; GetNextComboMove(int, unsigned int) (0x0044b8c0).
 * - CStyleAnimSet: +0x0c CStyleAnimMap* m_pAnimMap (GetMoveAnimString at 0x0046a570 -> CAnimString::GetCStr at 0x00653f10).
 * 
 * Edge Cases & Invariants:
 * - Returns 0.0f early if m_pCreature->GetAnimController() or GetAnimTable(0xff) is null.
 * - Queries the initial move duration into fTempDuration, copies it to fTotalDuration, then chains through GetNextComboMove until -1, summing each follow-up animation's duration. If at least one follow-up move exists, subtracts the final move's duration (`fTotalDuration -= fTempDuration`) so the total covers up to the start of the terminal move.
 * - Clamps non-positive results (`fTotalDuration <= 0.0f`) to `1e-8f` to prevent division-by-zero downstream.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) Codegen Notes:
 * - Declaring `float fTotalDuration = 0.0f;` ahead of `float fTempDuration = 0.0f;` breaks MSVC 7.1's SymCmp tie on commutative floating-point addition so the loop emits `fld [esp+0x10]; fadd [esp+0x14]` (while the dead 0.0f store to fTotalDuration is eliminated).
 * - Routing both GetNextComboMove calls through an inline `CStyleSystem::GetNextComboMove` wrapper while calling `CMoveTable::GetStyleAnimSet` inside the loop aligns the loop-header register coloring phase to `mov ecx, g_pRules; mov edx, [ecx+0xac]; mov ecx, [edx+0xc]` and emits Pentium 4 `/G7` strength reduction for `* 188`, matching 134/134 instructions (407/407 bytes).
 */

#include "je_common.h"

class CAnimString {
public:
    const char* GetCStr();
};

class CStyleAnimMap {
public:
    CAnimString* GetMoveAnimString(int nMoveId);
};

struct CStyleAnimSet {
    unsigned char m_pad00[0xc];
    CStyleAnimMap* m_pAnimMap;
};

struct CStyleTableEntry {
    CStyleAnimSet* m_pAnimSet;
    unsigned char m_pad04[0xb8];
};

class CMoveTable {
public:
    unsigned char m_pad00[0x4c];
    CStyleTableEntry* m_pStyles;
    unsigned int m_nStyleCount;

    int GetNextComboMove(int nMoveId, unsigned int nStyleId);

    inline CStyleAnimSet* GetStyleAnimSet(unsigned int nStyleId) {
        return (nStyleId < m_nStyleCount) ? m_pStyles[nStyleId].m_pAnimSet : 0;
    }
};

class CStyleSystem {
public:
    unsigned char m_pad00[0xc];
    CMoveTable* m_pMoveTable;

    const char* GetMoveAnimName(int nMoveId, unsigned int nStyleId);

    inline int GetNextComboMove(int nMoveId, unsigned int nStyleId) {
        return m_pMoveTable->GetNextComboMove(nMoveId, nStyleId);
    }
};

class CRulesManager {
public:
    unsigned char m_pad00[0xac];
    CStyleSystem* m_pStyleSystem;
};

extern CRulesManager* g_pRules;

class CAnimTable {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void GetAnimDuration(const char* sAnimName, float* pOutDuration, int nParam);
};

class CAnimController {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual CAnimTable* GetAnimTable(int nSlot);
};

class CCombatCreature {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8();
    virtual CAnimController* GetAnimController();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc();
    virtual void v100(); virtual void v104(); virtual void v108(); virtual void v10c();
    virtual void v110(); virtual void v114(); virtual void v118();
    virtual unsigned int GetActiveCombatStyle();
};

class CAttackAction {
public:
    unsigned char m_pad00[0x38];
    CCombatCreature* m_pCreature;
    unsigned char m_pad3c[0x8];
    int m_nMoveId;

    float ComputeComboDuration();
};

float CAttackAction::ComputeComboDuration() {
    float fTotalDuration = 0.0f;
    float fTempDuration = 0.0f;
    unsigned int nStyleId = m_pCreature->GetActiveCombatStyle();
    if (m_pCreature->GetAnimController() == 0 || m_pCreature->GetAnimController()->GetAnimTable(0xff) == 0) {
        return 0.0f;
    }

    CStyleSystem* pSys = g_pRules->m_pStyleSystem;
    const char* sAnimName = pSys->GetMoveAnimName(m_nMoveId, nStyleId);
    m_pCreature->GetAnimController()->GetAnimTable(0xff)->GetAnimDuration(sAnimName, &fTempDuration, 0);
    fTotalDuration = fTempDuration;

    CStyleSystem* pSys2 = g_pRules->m_pStyleSystem;
    int nNextMove = pSys2->GetNextComboMove(m_nMoveId, nStyleId);
    if (nNextMove != -1) {
        do {
            const char* sNextAnim;
            if (g_pRules->m_pStyleSystem->m_pMoveTable->GetStyleAnimSet(nStyleId) != 0) {
                sNextAnim = g_pRules->m_pStyleSystem->m_pMoveTable->GetStyleAnimSet(nStyleId)->m_pAnimMap->GetMoveAnimString(nNextMove)->GetCStr();
            } else {
                sNextAnim = 0;
            }
            m_pCreature->GetAnimController()->GetAnimTable(0xff)->GetAnimDuration(sNextAnim, &fTempDuration, 0);
            fTotalDuration += fTempDuration;
            nNextMove = g_pRules->m_pStyleSystem->GetNextComboMove(nNextMove, nStyleId);
        } while (nNextMove != -1);
        fTotalDuration -= fTempDuration;
    }

    if (fTotalDuration <= 0.0f) {
        return 1e-8f;
    }
    return fTotalDuration;
}
