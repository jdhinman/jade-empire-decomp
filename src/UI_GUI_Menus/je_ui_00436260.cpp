// Function: je_ui_00436260
// Address:  0x00436260 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:59:58.223Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436260
/*
 * Notes:
 * CGuiHistoryQueue::MarkEntriesByTarget scans a fixed 10-slot circular queue of 64-byte GUI entries and flags all valid entries matching a given target identifier.
 * 
 * Parameters and struct layout:
 * - this (CGuiHistoryQueue*):
 *   - +0x000..+0x27f: CGuiQueueEntry m_aEntries[10] (each 0x40 = 64 bytes):
 *     - +0x00: uint32_t m_nObjectId (0xFFFFFFFF = OBJECT_INVALID / empty slot).
 *     - +0x20: uint32_t m_nTargetId (target object/menu identifier).
 *     - +0x3c: int m_bMarked (flag set to 1 on matching valid entries).
 *   - +0x2c4: int m_nHeadIndex (current head slot index in [0, 9]).
 * - nTargetId (uint32_t, __thiscall, ret 0x4): identifier to match against m_aEntries[i].m_nTargetId.
 * 
 * Algorithm and invariants:
 * Starts at WrapIndex(m_nHeadIndex + 1) and advances around the 10-element ring buffer until nIndex returns to m_nHeadIndex (visiting all 9 slots other than the head). For each slot where m_nTargetId == nTargetId and m_nObjectId != 0xFFFFFFFF, sets m_bMarked = 1.
 * 
 * Codegen notes:
 * Using an inline static WrapIndex(int) helper with in-place if (nIndex < 0) nIndex = 9; else if (nIndex >= 10) nIndex = 0; prevents MSVC 7.1 from emitting branchless setge/and, keeps this in ecx throughout the loop, allocates m_nHeadIndex and nTargetId to esi across non-overlapping live ranges, and assigns the loop index to edx with lea eax,[edx+1].
 */

#include "je_common.h"

struct CGuiQueueEntry {
    uint32_t m_nObjectId;
    unsigned char m_pad04[0x1c];
    uint32_t m_nTargetId;
    unsigned char m_pad24[0x18];
    int m_bMarked;
};

struct CGuiHistoryQueue {
    CGuiQueueEntry m_aEntries[10];
    unsigned char m_pad280[0x44];
    int m_nHeadIndex;

    static int WrapIndex(int nIndex) {
        if (nIndex < 0) {
            nIndex = 9;
        } else if (nIndex >= 10) {
            nIndex = 0;
        }
        return nIndex;
    }

    void MarkEntriesByTarget(uint32_t nTargetId);
};

void CGuiHistoryQueue::MarkEntriesByTarget(uint32_t nTargetId) {
    int nIndex = WrapIndex(m_nHeadIndex + 1);
    while (nIndex != m_nHeadIndex) {
        if (m_aEntries[nIndex].m_nTargetId == nTargetId &&
            m_aEntries[nIndex].m_nObjectId != 0xffffffff) {
            m_aEntries[nIndex].m_bMarked = 1;
        }
        nIndex = WrapIndex(nIndex + 1);
    }
}
