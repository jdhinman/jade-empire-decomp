// Function: je_game_0045fb40
// Address:  0x0045fb40 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:38:16.228Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045fb40
/*
 * Notes:
 * CGameObjectPool::GetActiveObject looks up an indexed game object pointer in a two-segment object pool and filters out null or inactive/deleted entries (BioWare_GameLogic.cpp).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGameObjectPool*` with `+0x00` `CGameObjectSlot** m_ppObjects` (pointer array), `+0x04` `uint32_t m_nPrimaryCount`, and `+0x08` `uint32_t m_nSecondaryCount`.
 * - `nIndex` (`[esp+0x4]`): Unsigned 32-bit slot index.
 * - `CGameObjectSlot`: Object record holding a 32-bit status bitmask `m_nFlags` at offset `+0x8`.
 * - `g_nInactiveObjectFlag` (`0x006E8348`, value `0x40000`): Global flag bitmask marking inactive or pending-deletion objects.
 * 
 * Behavior & Invariants:
 * - Validates `nIndex < m_nSecondaryCount + m_nPrimaryCount` using unsigned comparison (`jb`). Out-of-range indices immediately return null.
 * - Loads `pObj = m_ppObjects[nIndex]`. Returns `pObj` only if `pObj != NULL` and `(pObj->m_nFlags & g_nInactiveObjectFlag) == 0`; otherwise returns null.
 * 
 * Codegen Notes:
 * - Initializing `CGameObjectSlot* pResult = 0;` before the early-return bounds check occupies `eax` with `0`, forcing MSVC 7.1 to preserve `esi` (`push esi`/`pop esi`) to sum `[ecx+0x8] + [ecx+0x4]`, emit the inline early `ret 0x4`, keep `pObj` in `ecx`, and share the zeroed `eax` across both failure branches.
 */

#include "je_common.h"

extern uint32_t g_nInactiveObjectFlag;

struct CGameObjectSlot {
    uint32_t m_pad00;
    uint32_t m_pad04;
    uint32_t m_nFlags;
};

class CGameObjectPool {
public:
    CGameObjectSlot** m_ppObjects;
    uint32_t m_nPrimaryCount;
    uint32_t m_nSecondaryCount;

    CGameObjectSlot* GetActiveObject(uint32_t nIndex);
};

CGameObjectSlot* CGameObjectPool::GetActiveObject(uint32_t nIndex) {
    CGameObjectSlot* pResult = 0;
    if (nIndex >= m_nSecondaryCount + m_nPrimaryCount) {
        return pResult;
    }
    CGameObjectSlot* pObj = m_ppObjects[nIndex];
    if (pObj != 0 && (pObj->m_nFlags & g_nInactiveObjectFlag) == 0) {
        pResult = pObj;
    }
    return pResult;
}
