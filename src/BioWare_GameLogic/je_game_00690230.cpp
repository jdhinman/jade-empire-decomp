// Function: je_game_00690230
// Address:  0x00690230 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:30:04.983Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00690230
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Fixed-Capacity Entity Pool Manager (BioWare_GameLogic.cpp).
 * Role: CGameEntityPoolB::AcquireEntry(int nArg1, int nArg2, int nArg3) allocates a free slot from the 20-element fixed-size pool embedded at +0x1f300 and initializes that slot's 220-byte entry object.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGameEntityPoolB* (simulation/AI/effect manager instance).
 * - +0x1f300: CPoolEntryB m_aEntries[20] (each element is 0xdc = 220 bytes; total array size 0x1130 bytes).
 * - +0x20430: int m_nNextIndex (rolling next-slot hint immediately following m_aEntries[20], since 0x1f300 + 20 * 0xdc = 0x20430).
 * - nArg1, nArg2, nArg3: initialization parameters passed through to CPoolEntryB::Setup on the newly acquired entry.
 * 
 * Algorithm & Side Effects:
 * 1. Calls AllocateSlot(m_aEntries, 20, &m_aEntries[m_nNextIndex], &m_nNextIndex) to find and reserve a free slot in the 20-entry ring buffer and advance m_nNextIndex.
 * 2. If AllocateSlot returns -1 (pool full), immediately returns 0.
 * 3. Otherwise invokes m_aEntries[nSlot].Setup(nArg1, nArg2, nArg3) and propagates its return status.
 * 
 * Edge Cases & Modding Notes:
 * - Hard cap of 20 simultaneous active entries in this pool; exceeding 20 fails gracefully with return value 0.
 * - Exact structural sibling of 0x68fad0 (which manages a 10-entry 220-byte pool at +0x19afc with a distinct Setup target).
 * - Compiler codegen: MSVC 7.1 decomposes the 220-byte stride (55 * 4) into shift/subtract ops and emits je to the tail xor eax,eax; pop esi; ret 0xc epilogue for if (nSlot != -1).
 */

class CPoolEntryB {
public:
    unsigned char m_data[0xdc];

    int Setup(int nArg1, int nArg2, int nArg3);
};

class CGameEntityPoolB {
public:
    unsigned char m_pad00[0x1f300];
    CPoolEntryB m_aEntries[20];
    int m_nNextIndex;

    int AllocateSlot(CPoolEntryB* pArray, int nCapacity, CPoolEntryB* pHint, int* pNextIndex);
    int AcquireEntry(int nArg1, int nArg2, int nArg3);
};

int CGameEntityPoolB::AcquireEntry(int nArg1, int nArg2, int nArg3) {
    int nSlot = AllocateSlot(m_aEntries, 20, &m_aEntries[m_nNextIndex], &m_nNextIndex);
    if (nSlot != -1) {
        return m_aEntries[nSlot].Setup(nArg1, nArg2, nArg3);
    }
    return 0;
}
