// Function: je_game_004f2090
// Address:  0x004f2090 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:23:26.398Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f2090
/*
 * Notes:
 * Role & Subsystem:
 * CGameEntity::SetTarget (VA 0x004F2090, 52 bytes, BioWare_GameLogic.cpp) updates an intrusive tracked smart-pointer member (`CTrackedPtr m_pTarget` at offset `+0x38`) on a gameplay entity object. BioWare's tracked-pointer system maintains a back-reference list at offset `+0x04` of every tracked target object so that destroying a target automatically clears all dangling smart pointers referencing it.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to the owning `CGameEntity` object; offset `+0x38` holds `CTrackedPtr m_pTarget` (4 bytes: `CTrackedObject* m_pObject`).
 * - `pTarget` ([esp+4]): Pointer to the new `CTrackedObject` to assign (may be null).
 * - `CTrackedObject::m_aRefList` (`+0x04`): Back-reference list supporting `Remove(CTrackedPtr* const&)` (VA 0x0042157E).
 * 
 * Algorithm & Side Effects:
 * First executes the inlined `m_pTarget.Clear()`: if `m_pTarget.m_pObject` is non-null, it removes `&m_pTarget` from `m_pObject->m_aRefList` via `0x0042157E`, then unconditionally sets `m_pTarget.m_pObject = NULL`. Next it invokes the out-of-line `CTrackedPtr::operator=(CTrackedObject*)` (VA 0x004227F0), which stores `pTarget` and registers `&m_pTarget` in `pTarget->m_aRefList` when non-null.
 * 
 * Compiler Codegen:
 * Under MSVC .NET 2003 `/O2`, `push ecx` reserves a 4-byte stack slot for the `CTrackedPtr* const&` temporary (`pSelf = &m_pTarget`). MSVC computes `lea esi, [ecx+0x38]` once, passes `[esp+4]` (storing `esi` into `[esp+8]` after `push ecx`) to `Remove`, then schedules `mov DWORD PTR [esi], 0` right before `call operator=`, finishing with `pop esi; pop ecx; ret 4`.
 */

#include "je_common.h"

class CTrackedPtr;

class CTrackedRefList {
public:
    void Remove(CTrackedPtr* const& rpRef);
};

struct CTrackedObject {
    void* m_pVtable;
    CTrackedRefList m_aRefList;
};

class CTrackedPtr {
public:
    CTrackedObject* m_pObject;

    void Clear() {
        if (m_pObject != 0) {
            CTrackedPtr* pSelf = this;
            m_pObject->m_aRefList.Remove(pSelf);
        }
        m_pObject = 0;
    }

    CTrackedPtr& operator=(CTrackedObject* pObject);
};

class CGameEntity {
public:
    unsigned char m_pad00[0x38];
    CTrackedPtr m_pTarget;

    void SetTarget(CTrackedObject* pTarget);
};

void CGameEntity::SetTarget(CTrackedObject* pTarget) {
    m_pTarget.Clear();
    m_pTarget = pTarget;
}
