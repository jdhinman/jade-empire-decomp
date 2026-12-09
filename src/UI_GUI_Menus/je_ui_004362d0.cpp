// Function: je_ui_004362d0
// Address:  0x004362d0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:35:51.264Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004362d0
/*
 * Notes:
 * CRingBufferQueue::MarkEntriesForRemoval walks a 10-slot circular queue starting after `m_nCurrentIdx`, marking eligible queued entries for removal, and optionally advances the current slot if its type does not match `nKeepType`.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 4 stack args `ret 0x10`, saved in `edi`): `CRingBufferQueue*` holding `CSlotEntry m_aSlots[10]` (64-byte stride: `int m_nId` at `+0x0`, `int m_nType` at `+0x20`, `int m_bLocked` at `+0x38`, `int m_bMarkedForRemoval` at `+0x3C`) and `int m_nCurrentIdx` at `+0x2C4`.
 * - `nKeepType` (`[esp+0x4]`, in `ecx`): entry type excluded from removal and advance.
 * - `bAdvanceCurrent` (`[esp+0x8]`): if non-zero and `m_aSlots[m_nCurrentIdx].m_nType != nKeepType`, calls `AdvanceCurrent()` (`0x435df0`).
 * - `bWaitForUnlocked` (`[esp+0xC]`): when non-zero, skips slots until the first slot with `m_bLocked == 0` is encountered before marking begins.
 * - `bSkipTypeE` (`[esp+0x10]`, in `edx`): when non-zero, preserves slots whose cached `nCurType` equals `0xE`.
 * 
 * Algorithm and Side Effects:
 * 1. Starts at `nIdx = WrapIndex(m_nCurrentIdx + 1)` with `nCurType = 0` and `bReady = !bWaitForUnlocked`.
 * 2. Iterates modulo 10 via `WrapIndex` until `nIdx == m_nCurrentIdx`. Once ready (or on finding `m_bLocked == 0`), sets `m_bMarkedForRemoval = 1` on any valid (`m_nId != -1`) slot not matching `nKeepType` (and not `0xE` when `bSkipTypeE` is set).
 * 3. After the loop, invokes `AdvanceCurrent()` if `bAdvanceCurrent` is set and the current slot's type differs from `nKeepType`.
 * 
 * Edge Cases and Compiler Details:
 * - Using `if (nIdx < 0) nIdx = 9; else if (nIdx >= 10) nIdx = 0;` prevents branchless `setge`, and declaring `nCurType` before `bReady` with direct `m_aSlots[nIdx]` indexing allows MSVC 7.1 `/G7` to color `bReady` in `ebx` (`sete bl`), `nCurType` in `ebp`, `this` in `edi`, and emit `lea ebx, [ebx+0x0]`.
 */

struct CSlotEntry {
    int m_nId;
    unsigned char m_pad04[0x1c];
    int m_nType;
    unsigned char m_pad24[0x14];
    int m_bLocked;
    int m_bMarkedForRemoval;
};

class CRingBufferQueue {
public:
    CSlotEntry m_aSlots[10];
    unsigned char m_pad280[0x44];
    int m_nCurrentIdx;

    int WrapIndex(int nIdx) {
        if (nIdx < 0) {
            nIdx = 9;
        } else if (nIdx >= 10) {
            nIdx = 0;
        }
        return nIdx;
    }

    void AdvanceCurrent();
    void MarkEntriesForRemoval(int nKeepType, int bAdvanceCurrent, int bWaitForUnlocked, int bSkipTypeE);
};

void CRingBufferQueue::MarkEntriesForRemoval(int nKeepType, int bAdvanceCurrent, int bWaitForUnlocked, int bSkipTypeE) {
    int nIdx = WrapIndex(m_nCurrentIdx + 1);
    int nCurType = 0;
    int bReady = !bWaitForUnlocked;

    while (nIdx != m_nCurrentIdx) {
        if (bReady) {
            nCurType = m_aSlots[nIdx].m_nType;
            if (nCurType != nKeepType && (!bSkipTypeE || nCurType != 0xe) && m_aSlots[nIdx].m_nId != -1) {
                m_aSlots[nIdx].m_bMarkedForRemoval = 1;
            }
        } else if (m_aSlots[nIdx].m_bLocked == 0) {
            bReady = 1;
            if (m_aSlots[nIdx].m_nType != nKeepType && (!bSkipTypeE || nCurType != 0xe) && m_aSlots[nIdx].m_nId != -1) {
                m_aSlots[nIdx].m_bMarkedForRemoval = 1;
            }
        }
        nIdx = WrapIndex(nIdx + 1);
    }

    if (bAdvanceCurrent && m_aSlots[m_nCurrentIdx].m_nType != nKeepType) {
        AdvanceCurrent();
    }
}
