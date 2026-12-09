// Function: je_game_0068fcd0
// Address:  0x0068fcd0 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:28:37.915Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068fcd0
/*
 * Notes:
 * CSpawnPoolManager::SpawnSecondaryEffect (0x0068fcd0, 193 bytes) allocates an entry from the 30-slot secondary spawn pool at offset +0x1d664 and initializes it from the spawn definition table at +0x20974.
 * 
 * Parameters:
 * - this (ecx): CSpawnPoolManager holding the 30-entry CSpawnPoolEntry array m_aPool (+0x1d664, stride 0xf4), next-slot hint m_nNextPoolSlot (+0x1f2fc), definition array m_pDefinitions (+0x20974, stride 0x84), and m_nDefinitionCount (+0x20978).
 * - int nDefIndex ([esp+0x4]): Index into m_pDefinitions; rejected if equal to -1 or >= m_nDefinitionCount.
 * - int nArg2, nArg3, nArg4 ([esp+0x8..0x10]): Initialization arguments forwarded to CSpawnPoolEntry::InitializeFromDefinition (0x00686720).
 * 
 * Algorithm and side effects:
 * 1. Validates nDefIndex != -1 and nDefIndex < m_nDefinitionCount; returns NULL otherwise.
 * 2. Calls FindFreePoolSlot (0x0068e3f0) with (m_aPool, 30, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot). Returns NULL if no free slot is available (-1).
 * 3. Resolves pEntry = &m_aPool[nSlot], caches CStr() pointers (0x00653f10) for m_sEffectName (+0x2c -> pEntry+0xdc) and m_sModelName (+0x20 -> pEntry+0x6c) from m_pDefinitions[nDefIndex], invokes pEntry->InitializeFromDefinition(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4), and returns pEntry.
 * 
 * Compiler notes:
 * Exact sibling of SpawnPrimaryEffect (0x0068fb40) and SpawnTertiaryEffect (0x0068ff40) differing only in pool offset (+0x1d664) and capacity (30), matching all 65 instructions on first compile.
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
    unsigned char m_padE0[0x14];

    void InitializeFromDefinition(SSpawnDefinition* pDef, int nArg2, int nArg3, int nArg4);
};

class CSpawnPoolManager {
public:
    unsigned char m_pad00[0x1d664];
    CSpawnPoolEntry m_aPool[30];
    int m_nNextPoolSlot;
    unsigned char m_pad1F300[0x1674];
    SSpawnDefinition* m_pDefinitions;
    int m_nDefinitionCount;

    int FindFreePoolSlot(CSpawnPoolEntry* pPool, int nPoolSize, CSpawnPoolEntry* pHint, int* pNextSlot);
    CSpawnPoolEntry* SpawnSecondaryEffect(int nDefIndex, int nArg2, int nArg3, int nArg4);
};

CSpawnPoolEntry* CSpawnPoolManager::SpawnSecondaryEffect(int nDefIndex, int nArg2, int nArg3, int nArg4) {
    if (nDefIndex == -1 || nDefIndex >= m_nDefinitionCount) {
        return 0;
    }

    int nSlot = FindFreePoolSlot(m_aPool, 30, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot);
    if (nSlot == -1) {
        return 0;
    }

    CSpawnPoolEntry* pEntry = &m_aPool[nSlot];
    pEntry->m_szEffectName = m_pDefinitions[nDefIndex].m_sEffectName.CStr();
    pEntry->m_szModelName = m_pDefinitions[nDefIndex].m_sModelName.CStr();
    pEntry->InitializeFromDefinition(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4);
    return pEntry;
}
