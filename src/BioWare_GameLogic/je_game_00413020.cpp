// Function: je_game_00413020
// Address:  0x00413020 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:00:09.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00413020
/*
 * Notes:
 * Purpose: Iterates through all game objects of object type 9 (creature/actor category) belonging to the currently active area/group and clears a 32-bit state field at offset +0x504 on each creature instance.
 * 
 * Struct & Global Layout:
 * - Global `g_pAppManager`: pointer to the top-level application/engine manager; dereferences offset `+0xa0` to obtain `CObjectManager*` (callee-saved in EBX).
 * - `CObjectManager`: `je_game_004246d0` (`GetActiveArea`, `__thiscall`, 0 stack args) returns a pointer to the active area/object record; `je_game_00461200` (`GetFirstObject` / `GetNextObject`, `__thiscall`, 3 stack args: `uint32_t areaIndex, uint32_t objType, uint32_t* pIter`) walks matching objects using an uninitialized 4-byte stack iterator slot at `[esp+0xc]`.
 * - `CCurrentArea` / `CObjectId`: offset `+0x8` holds a 32-bit packed `CObjectId` subobject. Its inline `GetGroupIndex()` tests against `g_nIdFlagMask`, then masks with either `g_nIdMaskHigh`/`g_nIdShiftHigh` or `g_nIdMaskLow`/`g_nIdShiftLow` before performing an unsigned right shift (`shr eax, cl`).
 * - `CGameObject` vtable `+0x3c` (slot 15): virtual dynamic-cast helper `AsCreature()` returning `CCreature*` or null.
 * - `CCreature+0x504`: 32-bit integer/pointer field reset to `0`.
 * 
 * ABI & Codegen Rationale: Free `__cdecl` function with 0 parameters (`ret`). Defining `CObjectId` as an embedded struct at offset `+0x8` with an inline member method causes MSVC .NET 2003 (`/O2 /Ob2`) to materialize the subobject `this` pointer (`add eax, 0x8`) before dereferencing `[eax]`, matching the original binary verbatim. The double call to `pObj->AsCreature()` (once in the `if` condition, once to write `+0x504`) matches the original source pattern without caching the downcast pointer.
 * 
 * Edge Cases: Assumes `g_pAppManager`, `m_pObjectManager`, and `GetActiveArea()` are non-null when invoked (no null guards prior to dereference). Safely handles empty areas (`GetFirstObject` returning null jumps straight to epilogue) and non-creature objects in type-9 buckets (`AsCreature()` returning null skips the write and advances the iterator).
 */

#include "je_common.h"

extern uint32_t g_nIdFlagMask;
extern uint32_t g_nIdMaskHigh;
extern uint32_t g_nIdShiftHigh;
extern uint32_t g_nIdMaskLow;
extern uint32_t g_nIdShiftLow;

struct CCreature {
    uint8_t pad_000[0x504];
    uint32_t m_nTargetState;
};

struct CGameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual CCreature* AsCreature();
};

struct CObjectId {
    uint32_t m_nValue;
    uint32_t GetGroupIndex() const {
        uint32_t val = m_nValue;
        uint32_t shift;
        if (val & g_nIdFlagMask) {
            val &= g_nIdMaskHigh;
            shift = g_nIdShiftHigh;
        } else {
            val &= g_nIdMaskLow;
            shift = g_nIdShiftLow;
        }
        return val >> shift;
    }
};

struct CCurrentArea {
    uint32_t m_pad0;
    uint32_t m_pad4;
    CObjectId m_oid;
};

struct CObjectManager {
    CCurrentArea* GetActiveArea();
    CGameObject* GetFirstObject(uint32_t areaIndex, uint32_t objType, uint32_t* pIter);
    CGameObject* GetNextObject(uint32_t areaIndex, uint32_t objType, uint32_t* pIter);
};

struct CAppManager {
    uint8_t pad_000[0xa0];
    CObjectManager* m_pObjectManager;
};

extern CAppManager* g_pAppManager;

void __cdecl sub_00413020() {
    CObjectManager* pMgr = g_pAppManager->m_pObjectManager;
    uint32_t areaIndex = pMgr->GetActiveArea()->m_oid.GetGroupIndex();
    uint32_t iter;
    for (CGameObject* pObj = pMgr->GetFirstObject(areaIndex, 9, &iter);
         pObj != 0;
         pObj = pMgr->GetNextObject(areaIndex, 9, &iter)) {
        if (pObj->AsCreature() != 0) {
            pObj->AsCreature()->m_nTargetState = 0;
        }
    }
}
