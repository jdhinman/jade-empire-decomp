// Function: je_game_006901b0
// Address:  0x006901b0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:38:55.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006901b0
/*
 * Notes:
 * CMinigameEntityPoolE::SpawnEntry (0x006901b0, 115 B) in BioWare_GameLogic.cpp allocates a slot from a fixed 20-entry minigame entity pool (0xe0 bytes per entry) and initializes the newly acquired entry using the shared minigame world-state block.
 * 
 * Parameters & Key Struct Offsets (CMinigameEntityPoolE):
 * - this (ECX -> ESI): minigame manager/pool container.
 * - nArg0, nArg1, nArg2 (int, [esp+4..0xc]): initialization parameters forwarded to CMinigameEntryE::InitEntry (0x00687bb0).
 * - +0x18978 (CMinigameEntryE m_aEntries[20]): fixed array of 20 entries, each 0xe0 (224) bytes (stride computed via (idx*8 - idx) << 5).
 * - +0x19af8 (int m_nActiveCount): current active slot count (0x18978 + 20 * 0xe0 = 0x19af8).
 * - +0x20974 (CMinigameWorldState* m_pWorldState): pointer whose +0x1398 shared state sub-block is passed as the first argument to InitEntry.
 * 
 * Algorithm & Side Effects:
 * - Calls AllocatePoolSlot (0x0068e3f0) with (m_aEntries, 0x14, &m_aEntries[m_nActiveCount], &m_nActiveCount) to claim a free entry index.
 * - If allocation fails (returns -1), returns 0 immediately without touching the pool.
 * - Otherwise computes &m_aEntries[nIndex] and delegates to CMinigameEntryE::InitEntry(m_pWorldState->m_sharedBlock, nArg0, nArg1, nArg2), returning its result.
 * 
 * Compiler Codegen & Modding Notes:
 * - Matching the exact 0xe0-byte element stride makes MSVC 7.1 emit lea ecx, [eax*8]; sub ecx, eax; shl ecx, 5 for both pool slot addressing calculations across all 36 instructions.
 * - Modders raising the 20-entity pool cap for the flyer minigame must expand m_aEntries, update the 0x14 capacity literal here, and adjust downstream offsets past +0x19af8.
 */

struct CMinigameEntryE {
    unsigned char m_data[0xe0];

    int InitEntry(void* pSharedState, int nArg0, int nArg1, int nArg2);
};

struct CMinigameWorldState {
    unsigned char m_pad00[0x1398];
    unsigned char m_sharedBlock[4];
};

class CMinigameEntityPoolE {
public:
    unsigned char m_pad00[0x18978];
    CMinigameEntryE m_aEntries[0x14];
    int m_nActiveCount;
    unsigned char m_pad19afc[0x6e78];
    CMinigameWorldState* m_pWorldState;

    int AllocatePoolSlot(CMinigameEntryE* pPool, int nMaxCount, CMinigameEntryE* pNextSlot, int* pCount);
    int SpawnEntry(int nArg0, int nArg1, int nArg2);
};

int CMinigameEntityPoolE::SpawnEntry(int nArg0, int nArg1, int nArg2) {
    int nIndex = AllocatePoolSlot(m_aEntries, 0x14, &m_aEntries[m_nActiveCount], &m_nActiveCount);
    if (nIndex != -1) {
        return m_aEntries[nIndex].InitEntry(m_pWorldState->m_sharedBlock, nArg0, nArg1, nArg2);
    }
    return 0;
}
