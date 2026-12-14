// Function: je_game_00467cc0
// Address:  0x00467cc0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:34:57.908Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467cc0
/*
 * Notes:
 * Role & Subsystem:
 * Resource reference synchronization method (CResourceBinding::ApplyBinding) in BioWare_GameLogic.cpp. Copies a 16-byte Aurora resource reference (`CExoResRef`) from the binding object into its target owner object and triggers a non-forced resource refresh on the owner.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, plain ret, 0x10-byte local stack frame).
 * - Struct offsets on CResourceBinding:
 *   - +0x20: m_resRef (CExoResRef, 16 bytes) — source resource reference.
 *   - +0x34: m_pOwner (CGameResourceOwner*) — target owner object receiving the updated resource reference.
 * - Struct offsets on CGameResourceOwner:
 *   - +0x0C: m_resRef (CExoResRef, 16 bytes) — destination resource reference updated via `CExoResRef::operator=`.
 * 
 * Algorithm & Edge Cases:
 * Assumes m_pOwner is non-null (no null guard). Executes `m_pOwner->m_resRef = this->m_resRef`, then invokes `m_pOwner->RefreshResource(0)`.
 * 
 * Compiler Codegen:
 * Because `CExoResRef::operator=(const CExoResRef&)` returns a 16-byte `CExoResRef` by value rather than by reference, MSVC 7.1 (/O2) allocates a 0x10-byte stack temporary (`sub esp, 0x10`), passes its address (`[esp+0x8]` after `push esi` and `push eax`) as the hidden sret pointer alongside `&this->m_resRef` (`[esi+0x20]`), computes `this = m_pOwner + 0x0C`, and then reloads `m_pOwner` for `RefreshResource(0)`.
 */

#include "je_common.h"

struct CExoResRef {
    char m_resRef[16];
    CExoResRef operator=(const CExoResRef& other);
};

class CGameResourceOwner {
public:
    uint8_t m_pad00[0x0C];
    CExoResRef m_resRef;

    void RefreshResource(int32_t bForceReload);
};

class CResourceBinding {
public:
    uint8_t m_pad00[0x20];
    CExoResRef m_resRef;
    uint8_t m_pad30[0x04];
    CGameResourceOwner* m_pOwner;

    void ApplyBinding();
};

void CResourceBinding::ApplyBinding() {
    this->m_pOwner->m_resRef = this->m_resRef;
    this->m_pOwner->RefreshResource(0);
}
