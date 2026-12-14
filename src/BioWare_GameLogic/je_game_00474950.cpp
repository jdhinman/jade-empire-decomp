// Function: je_game_00474950
// Address:  0x00474950 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:14:30.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474950
/*
 * Notes:
 * CStateMachine::ProcessEvent(int nEvent) is a 51-byte __thiscall finite-state-machine transition dispatcher (callee cleans 1 stack argument via ret 0x4) in BioWare_GameLogic.cpp, invoked by animation and character state controllers (0x004a8410, 0x004a8fe0, 0x004a95f0, 0x004aa540, 0x004ab200, 0x004ac1b0).
 * 
 * Object Layout (ECX = this):
 * - +0x0: m_nCurrentState (signed 32-bit current state index).
 * - +0x4: m_nNumStates (total number of states).
 * - +0x8: m_nNumEvents (number of input events / table columns).
 * - +0xc: m_pTransitionTable (row-major flattened int[m_nNumStates * m_nNumEvents] matrix; -1 marks an invalid/no-op transition).
 * 
 * Algorithm & Edge Cases:
 * Validates 0 <= nEvent < m_nNumEvents; out-of-range events return -1 without modifying m_nCurrentState. Otherwise computes flat index nIndex = m_nCurrentState * m_nNumEvents + nEvent. If m_pTransitionTable[nIndex] != -1, updates m_nCurrentState to that next state. Returns m_pTransitionTable[nIndex] (which is -1 on a disallowed transition, leaving m_nCurrentState unchanged).
 * 
 * Codegen Notes:
 * Using a local int nIndex with m_pTransitionTable[nIndex] causes MSVC 7.1 (/O2 /Oy) to save ESI at function entry for nEvent, form the element address in EDX via lea edx, [edx+eax*4], and reload [edx] after the potential alias store to [ecx], matching all 22 instructions with zero stack delta.
 */

#include "je_common.h"

class CStateMachine {
public:
    int m_nCurrentState;
    int m_nNumStates;
    int m_nNumEvents;
    int* m_pTransitionTable;

    int ProcessEvent(int nEvent);
};

int CStateMachine::ProcessEvent(int nEvent) {
    if (nEvent < 0 || nEvent >= m_nNumEvents) {
        return -1;
    }
    int nIndex = m_nCurrentState * m_nNumEvents + nEvent;
    if (m_pTransitionTable[nIndex] != -1) {
        m_nCurrentState = m_pTransitionTable[nIndex];
    }
    return m_pTransitionTable[nIndex];
}
