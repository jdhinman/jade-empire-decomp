// Function: je_game_0068fe70
// Address:  0x0068fe70 (195 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:47:17.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068fe70
/*
 * Notes:
 * CSpawnPoolManager::SpawnProjectileEffect (0x0068fe70, 195 bytes) allocates a projectile entry from the 10-slot projectile pool at offset +0x11ac8 (entry stride 0x138) and initializes it from the spawn definition table at +0x20974.
 * 
 * Parameters:
 * - this (ecx): CSpawnPoolManager holding m_aPool[10] (+0x11ac8, stride 0x138 = 39*8), m_nNextPoolSlot (+0x126f8), m_pDefinitions (+0x20974, stride 0x84 = 33*4), and m_nDefinitionCount (+0x20978).
 * - int nDefIndex ([esp+0x4]): Definition index; rejected when <= -1 or >= m_nDefinitionCount.
 * - int nArg2, nArg3, nArg4 ([esp+0x8..0x10]): Initialization arguments forwarded to CProjectilePoolEntry::InitializeProjectile (0x00687590).
 * 
 * Algorithm and side effects:
 * 1. Validates nDefIndex > -1 and nDefIndex < m_nDefinitionCount; returns NULL if invalid.
 * 2. Calls FindFreePoolSlot (0x0068e3f0) with (m_aPool, 10, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot). Returns NULL if no slot is free (-1).
 * 3. Resolves pEntry = &m_aPool[nSlot], populates pEntry->m_szEffectName (+0xdc) and pEntry->m_szModelName (+0x6c) via CExoString::CStr (0x00653f10) from m_pDefinitions[nDefIndex], invokes pEntry->InitializeProjectile(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4), and returns pEntry.
 * 
 * Compiler notes:
 * Matches the exact 0x138 (39*8) shift-add-sub scaling and 0x84 (33*4) definition scaling across all 67 instructions cleanly.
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

class CProjectilePoolEntry {
public:
    unsigned char m_pad00[0x6c];
    const char* m_szModelName;
    unsigned char m_pad70[0x6c];
    const char* m_szEffectName;
    unsigned char m_padE0[0x58];

    void InitializeProjectile(SSpawnDefinition* pDef, int nArg2, int nArg3, int nArg4);
};

class CSpawnPoolManager {
public:
    unsigned char m_pad00[0x11ac8];
    CProjectilePoolEntry m_aPool[10];
    int m_nNextPoolSlot;
    unsigned char m_pad126FC[0xe278];
    SSpawnDefinition* m_pDefinitions;
    int m_nDefinitionCount;

    int FindFreePoolSlot(CProjectilePoolEntry* pPool, int nPoolSize, CProjectilePoolEntry* pHint, int* pNextSlot);
    CProjectilePoolEntry* SpawnProjectileEffect(int nDefIndex, int nArg2, int nArg3, int nArg4);
};

CProjectilePoolEntry* CSpawnPoolManager::SpawnProjectileEffect(int nDefIndex, int nArg2, int nArg3, int nArg4) {
    if (nDefIndex <= -1 || nDefIndex >= m_nDefinitionCount) {
        return 0;
    }

    int nSlot = FindFreePoolSlot(m_aPool, 10, &m_aPool[m_nNextPoolSlot], &m_nNextPoolSlot);
    if (nSlot == -1) {
        return 0;
    }

    CProjectilePoolEntry* pEntry = &m_aPool[nSlot];
    pEntry->m_szEffectName = m_pDefinitions[nDefIndex].m_sEffectName.CStr();
    pEntry->m_szModelName = m_pDefinitions[nDefIndex].m_sModelName.CStr();
    pEntry->InitializeProjectile(&m_pDefinitions[nDefIndex], nArg2, nArg3, nArg4);
    return pEntry;
}
