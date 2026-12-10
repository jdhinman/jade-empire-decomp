// Function: je_game_0068f850
// Address:  0x0068f850 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:04:05.845Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068f850
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Fixed-Capacity Entity Pool Manager (BioWare_GameLogic.cpp).
 * Role: CGameEntityPoolD::AcquireEntry(nArg1..nArg7) allocates a free slot from the 30-element fixed-size pool embedded at +0xb984 and initializes that slot's 376-byte entry object with seven arguments.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGameEntityPoolD* manager instance.
 * - +0xb984: CPoolEntryD m_aEntries[30] (each element is 0x178 = 376 bytes; total array size 0x2c10 bytes).
 * - +0xe594: int m_nNextIndex (rolling hint index immediately following m_aEntries[30], since 0xb984 + 30 * 0x178 = 0xe594).
 * - nArg1..nArg7: seven 32-bit setup arguments forwarded to CPoolEntryD::Setup (0x68da80), cleaned via ret 0x1c.
 * 
 * Algorithm & Side Effects:
 * 1. Calls AllocateSlot(m_aEntries, 30, &m_aEntries[m_nNextIndex], &m_nNextIndex) (0x68e3f0) to reserve a free slot in the 30-entry ring buffer and update m_nNextIndex.
 * 2. If AllocateSlot returns -1 (pool full), returns 0 immediately without modifying any entry.
 * 3. Otherwise indexes m_aEntries[nSlot] (stride 376 bytes) and invokes Setup(nArg1..nArg7), propagating its return value.
 * 
 * Edge Cases & Modding Notes:
 * - Hard cap of 30 active entries in this pool; exceeding 30 fails gracefully with return value 0.
 * - Fourth sibling in the same pool allocator family alongside 0x68fa50 (30x 344 B), 0x68fad0 (10x 220 B), and 0x690230 (20x 220 B).
 * - Compiler codegen: MSVC 7.1 decomposes stride 376 (47 * 8) via ((3x << 4) - x) * 8 and emits je to the tail return 0 epilogue, matching all 41 instructions verbatim.
 */

class CPoolEntryD {
public:
    unsigned char m_data[0x178];

    int Setup(int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7);
};

class CGameEntityPoolD {
public:
    unsigned char m_pad00[0xb984];
    CPoolEntryD m_aEntries[30];
    int m_nNextIndex;

    int AllocateSlot(CPoolEntryD* pArray, int nCapacity, CPoolEntryD* pHint, int* pNextIndex);
    int AcquireEntry(int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7);
};

int CGameEntityPoolD::AcquireEntry(int nArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7) {
    int nSlot = AllocateSlot(m_aEntries, 30, &m_aEntries[m_nNextIndex], &m_nNextIndex);
    if (nSlot != -1) {
        return m_aEntries[nSlot].Setup(nArg1, nArg2, nArg3, nArg4, nArg5, nArg6, nArg7);
    }
    return 0;
}
