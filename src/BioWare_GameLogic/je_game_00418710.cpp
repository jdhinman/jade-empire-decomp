// Function: je_game_00418710
// Address:  0x00418710 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:59:20.790Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418710
/*
 * Notes:
 * Role and Subsystem:
 * State-flag clearing method `CCreatureFlagController::ClearStateFlag` in `BioWare_GameLogic.cpp`. Clears a specific bitmask flag on a creature/game-object controller and synchronizes the owner object's lock/reference counter so that state locks remain balanced without underflowing.
 * 
 * Parameters and Data Layout:
 * - `this` (`CCreatureFlagController*`, passed in ECX via `__thiscall`):
 *   - `+0x1F0`: `int32_t m_nActiveFlagCount` (number of currently active flag entries)
 *   - `+0x1F4`: `uint32_t m_nActiveFlags` (bitmask of active state flags)
 *   - `+0x1F8`: `CGameObject* m_pOwner` (owning game object interface pointer)
 * - `nFlag` (`uint32_t`, stack arg 1 at `[esp+0x4]`): Bitmask flag to clear.
 * - `CGameObject` vtable slot `0x7C` (index 31): `GetStateData()`, returning a `CCreatureStateData*` containing `uint32_t m_nLockCount` at offset `+0x90`.
 * 
 * Algorithm and Edge Cases:
 * Returns early if `m_pOwner == NULL` or if `(m_nActiveFlags & nFlag) == 0`. Otherwise queries `m_pOwner->GetStateData()` via virtual dispatch (`[vtable+0x7c]`), performs an unsigned saturating decrement of `pState->m_nLockCount` by `1` (clamping at zero via `nCount -= (nCount < 1u ? nCount : 1u)`), clears `nFlag` from `m_nActiveFlags`, and decrements `m_nActiveFlagCount` by 1.
 * 
 * Compiler Codegen Notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`) as a `__thiscall` method (`ret 0x4`). The compiler delays pushing `EDI` until after the `m_pOwner != NULL` check, and lowers the saturating unsigned subtraction `m_nLockCount -= (m_nLockCount < 1u ? m_nLockCount : 1u)` to `cmp ecx, 1; mov edx, ecx; jb; mov edx, 1; sub ecx, edx`.
 */

#include "je_common.h"

struct CCreatureStateData {
    uint8_t m_pad00[0x90];
    uint32_t m_nLockCount;

    void ReleaseLock(uint32_t nAmount) {
        m_nLockCount -= (m_nLockCount < nAmount) ? m_nLockCount : nAmount;
    }
};

class CGameObject {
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
    virtual CCreatureStateData* GetStateData() = 0;
};

class CCreatureFlagController {
public:
    void ClearStateFlag(uint32_t nFlag);

    uint8_t m_pad00[0x1F0];
    int32_t m_nActiveFlagCount;
    uint32_t m_nActiveFlags;
    CGameObject* m_pOwner;
};

void CCreatureFlagController::ClearStateFlag(uint32_t nFlag) {
    if (m_pOwner != 0) {
        if ((m_nActiveFlags & nFlag) != 0) {
            CCreatureStateData* pState = m_pOwner->GetStateData();
            pState->ReleaseLock(1);
            m_nActiveFlags &= ~nFlag;
            --m_nActiveFlagCount;
        }
    }
}
