// Function: je_ui_0043f860
// Address:  0x0043f860 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:09:02.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f860
/*
 * Notes:
 * Function: CActionQueueController::ReplaceQueuedActionType(int nTargetType)
 * Subsystem: Gameplay / Combat Action Ring Buffer Queue (UI)
 * 
 * Role: Scans all 10 fixed slots of the embedded CActionRingQueue (at offset +0x14 inside CActionQueueController), rewriting every entry whose m_nActionType matches nTargetType to action type 4, and returns whether at least one queued entry was updated.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CActionQueueController:
 *   - +0x14: CActionRingQueue m_actionQueue, containing 10 consecutive 0x40-byte CActionRingEntry slots (+0x14, +0x54, +0x94, +0xd4, +0x114, +0x154, +0x194, +0x1d4, +0x214, +0x254).
 *   - CActionRingEntry::m_nActionType at +0x00 of each entry.
 * - nTargetType (int): Action type code to match and replace with 4.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bReplaced = 0.
 * 2. Iterates i = 0..9; whenever m_actionQueue.m_aEntries[i].m_nActionType == nTargetType, overwrites it with 4 and sets bReplaced = 1.
 * 3. Returns bReplaced (0 or 1).
 * 
 * Compiler Notes:
 * MSVC 7.1 fully unrolls the 10-slot loop, holding nTargetType in esi and the replacement constant 4 in edx across all 10 comparisons, and popping esi before the final conditional branch.
 */

struct CActionRingEntry {
    int m_nActionType;
    unsigned char m_pad04[0x3c];
};

struct CActionRingQueue {
    CActionRingEntry m_aEntries[10];
};

class CActionQueueController {
public:
    unsigned char m_pad00[0x14];
    CActionRingQueue m_actionQueue;

    int ReplaceQueuedActionType(int nTargetType);
};

int CActionQueueController::ReplaceQueuedActionType(int nTargetType) {
    int bReplaced = 0;
    for (int i = 0; i < 10; i++) {
        if (m_actionQueue.m_aEntries[i].m_nActionType == nTargetType) {
            m_actionQueue.m_aEntries[i].m_nActionType = 4;
            bReplaced = 1;
        }
    }
    return bReplaced;
}
