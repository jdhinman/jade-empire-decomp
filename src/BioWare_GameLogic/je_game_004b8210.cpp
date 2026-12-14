// Function: je_game_004b8210
// Address:  0x004b8210 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:59:56.105Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8210
/*
 * Notes:
 * Role & Subsystem:
 * Integer property lookup accessor (`CGameEntity::GetPropertyInt`) in `BioWare_GameLogic.cpp` (called by 6 engine/gameplay callers including `0x0040EEF0`, `0x00441050`, `0x00488770`, and `0x004CBBE0`) that searches the entity's embedded key-value map at `this + 0x678` and returns the stored 32-bit integer value or `-1` if absent.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 4 bytes via `ret 0x4`): pointer to `CGameEntity`.
 * - `nKey` (`[esp+0x4]`, `uint32_t`): lookup key passed to `CGamePropertyMap::FindNode` (`0x0058B6D0`).
 * - `this + 0x678`: `m_mapProperties` (`CGamePropertyMap`), embedded associative container storing `CGamePropertyNode` entries.
 * - `CGamePropertyNode + 0x08`: `m_nValue` (`int32_t`), the stored property value.
 * - Return (`EAX`, `int32_t`): `pNode->m_nValue` if found, or `-1` (`0xFFFFFFFF`) if the key is not present.
 * 
 * Algorithm & Side Effects:
 * Initializes local `nResult = -1`, computes `&this->m_mapProperties` (`this + 0x678`), and calls `FindNode(nKey)` (`0x0058B6D0`). If `FindNode` returns a non-null `CGamePropertyNode*`, updates `nResult = pNode->m_nValue` (`[eax + 0x08]`). Returns `nResult`. Read-only query with no allocations or side effects.
 * 
 * Edge Cases & Invariants:
 * Safely handles missing keys by returning the sentinel `-1`. Note that `-1` is also a valid 32-bit integer, so callers needing to distinguish a missing key from a stored `-1` must check existence separately.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), initializing `nResult = -1` before the lookup causes MSVC to allocate `nResult` to callee-saved `ESI` via `or esi, 0xffffffff` right before `call FindNode`, then emit two separate epilogues: `mov eax, [eax+0x8]; pop esi; ret 0x4` for the hit path and `mov eax, esi; pop esi; ret 0x4` for the miss path.
 */

#include "je_common.h"

struct CGamePropertyNode {
    uint32_t m_nReserved0;
    uint32_t m_nReserved4;
    int32_t m_nValue;
};

class CGamePropertyMap {
public:
    CGamePropertyNode* FindNode(uint32_t nKey);
};

class CGameEntity {
public:
    unsigned char m_aHeader[0x678];
    CGamePropertyMap m_mapProperties;

    int32_t GetPropertyInt(uint32_t nKey);
};

int32_t CGameEntity::GetPropertyInt(uint32_t nKey) {
    int32_t nResult = -1;
    CGamePropertyNode* pNode = m_mapProperties.FindNode(nKey);
    if (pNode) {
        nResult = pNode->m_nValue;
    }
    return nResult;
}
