// Function: je_anim_004ec8c0
// Address:  0x004ec8c0 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:58:49.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ec8c0
/*
 * Notes:
 * Subsystem & Role: CCreatureAreaUpdater::ActivateAllAreas (VA 0x004ec8c0, 57 bytes, Animation_Skeleton.cpp) iterates over every area tracked in the object's area-reference container at offset +0x550, resolves each CArea entry via CAreaList::GetAreaByIndex(i, 1) (0x004fc6b0), and—when the resolved area pointer is non-null—activates/updates its embedded creature/object list controller at CArea+0x1b8 by calling SetActiveFlag(1) (0x004fd800). Invoked by je_game_004cc1b0 during area/creature visibility or state synchronization.
 * 
 * Calling Convention & Registers: 32-bit x86 MSVC __thiscall (this passed in ECX, preserved in EDI; 0 stack arguments; plain ret; void return). Callee-saved registers ESI (signed loop index i, initialized to 0 via xor esi, esi) and EDI (this) are pushed at entry and restored at exit; zero stack frame or /GS cookie.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CCreatureAreaUpdater (this): +0x550 CAreaList* m_pAreaList (reloaded from [edi+0x550] on each loop back-edge due to potential aliasing across calls).
 * - CAreaList: +0x00 int32_t m_nAreaCount; __thiscall CArea* GetAreaByIndex(int32_t nIndex, int32_t bLoadIfNeeded) (0x004fc6b0, ret 0x8).
 * - CArea: +0x1b8 CAreaCreatureList* m_pCreatureList (loaded into ECX for the second __thiscall).
 * - CAreaCreatureList: __thiscall void SetActiveFlag(int32_t bActive) (0x004fd800, ret 0x4, updates managed state at +0x1c and triggers teardown only on non-null-to-null transitions).
 * 
 * Edge Cases & Invariants: Assumes m_pAreaList (+0x550) is non-null on entry and across iterations, and that any non-null CArea returned by GetAreaByIndex(i, 1) has a valid non-null m_pCreatureList (+0x1b8). When m_nAreaCount <= 0, the signed cmp/jle guard exits immediately without calling either callee. Null CArea slots are safely skipped before advancing i.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /G7) Codegen Rationale: Modeling GetAreaByIndex(i, 1) as a __thiscall member method on CAreaList* (rather than a free __stdcall function) forces MSVC 7.1 to load m_pAreaList directly into ECX before the initial loop-entry check (mov ecx, [edi+0x550]; xor esi, esi; cmp [ecx], esi; jle) so ECX is already live as `this` for both the first iteration and the reloaded back-edge comparison (mov ecx, [edi+0x550]; add esi, 1; cmp esi, [ecx]; jl). Compiled under /G7 tuning (add esi, 0x1), matching all 22/22 instructions with zero stack delta.
 */

#include "je_common.h"

class CAreaCreatureList {
public:
    void SetActiveFlag(int32_t bActive);
};

class CArea {
public:
    uint8_t m_pad000[0x1b8];
    CAreaCreatureList* m_pCreatureList;
};

class CAreaList {
public:
    int32_t m_nAreaCount;
    CArea* GetAreaByIndex(int32_t nIndex, int32_t bLoadIfNeeded);
};

class CCreatureAreaUpdater {
public:
    uint8_t m_pad000[0x550];
    CAreaList* m_pAreaList;

    void ActivateAllAreas();
};

void CCreatureAreaUpdater::ActivateAllAreas() {
    for (int32_t i = 0; i < m_pAreaList->m_nAreaCount; ++i) {
        CArea* pArea = m_pAreaList->GetAreaByIndex(i, 1);
        if (pArea != 0) {
            pArea->m_pCreatureList->SetActiveFlag(1);
        }
    }
}
