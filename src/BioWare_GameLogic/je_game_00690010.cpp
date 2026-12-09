// Function: je_game_00690010
// Address:  0x00690010 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:49:14.045Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00690010
/*
 * Notes:
 * CSpawnPoolManager::SpawnAreaEffect allocates and initializes a pooled visual effect instance from the 30-slot area-effect pool (m_aPool at +0x16cdc, element stride 0xf4 bytes, next-slot hint m_nNextPoolSlot at +0x18974) using the SSpawnDefinition table at m_pDefinitions (+0x20974, stride 0x84 bytes, count m_nDefinitionCount at +0x20978).
 * 
 * It validates that nDefIndex lies within [0, m_nDefinitionCount), returning null if out of range. It then searches for a free slot via FindFreePoolSlot(m_aPool, 30, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot), returning null if the pool is exhausted (slot == -1). For the acquired entry pEntry = &m_aPool[nSlot], it populates pEntry->m_szEffectName (+0xdc) and pEntry->m_szModelName (+0x6c) from the corresponding CExoString::CStr() fields at definition offsets +0x2c and +0x20, calls pEntry->InitializeEffect(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4), records the definition back-pointer in pEntry->m_pDefinition (+0xec), and returns pEntry. Indexing m_pDefinitions[nDefIndex] directly for each field reproduces MSVC 7.1's exact shift-add stride arithmetic (x*0x84 and x*0xf4).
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

class CPoolEffectEntry {
public:
    unsigned char m_pad00[0x6c];
    const char* m_szModelName;
    unsigned char m_pad70[0x6c];
    const char* m_szEffectName;
    unsigned char m_padE0[0xc];
    SSpawnDefinition* m_pDefinition;
    unsigned char m_padF0[0x4];

    void InitializeEffect(SSpawnDefinition* pDef, int nArg2, int nArg3, int nArg4);
};

class CSpawnPoolManager {
public:
    unsigned char m_pad00[0x16cdc];
    CPoolEffectEntry m_aPool[30];
    int m_nNextPoolSlot;
    unsigned char m_pad18978[0x7ffc];
    SSpawnDefinition* m_pDefinitions;
    int m_nDefinitionCount;

    int FindFreePoolSlot(CPoolEffectEntry* pPool, int nPoolSize, CPoolEffectEntry* pHint, int* pNextSlot);
    CPoolEffectEntry* SpawnAreaEffect(int nDefIndex, int nArg2, int nArg3, int nArg4);
};

CPoolEffectEntry* CSpawnPoolManager::SpawnAreaEffect(int nDefIndex, int nArg2, int nArg3, int nArg4) {
    if (nDefIndex <= -1 || nDefIndex >= m_nDefinitionCount) {
        return 0;
    }

    int nSlot = FindFreePoolSlot(m_aPool, 30, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot);
    if (nSlot == -1) {
        return 0;
    }

    CPoolEffectEntry* pEntry = &m_aPool[nSlot];
    pEntry->m_szEffectName = m_pDefinitions[nDefIndex].m_sEffectName.CStr();
    pEntry->m_szModelName = m_pDefinitions[nDefIndex].m_sModelName.CStr();
    pEntry->InitializeEffect(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4);
    pEntry->m_pDefinition = &m_pDefinitions[nDefIndex];
    return pEntry;
}
