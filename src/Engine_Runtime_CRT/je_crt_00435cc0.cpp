// Function: je_crt_00435cc0
// Address:  0x00435cc0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:27:54.537Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435cc0
/*
 * Notes:
 * CSlotRing::FindMatchingFreeSlot performs a circular linear scan over a fixed 10-entry ring buffer of 64-byte SRingSlot records located at object offset +0x20, starting from the rotating index m_nStartSlot (+0x2c4). For each offset i in [0, 10), it computes (m_nStartSlot + i) % 10 and checks whether the slot's identifier field (+0x00 within the slot, +0x20 from base) matches nTargetId and its busy/state flag (+0x1c within the slot, +0x3c from base) is zero. Upon finding the first matching idle slot, it returns the wrapped slot index in [0, 9]; if all 10 entries fail the check, it returns -1. Caching m_nStartSlot in a stack spill slot while incrementing an induction variable and recomputing the signed modulo by 10 on exit reproduces MSVC 7.1's exact cdq/idiv loop and epilogue layout.
 */

struct SRingSlot {
    unsigned int m_nId;
    unsigned int m_pad04[6];
    int m_nBusy;
    unsigned int m_pad20[8];
};

struct CSlotRing {
    unsigned int m_pad00[8];
    SRingSlot m_aSlots[10];
    unsigned int m_pad2A0[9];
    int m_nStartSlot;

    int FindMatchingFreeSlot(unsigned int nTargetId);
};

int CSlotRing::FindMatchingFreeSlot(unsigned int nTargetId) {
    for (int i = 0; i < 10; ++i) {
        int nSlot = (m_nStartSlot + i) % 10;
        if (m_aSlots[nSlot].m_nId == nTargetId && m_aSlots[nSlot].m_nBusy == 0) {
            return (m_nStartSlot + i) % 10;
        }
    }
    return -1;
}
