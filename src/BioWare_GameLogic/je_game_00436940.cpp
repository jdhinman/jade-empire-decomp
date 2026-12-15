// Function: je_game_00436940
// Address:  0x00436940 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:44:40.335Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00436940
/*
 * Notes:
 * CCombatController::GetStyleProperty(int32_t nPropertyId, uint32_t nStyleIndex) queries a 32-bit combat-style property value by property ID and style slot index from the controller's style manager (BioWare_GameLogic.cpp, VA 0x00436940, 76 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CCombatController` instance:
 *   - `+0x0c` (`CCombatStyleManager* m_pStyleManager`): pointer to the combat style manager table.
 * - `CCombatStyleManager`:
 *   - `+0x4c` (`CCombatStyleSlot* m_pSlots`): array of 188-byte (`0xbc`) style slots, each holding `CCombatStyleData* m_pStyle` at `+0x00`.
 *   - `+0x50` (`uint32_t m_nNumSlots`): number of valid style slots (unsigned bounds check `jae`).
 * - `CCombatStyleData`:
 *   - `+0x0c` (`CStylePropertyTable* m_pPropertyTable`): property table queried via `GetProperty(int32_t)` (VA 0x0046a570), returning a `CStyleProperty*` with `int32_t m_nValue` at `+0x50`.
 * - `nPropertyId` (`[esp+0x4]`, `int32_t`): property key forwarded to `GetProperty`.
 * - `nStyleIndex` (`[esp+0x8]`, `uint32_t`): zero-based style slot index.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `m_pStyleManager->HasStyle(nStyleIndex)` (`nStyleIndex < m_nNumSlots && m_pSlots[nStyleIndex].m_pStyle != NULL`); returns `0` if invalid or empty.
 * 2. Fetches the style's property table via `m_pStyleManager->GetStyleTable(nStyleIndex)` (which inlines `GetStyle(nStyleIndex)` and reads `pStyle->m_pPropertyTable`).
 * 3. Calls `GetProperty(nPropertyId)` (VA 0x0046a570) and returns `pProp->m_nValue` (`+0x50`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` computes the 188-byte (`0xbc`) slot stride via `lea eax, [ecx+ecx*2]; shl eax, 4; sub eax, ecx; add eax, eax; add eax, eax` (`(48 - 1) * 4 = 188`). Splitting `HasStyle` and `GetStyleTable` emits a direct `cmp DWORD PTR [eax+esi], 0` without a redundant `mov/test` and keeps the second inlined `GetStyle` joined at `xor eax, eax; mov eax, [eax+0xc]` without tail-duplicating the `GetProperty` call.
 */

#include "je_common.h"

struct CStyleProperty {
    unsigned char m_pad00[0x50];
    int32_t m_nValue;
};

class CStylePropertyTable {
public:
    CStyleProperty* GetProperty(int32_t nPropertyId);
};

struct CCombatStyleData {
    unsigned char m_pad00[0xc];
    CStylePropertyTable* m_pPropertyTable;
};

struct CCombatStyleSlot {
    CCombatStyleData* m_pStyle;
    unsigned char m_pad04[0xb8];
};

class CCombatStyleManager {
public:
    unsigned char m_pad00[0x4c];
    CCombatStyleSlot* m_pSlots;
    uint32_t m_nNumSlots;

    bool HasStyle(uint32_t nIndex) {
        return nIndex < m_nNumSlots && m_pSlots[nIndex].m_pStyle != 0;
    }

    CCombatStyleData* GetStyle(uint32_t nIndex) {
        return (nIndex < m_nNumSlots) ? m_pSlots[nIndex].m_pStyle : 0;
    }

    CStylePropertyTable* GetStyleTable(uint32_t nIndex) {
        CCombatStyleData* pStyle = GetStyle(nIndex);
        return pStyle->m_pPropertyTable;
    }
};

class CCombatController {
public:
    unsigned char m_pad00[0xc];
    CCombatStyleManager* m_pStyleManager;

    int32_t GetStyleProperty(int32_t nPropertyId, uint32_t nStyleIndex);
};

int32_t CCombatController::GetStyleProperty(int32_t nPropertyId, uint32_t nStyleIndex) {
    if (m_pStyleManager->HasStyle(nStyleIndex)) {
        return m_pStyleManager->GetStyleTable(nStyleIndex)->GetProperty(nPropertyId)->m_nValue;
    }
    return 0;
}
