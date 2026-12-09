// Function: je_game_006900e0
// Address:  0x006900e0 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:47:33.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006900e0
/*
 * Notes:
 * CSpawnPoolManager::SpawnBeamEffect (0x006900e0, 195 bytes) allocates a beam/effect entry from the 20-slot pool at offset +0x156a8 (entry stride 0x11c) and initializes it from the spawn definition table at +0x20974.
 * 
 * Parameters:
 * - this (ecx): CSpawnPoolManager holding m_aPool[20] (+0x156a8, stride 0x11c = 71*4), m_nNextPoolSlot (+0x16cd8), m_pDefinitions (+0x20974, stride 0x84 = 33*4), and m_nDefinitionCount (+0x20978).
 * - int nDefIndex ([esp+0x4]): Definition index; rejected when <= -1 or >= m_nDefinitionCount.
 * - int nArg2, nArg3, nArg4 ([esp+0x8..0x10]): Initialization arguments forwarded to CBeamPoolEntry::InitializeBeam (0x006885c0).
 * 
 * Algorithm and side effects:
 * 1. Validates nDefIndex > -1 and nDefIndex < m_nDefinitionCount; returns NULL if invalid.
 * 2. Calls FindFreePoolSlot (0x0068e3f0) with (m_aPool, 20, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot). Returns NULL if no slot is free (-1).
 * 3. Resolves pEntry = &m_aPool[nSlot], populates pEntry->m_szEffectName (+0xdc) and pEntry->m_szModelName (+0x6c) via CExoString::CStr (0x00653f10) from m_pDefinitions[nDefIndex], invokes pEntry->InitializeBeam(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4), and returns pEntry.
 * 
 * Compiler notes:
 * Exact twin of SpawnProjectileEffect (0x0068fe70) with 20-slot pool at +0x156a8 and 0x11c (71*4) entry stride, matching all 67 instructions cleanly.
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

class CBeamPoolEntry {
public:
    unsigned char m_pad00[0x6c];
    const char* m_szModelName;
    unsigned char m_pad70[0x6c];
    const char* m_szEffectName;
    unsigned char m_padE0[0x3c];

    void InitializeBeam(SSpawnDefinition* pDef, int nArg2, int nArg3, int nArg4);
};

class CSpawnPoolManager {
public:
    unsigned char m_pad00[0x156a8];
    CBeamPoolEntry m_aPool[20];
    int m_nNextPoolSlot;
    unsigned char m_pad16CDC[0x9c98];
    SSpawnDefinition* m_pDefinitions;
    int m_nDefinitionCount;

    int FindFreePoolSlot(CBeamPoolEntry* pPool, int nPoolSize, CBeamPoolEntry* pHint, int* pNextSlot);
    CBeamPoolEntry* SpawnBeamEffect(int nDefIndex, int nArg2, int nArg3, int nArg4);
};

CBeamPoolEntry* CSpawnPoolManager::SpawnBeamEffect(int nDefIndex, int nArg2, int nArg3, int nArg4) {
    if (nDefIndex <= -1 || nDefIndex >= m_nDefinitionCount) {
        return 0;
    }

    int nSlot = FindFreePoolSlot(m_aPool, 20, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot);
    if (nSlot == -1) {
        return 0;
    }

    CBeamPoolEntry* pEntry = &m_aPool[nSlot];
    pEntry->m_szEffectName = m_pDefinitions[nDefIndex].m_sEffectName.CStr();
    pEntry->m_szModelName = m_pDefinitions[nDefIndex].m_sModelName.CStr();
    pEntry->InitializeBeam(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4);
    return pEntry;
}
