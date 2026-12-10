// Function: je_crt_0046a570
// Address:  0x0046a570 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:03:49.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046a570
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora rules/style table lookup subsystem (`CCombatStyleTable::GetEntry` in `Engine_Runtime_CRT.cpp`). Resolves a 204-byte (`0xCC`) table entry by zero-based index, transparently supporting chained override tables layered on top of the engine's global base table.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CCombatStyleTable*` in `ecx`; `nIndex` (`int`) on stack (`ret 0x4`).
 * - `+0x00` (`m_pEntries`): contiguous array of `0xCC`-byte (`204`-byte) entries.
 * - `+0x04` (`m_nEntryCount`, `int`): number of entries in this table.
 * - `+0x0c` (`m_bIsOverrideTable`, `int`): non-zero if indices below the base table count redirect to `g_pGameEngine->m_pServerRules->m_pTableHolder->m_pBaseTable` (`g_pGameEngine` at `0x76c924` -> `+0xac` -> `+0xc` -> `+0x54`).
 * - Fallback static storage: guard `0x76c7d0` and default `0xCC`-byte entry `0x76c7d8`.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bIsOverrideTable != 0`, loads `pBase` and `nBaseCount = pBase->m_nEntryCount` once, then loops while `pTable->m_bIsOverrideTable != 0`: if `nIndex >= nBaseCount`, returns `&pTable->m_pEntries[nIndex - nBaseCount]`; otherwise steps `pTable = pBase`.
 * 2. On the resolved non-override table, checks `nIndex < 0 || nIndex >= pTable->m_nEntryCount`. Out-of-bounds indices initialize the one-time guard at `0x76c7d0` if zero and return the static fallback entry at `0x76c7d8`.
 * 3. Valid indices return `&pTable->m_pEntries[nIndex]`.
 * 
 * Modding & Codegen Notes:
 * Override tables allow module-specific or modded data tables to extend base rows without overwriting the core table; indices `>= nBaseCount` map directly into the override array. MSVC 7.1 decomposes `nIndex * 204` into `((n << 4) + n) * 3 * 4` using shift/add and two `lea` instructions.
 */

struct CCombatStyleEntry {
    unsigned char m_aData[0xCC];
};

class CCombatStyleTable {
public:
    CCombatStyleEntry* m_pEntries;
    int m_nEntryCount;
    int m_nReserved;
    int m_bIsOverrideTable;

    CCombatStyleEntry* GetEntry(int nIndex);
};

class CRulesTableHolder {
public:
    unsigned char m_pad00[0x54];
    CCombatStyleTable* m_pBaseTable;
};

class CServerRulesData {
public:
    unsigned char m_pad00[0xC];
    CRulesTableHolder* m_pTableHolder;
};

class CGameEngine {
public:
    unsigned char m_pad00[0xAC];
    CServerRulesData* m_pServerRules;
};

extern CGameEngine* g_pGameEngine;

static int s_bDefaultStyleInitialized = 0;
static CCombatStyleEntry s_oDefaultStyleEntry;

CCombatStyleEntry* CCombatStyleTable::GetEntry(int nIndex) {
    if (m_bIsOverrideTable != 0) {
        int nBaseCount = g_pGameEngine->m_pServerRules->m_pTableHolder->m_pBaseTable->m_nEntryCount;
        if (nIndex >= nBaseCount) {
            return &m_pEntries[nIndex - nBaseCount];
        }
        return g_pGameEngine->m_pServerRules->m_pTableHolder->m_pBaseTable->GetEntry(nIndex);
    }
    if (nIndex < 0 || nIndex >= m_nEntryCount) {
        if (s_bDefaultStyleInitialized == 0) {
            s_bDefaultStyleInitialized = 1;
        }
        return &s_oDefaultStyleEntry;
    }
    return &m_pEntries[nIndex];
}
