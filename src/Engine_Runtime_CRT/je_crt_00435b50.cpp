// Function: je_crt_00435b50
// Address:  0x00435b50 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:08:29.422Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435b50
/*
 * Notes:
 * Function: CActionRingQueue::GetActiveCount()
 * Subsystem: Gameplay / Combat Action Ring Buffer Queue
 * 
 * Role: Counts how many of the 10 fixed slots in a CActionRingQueue currently hold an active, non-removed action entry. Called by CActionQueueController::UpdateTimers (0x0043f990) to decide when to reset the player's HUD action feedback state.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CActionRingQueue containing:
 *   - +0x000..+0x27f: CActionRingEntry m_aEntries[10] (each entry is 0x40 = 64 bytes).
 *   - Inside each CActionRingEntry:
 *     - +0x00: int m_nActionType (-1 indicates an empty/unused slot).
 *     - +0x3c: int m_bMarkedForRemoval (non-zero indicates an entry pending removal).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nCount = 0.
 * 2. Iterates i = 0..9 across m_aEntries[i].
 * 3. Increments nCount whenever m_aEntries[i].m_nActionType != -1 and m_aEntries[i].m_bMarkedForRemoval == 0.
 * 4. Returns nCount (0..10) with no side effects.
 * 
 * Compiler Notes:
 * MSVC 7.1 /G7 fully unrolls the 10-iteration loop with -1 cached in edx, folding the first increment to mov eax, 1 and emitting add eax, 1 for slots 1..9 with zero stack frame or callee-saved register spills.
 */

struct CActionRingEntry {
    int m_nActionType;
    unsigned char m_pad04[0x38];
    int m_bMarkedForRemoval;
};

class CActionRingQueue {
public:
    CActionRingEntry m_aEntries[10];

    int GetActiveCount();
};

int CActionRingQueue::GetActiveCount() {
    int nCount = 0;
    for (int i = 0; i < 10; i++) {
        if (m_aEntries[i].m_nActionType != -1 && !m_aEntries[i].m_bMarkedForRemoval) {
            nCount++;
        }
    }
    return nCount;
}
