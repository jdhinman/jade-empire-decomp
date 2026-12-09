// Function: je_game_0068fc10
// Address:  0x0068fc10 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:51:08.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068fc10
/*
 * Notes:
 * Allocates a free entry from a fixed 50-slot object spawn pool, copies model and effect string pointers from the indexed spawn definition, initializes the entry, and returns a pointer to the spawned pool entry.
 * 
 * Subsystem & Role:
 * Part of the gameplay minigame/entity pool manager (`CSpawnPoolManager::SpawnFromDefinition`). Instantiates pooled actors from a preloaded array of `SSpawnDefinition` templates without per-spawn heap allocation.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CSpawnPoolManager*` containing:
 *   - `+0x1a398`: `CSpawnPoolEntry m_aPool[50]` (stride `0x104` = 260 bytes; each entry holds `const char* m_szModelName` at `+0x6c` and `const char* m_szEffectName` at `+0xdc`)
 *   - `+0x1d660`: `int m_nNextPoolSlot` (round-robin hint index right after `m_aPool`)
 *   - `+0x20974`: `SSpawnDefinition* m_pDefinitions` (stride `0x84` = 132 bytes; `CExoString m_sModelName` at `+0x20`, `CExoString m_sEffectName` at `+0x2c`)
 *   - `+0x20978`: `int m_nDefinitionCount`
 * - `nDefIndex` (`int`), `nArg2`, `nArg3`, `nArg4` (`int`): definition index and spawn parameters forwarded to `InitializeFromDefinition` (`0x686af0`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns NULL if `nDefIndex == -1` or `nDefIndex >= m_nDefinitionCount`.
 * 2. Calls `FindFreePoolSlot(m_aPool, 50, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot)` (`0x68e3f0`); returns NULL if it returns `-1`.
 * 3. Selects `pEntry = &m_aPool[nSlot]`, assigns `m_szEffectName` and `m_szModelName` via `CExoString::CStr()` (`0x653f10`) from `m_pDefinitions[nDefIndex]`, calls `pEntry->InitializeFromDefinition(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4)`, and returns `pEntry`.
 * 
 * Edge Cases & Invariants:
 * - Returns NULL cleanly when the definition index is invalid (`-1` or out of upper bound) or all 50 pool slots are occupied.
 * 
 * Compiler Codegen:
 * MSVC 7.1 lowers `nSlot * 0x104` to `((nSlot << 6) + nSlot) * 4` and `nDefIndex * 0x84` to `((nDefIndex << 5) + nDefIndex) * 4`, caching `pEntry` in `ebx` across the three member calls.
 */

struct CExoStringStub {
    char* m_sString;
    unsigned int m_nBufferLength;

    const char* CStr();
};

struct SSpawnDefinition {
    unsigned char m_pad00[0x20];
    CExoStringStub m_sModelName;
    unsigned char m_pad28[0x4];
    CExoStringStub m_sEffectName;
    unsigned char m_pad34[0x50];
};

class CSpawnPoolEntry {
public:
    unsigned char m_pad00[0x6c];
    const char* m_szModelName;
    unsigned char m_pad70[0x6c];
    const char* m_szEffectName;
    unsigned char m_padE0[0x24];

    void InitializeFromDefinition(SSpawnDefinition* pDef, int nArg2, int nArg3, int nArg4);
};

class CSpawnPoolManager {
public:
    unsigned char m_pad00[0x1a398];
    CSpawnPoolEntry m_aPool[50];
    int m_nNextPoolSlot;
    unsigned char m_pad1D664[0x3310];
    SSpawnDefinition* m_pDefinitions;
    int m_nDefinitionCount;

    int FindFreePoolSlot(CSpawnPoolEntry* pPool, int nPoolSize, CSpawnPoolEntry* pHint, int* pNextSlot);
    CSpawnPoolEntry* SpawnFromDefinition(int nDefIndex, int nArg2, int nArg3, int nArg4);
};

CSpawnPoolEntry* CSpawnPoolManager::SpawnFromDefinition(int nDefIndex, int nArg2, int nArg3, int nArg4) {
    if (nDefIndex == -1 || nDefIndex >= m_nDefinitionCount) {
        return 0;
    }

    int nSlot = FindFreePoolSlot(m_aPool, 50, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot);
    if (nSlot == -1) {
        return 0;
    }

    CSpawnPoolEntry* pEntry = &m_aPool[nSlot];
    pEntry->m_szEffectName = m_pDefinitions[nDefIndex].m_sEffectName.CStr();
    pEntry->m_szModelName = m_pDefinitions[nDefIndex].m_sModelName.CStr();
    pEntry->InitializeFromDefinition(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4);
    return pEntry;
}
