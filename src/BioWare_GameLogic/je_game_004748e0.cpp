// Function: je_game_004748e0
// Address:  0x004748e0 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:47:00.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004748e0
/*
 * Notes:
 * CStateTransitionTable::SetTransition (VA 0x004748e0, 76 bytes, BioWare_GameLogic.cpp) sets a single entry in a 2D state-machine transition table used by BioWare game logic (populated from state-machine definitions containing "StateCount" in caller 0x00478000).
 * 
 * Parameters (__thiscall, this in ECX, ret 0xC):
 * - nStateIndex (stack +0x4): zero-based row index representing the source state.
 * - nEventIndex (stack +0x8): zero-based column index representing the input event/trigger.
 * - nTargetState (stack +0xC): destination state index to store, or -1 (0xFFFFFFFF) for an invalid/absent transition.
 * 
 * Key Object Layout:
 * - +0x04 m_nStateCount (int): total number of states (table rows).
 * - +0x08 m_nEventCount (int): total number of events (table columns).
 * - +0x0C m_pTransitions (int*): flat row-major transition matrix of size m_nStateCount * m_nEventCount, initialized to -1.
 * - +0x1C m_pStateSpecialFlags (unsigned char*): per-state boolean flag array of length m_nStateCount.
 * - +0x24 m_nSpecialEventIndex (int): designated event column index whose non-empty transitions mark a state as flagged.
 * 
 * Algorithm & Side Effects:
 * The method initializes a local result flag bResult to 0 and validates 0 <= nStateIndex < m_nStateCount and 0 <= nEventIndex < m_nEventCount. When both indices are in bounds, it writes nTargetState to m_pTransitions[nStateIndex * m_nEventCount + nEventIndex]. If nEventIndex equals m_nSpecialEventIndex and nTargetState != -1, it sets m_pStateSpecialFlags[nStateIndex] = 1 (note: clearing a transition back to -1 does not reset the flag). Returns 1 on success and 0 if either index is out of bounds.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /Oy) keeps bResult = 0 live in EAX across both bounds checks, triggering shrink-wrapped pushes of EDI (nStateIndex), ESI (nEventIndex), and EBX (m_pTransitions) only as each nested scope is entered. Once inside the inner block, EAX is reused for nTargetState before being set to 1 on the success path.
 */

#include "je_common.h"

class CStateTransitionTable {
public:
    void* m_pVtable;
    int m_nStateCount;
    int m_nEventCount;
    int* m_pTransitions;
    void* m_pStateInfos;
    void* m_pEventInfos;
    int* m_pDefaultTransitions;
    unsigned char* m_pStateSpecialFlags;
    int m_nReserved20;
    int m_nSpecialEventIndex;

    int SetTransition(int nStateIndex, int nEventIndex, int nTargetState);
};

int CStateTransitionTable::SetTransition(int nStateIndex, int nEventIndex, int nTargetState) {
    int bResult = 0;
    if (nStateIndex >= 0 && nStateIndex < m_nStateCount) {
        if (nEventIndex >= 0 && nEventIndex < m_nEventCount) {
            m_pTransitions[nStateIndex * m_nEventCount + nEventIndex] = nTargetState;
            if (nEventIndex == m_nSpecialEventIndex && nTargetState != -1) {
                m_pStateSpecialFlags[nStateIndex] = 1;
            }
            bResult = 1;
        }
    }
    return bResult;
}
