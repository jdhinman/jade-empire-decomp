// Function: je_game_0068fda0
// Address:  0x0068fda0 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:17:09.380Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068fda0
/*
 * Notes:
 * Member function CSpawnPoolManager::SpawnFromTemplate(int nTemplateIndex, int nParam1, int nParam2, int nParam3) in the gameplay entity/VFX spawn-pool subsystem (0x0068fda0, 201 bytes, __thiscall, 0-byte local frame, /G7 tuning).
 * 
 * Role and Algorithm:
 * Allocates and initializes a 0x118-byte (280-byte) CSpawnSlot from the 70-entry fixed pool m_aSlots[70] starting at offset 0x6CF0 (hint index m_nNextSlotHint at offset 0xB980), using template metadata from m_pTemplates[nTemplateIndex] (array pointer at 0x20974, count at 0x20978, 0x84-byte = 132-byte SSpawnTemplate stride).
 * 1. Validates nTemplateIndex > -1 and nTemplateIndex < m_nTemplateCount; returns NULL if out of range.
 * 2. Searches for a free slot via FindFreeSlot(m_aSlots, 70, &m_aSlots[m_nNextSlotHint], &m_nNextSlotHint) (0x0068e3f0); returns NULL if the pool is full (-1).
 * 3. Rolls two randomized per-instance parameters via CRandomRange::RollValue (0x00653f10): template offset +0x2C stored into slot offset +0xDC (m_nSecondaryRoll), and template offset +0x20 stored into slot offset +0x6C (m_nPrimaryRoll).
 * 4. Initializes the slot via pSlot->Initialize(&m_pTemplates[nTemplateIndex], nParam1, nParam2, nParam3) (0x006881d0) and returns pSlot.
 * 
 * Compiler Codegen Notes:
 * Using nTemplateIndex <= -1 and caching CSpawnSlot* pSlot = &m_aSlots[nSlot] matches the exact cmp ebp, -1 / jle guard and Pentium 4 /G7 shift-add stride expansions for 0x118 (7*5*8) and 0x84 ((32+1)*4).
 */

class CRandomRange {
public:
    int RollValue();
};

struct SSpawnTemplate {
    unsigned char m_pad00[0x20];
    CRandomRange m_PrimaryRange;
    unsigned char m_pad21[0xb];
    CRandomRange m_SecondaryRange;
    unsigned char m_pad2D[0x57];
};

class CSpawnSlot {
public:
    unsigned char m_pad00[0x6c];
    int m_nPrimaryRoll;
    unsigned char m_pad70[0x6c];
    int m_nSecondaryRoll;
    unsigned char m_padE0[0x38];

    void Initialize(SSpawnTemplate* pTemplate, int nParam1, int nParam2, int nParam3);
};

class CSpawnPoolManager {
public:
    unsigned char m_pad00[0x6cf0];
    CSpawnSlot m_aSlots[70];
    int m_nNextSlotHint;
    unsigned char m_padB984[0x14ff0];
    SSpawnTemplate* m_pTemplates;
    int m_nTemplateCount;

    int FindFreeSlot(CSpawnSlot* pPool, int nPoolSize, CSpawnSlot* pStartSlot, int* pHint);
    CSpawnSlot* SpawnFromTemplate(int nTemplateIndex, int nParam1, int nParam2, int nParam3);
};

CSpawnSlot* CSpawnPoolManager::SpawnFromTemplate(int nTemplateIndex, int nParam1, int nParam2, int nParam3) {
    if (nTemplateIndex <= -1 || nTemplateIndex >= m_nTemplateCount) {
        return 0;
    }

    int nSlot = FindFreeSlot(m_aSlots, 70, &m_aSlots[m_nNextSlotHint], &m_nNextSlotHint);
    if (nSlot == -1) {
        return 0;
    }

    CSpawnSlot* pSlot = &m_aSlots[nSlot];
    pSlot->m_nSecondaryRoll = m_pTemplates[nTemplateIndex].m_SecondaryRange.RollValue();
    pSlot->m_nPrimaryRoll = m_pTemplates[nTemplateIndex].m_PrimaryRange.RollValue();
    pSlot->Initialize(&m_pTemplates[nTemplateIndex], nParam1, nParam2, nParam3);
    return pSlot;
}
