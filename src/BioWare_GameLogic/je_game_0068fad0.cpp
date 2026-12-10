// Function: je_game_0068fad0
// Address:  0x0068fad0 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:29:42.231Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068fad0
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Fixed-Capacity Entity Pool Manager (BioWare_GameLogic.cpp).
 * Role: CGameEntityPoolA::AcquireEntry(int nArg1, int nArg2, int nArg3) allocates a free slot from the 10-element fixed-size pool embedded at +0x19afc and initializes that slot's 220-byte entry object.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGameEntityPoolA* (large simulation/AI/effect manager instance).
 * - +0x19afc: CPoolEntryA m_aEntries[10] (each element is 0xdc = 220 bytes; total array size 0x898 bytes).
 * - +0x1a394: int m_nNextIndex (rolling hint index immediately following m_aEntries[10], since 0x19afc + 10 * 0xdc = 0x1a394).
 * - nArg1, nArg2, nArg3: initialization arguments forwarded to CPoolEntryA::Setup on the allocated slot.
 * 
 * Algorithm & Side Effects:
 * 1. Calls AllocateSlot(m_aEntries, 10, &m_aEntries[m_nNextIndex], &m_nNextIndex) to find and reserve a free slot in the 10-element ring pool, advancing the next-index hint.
 * 2. If AllocateSlot returns -1 (pool exhausted), returns 0 without modifying any entry.
 * 3. Otherwise indexes m_aEntries[nSlot] (stride 220 bytes) and calls Setup(nArg1, nArg2, nArg3), returning its result.
 * 
 * Edge Cases & Modding Notes:
 * - Hard cap of 10 simultaneous active entries in this pool; exceeding the cap silently fails by returning 0.
 * - Sibling function at 0x690230 implements the exact same pattern for a 20-element 220-byte pool at +0x1f300.
 * - Compiler codegen: MSVC 7.1 computes the 220-byte stride (55 * 4) via shift-and-subtract (8x - x -> *8 - x -> *4) and emits je to the tail return 0 block when written as if (nSlot != -1).
 */

class CPoolEntryA {
public:
    unsigned char m_data[0xdc];

    int Setup(int nArg1, int nArg2, int nArg3);
};

class CGameEntityPoolA {
public:
    unsigned char m_pad00[0x19afc];
    CPoolEntryA m_aEntries[10];
    int m_nNextIndex;

    int AllocateSlot(CPoolEntryA* pArray, int nCapacity, CPoolEntryA* pHint, int* pNextIndex);
    int AcquireEntry(int nArg1, int nArg2, int nArg3);
};

int CGameEntityPoolA::AcquireEntry(int nArg1, int nArg2, int nArg3) {
    int nSlot = AllocateSlot(m_aEntries, 10, &m_aEntries[m_nNextIndex], &m_nNextIndex);
    if (nSlot != -1) {
        return m_aEntries[nSlot].Setup(nArg1, nArg2, nArg3);
    }
    return 0;
}
