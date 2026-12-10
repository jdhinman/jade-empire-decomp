// Function: je_game_00474990
// Address:  0x00474990 (301 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:10:14.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474990
/*
 * Notes:
 * CFSM::GetPrevState (0x00474990, 301 bytes, BioWare_GameLogic.cpp) searches the finite-state machine's transition matrix for a predecessor state and input that lead to nTargetState, recursively walking backwards past any "auto" transitions while detecting auto-input cycles.
 * 
 * Parameters & Key Offsets:
 * - this (CFSM*, ecx -> esi): finite-state machine instance.
 *   - +0x0000 m_nCurrentState (int32_t): saved and restored across the search.
 *   - +0x0004 m_nNumStates (int32_t), +0x0008 m_nNumInputs (int32_t).
 *   - +0x000C m_pTransitionTable (int32_t*): flattened m_nNumStates x m_nNumInputs matrix (-1 denotes no transition).
 *   - +0x0024 m_nAutoInput (int32_t): input index representing automatic state transitions.
 *   - +0x0038 m_nRecursionDepth (int32_t): cycle-detection counter reset to 0 before returning.
 * - nTargetState (int32_t): state whose predecessor is sought.
 * - pOutInput (int32_t*): receives the triggering input index (or -1 if none found).
 * - g_pExoBase (0x0076C588): +0x8 CExoDebug* -> LogError (0x005A3290) at ".\fsm.cpp":0x15A and Assert (0x006531F0) at ".\fsm.cpp":0x15C.
 * 
 * Algorithm & Side Effects:
 * 1. Saves m_nCurrentState and scans nState in [0, m_nNumStates) and nInput in [0, m_nNumInputs) until nPrevState != -1.
 * 2. For each pair, sets m_nCurrentState = nState and calls inline Transition(nInput); if the resulting state equals nTargetState, records nPrevState = nState and nPrevInput = nInput.
 * 3. If nInput == m_nAutoInput, checks m_nRecursionDepth >= m_nNumStates (logging a cycle error and asserting), increments m_nRecursionDepth, and recurses GetPrevState(nState, &nRecInput), updating nPrevState/nPrevInput if a predecessor is found.
 * 4. Resets m_nRecursionDepth = 0, restores m_nCurrentState, writes *pOutInput (nPrevInput or -1), and returns nPrevState (or -1).
 * 
 * Codegen Details:
 * - Inlining Transition(nInput) and using loop guards (nPrevState == -1) with ebp holding nPrevState matches all 101 instructions verbatim on the first compile.
 */

typedef signed int int32_t;

class CExoDebug {
public:
    void LogError(int32_t nLine, const char* szFile, const char* szMsg);
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CFSM {
public:
    int32_t m_nCurrentState;
    int32_t m_nNumStates;
    int32_t m_nNumInputs;
    int32_t* m_pTransitionTable;
    unsigned char m_pad10[0x14];
    int32_t m_nAutoInput;
    unsigned char m_pad28[0x10];
    int32_t m_nRecursionDepth;

    int32_t Transition(int32_t nInput) {
        if (nInput < 0 || nInput >= m_nNumInputs) {
            return -1;
        }
        int32_t* pCell = &m_pTransitionTable[m_nCurrentState * m_nNumInputs + nInput];
        if (*pCell != -1) {
            m_nCurrentState = *pCell;
        }
        return *pCell;
    }

    int32_t GetPrevState(int32_t nTargetState, int32_t* pOutInput);
};

int32_t CFSM::GetPrevState(int32_t nTargetState, int32_t* pOutInput) {
    int32_t nSavedState = m_nCurrentState;
    int32_t nPrevState = -1;
    int32_t nPrevInput = -1;

    for (int32_t nState = 0; nState < m_nNumStates && nPrevState == -1; nState++) {
        for (int32_t nInput = 0; nInput < m_nNumInputs && nPrevState == -1; nInput++) {
            m_nCurrentState = nState;
            if (Transition(nInput) == nTargetState) {
                nPrevState = nState;
                nPrevInput = nInput;
                if (nInput == m_nAutoInput) {
                    if (m_nRecursionDepth >= m_nNumStates) {
                        g_pExoBase->m_pDebug->LogError(0x15A, ".\\fsm.cpp", "CFSM::GetPrevState(): Bad data! The FSM has a cycle that feeds on \"auto\" input");
                    }
                    if (m_nRecursionDepth >= m_nNumStates) {
                        g_pExoBase->m_pDebug->Assert(0x15C, ".\\fsm.cpp", 0);
                    }
                    m_nRecursionDepth++;
                    int32_t nRecInput;
                    int32_t nRecState = GetPrevState(nState, &nRecInput);
                    if (nRecState != -1) {
                        nPrevState = nRecState;
                        nPrevInput = nRecInput;
                    }
                }
            }
        }
    }

    m_nRecursionDepth = 0;
    m_nCurrentState = nSavedState;
    if (nPrevState == -1) {
        *pOutInput = -1;
        return -1;
    }
    *pOutInput = nPrevInput;
    return nPrevState;
}
