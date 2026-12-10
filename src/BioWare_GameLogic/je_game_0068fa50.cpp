// Function: je_game_0068fa50
// Address:  0x0068fa50 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:48:23.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068fa50
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Fixed-Capacity Entity Pool Manager (BioWare_GameLogic.cpp).
 * Role: CGameEntityPoolC::AcquireEntry(int nArg1, int nArg2, int nArg3, int nArg4) allocates a free slot from the 30-element fixed-size pool embedded at +0xf274 and initializes that slot's 344-byte entry object.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGameEntityPoolC* manager instance.
 * - +0xf274: CPoolEntryC m_aEntries[30] (each element is 0x158 = 344 bytes; total array size 0x2850 bytes).
 * - +0x11ac4: int m_nNextIndex (rolling hint index immediately following m_aEntries[30], since 0xf274 + 30 * 0x158 = 0x11ac4).
 * - nArg1..nArg4: four initialization parameters forwarded to CPoolEntryC::Setup (0x68b200) on the allocated entry.
 * 
 * Algorithm & Side Effects:
 * 1. Calls AllocateSlot(m_aEntries, 30, &m_aEntries[m_nNextIndex], &m_nNextIndex) (0x68e3f0) to reserve a free slot in the 30-entry ring buffer and update m_nNextIndex.
 * 2. If AllocateSlot returns -1 (pool exhausted), returns 0 immediately without altering any pool slot.
 * 3. Otherwise indexes m_aEntries[nSlot] (stride 344 bytes) and invokes Setup(nArg1, nArg2, nArg3, nArg4), propagating its return value.
 * 
 * Edge Cases & Modding Notes:
 * - Hard limit of 30 simultaneous active entries in this pool; exceeding 30 returns 0 cleanly.
 * - Sibling of 0x68fad0 (10x 220-byte entries at +0x19afc) and 0x690230 (20x 220-byte entries at +0x1f300) sharing the same AllocateSlot helper at 0x68e3f0.
 * - Compiler codegen: MSVC 7.1 decomposes stride 344 (43 * 8) via ((3x*4 - x)*4 - x)*8 and emits je to the tail xor eax,eax; pop esi; ret 0x10 epilogue for if (nSlot != -1), matching all 43 instructions verbatim.
 */

class CPoolEntryC {
public:
    unsigned char m_data[0x158];

    int Setup(int nArg1, int nArg2, int nArg3, int nArg4);
};

class CGameEntityPoolC {
public:
    unsigned char m_pad00[0xf274];
    CPoolEntryC m_aEntries[30];
    int m_nNextIndex;

    int AllocateSlot(CPoolEntryC* pArray, int nCapacity, CPoolEntryC* pHint, int* pNextIndex);
    int AcquireEntry(int nArg1, int nArg2, int nArg3, int nArg4);
};

int CGameEntityPoolC::AcquireEntry(int nArg1, int nArg2, int nArg3, int nArg4) {
    int nSlot = AllocateSlot(m_aEntries, 30, &m_aEntries[m_nNextIndex], &m_nNextIndex);
    if (nSlot != -1) {
        return m_aEntries[nSlot].Setup(nArg1, nArg2, nArg3, nArg4);
    }
    return 0;
}
