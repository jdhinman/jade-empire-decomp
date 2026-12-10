// Function: je_crt_004c8d30
// Address:  0x004c8d30 (110 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:42:22.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c8d30
/*
 * Notes:
 * CNWSCreature::PopCombatOverride decrements the creature's nested combat state override counter, either resetting the animation controller override when unwinding the final level or restoring the saved state and refreshing creature state on nested pops.
 * 
 * Parameters: None (__thiscall, void return with ret 0).
 * 
 * Key fields: CNWSCreature::m_pController (+0x358, exposing ResetOverride, GetCurrentState, and SetState), m_nOverrideDepth (+0x5C4, unsigned int nesting count), and m_nSavedState (+0x5C8).
 * 
 * Algorithm: Reads m_nOverrideDepth. If equal to 1, sets m_nOverrideDepth = 0 and calls m_pController->ResetOverride(0, 0). Else if greater than 1 (unsigned jbe skip), checks whether m_pController->GetCurrentState() != m_nSavedState and calls SetState(&m_nSavedState, 0) if mismatched, then calls UpdateState(0, 1, 0) and decrements m_nOverrideDepth. Does nothing when depth is 0.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) reuses the cmp eax, 1 flags for the subsequent jbe skip, shrink-wraps push ebx/edi inside the >1 branch, and lowers --m_nOverrideDepth to add dword ptr [esi+0x5C4], -1.
 */

class CAnimStateController {
public:
    void ResetOverride(int nArg0, int nArg1);
    int GetCurrentState();
    void SetState(int* pState, int nFlags);
};

class CNWSCreature {
public:
    int m_nPad0[214];
    CAnimStateController* m_pController;
    int m_nPad1[154];
    unsigned int m_nOverrideDepth;
    int m_nSavedState;

    void UpdateState(int nArg0, int nArg1, int nArg2);
    void PopCombatOverride();
};

void CNWSCreature::PopCombatOverride() {
    if (m_nOverrideDepth == 1) {
        m_nOverrideDepth = 0;
        m_pController->ResetOverride(0, 0);
    } else if (m_nOverrideDepth > 1) {
        int nSaved = m_nSavedState;
        if (m_pController->GetCurrentState() != nSaved) {
            m_pController->SetState(&m_nSavedState, 0);
        }
        UpdateState(0, 1, 0);
        --m_nOverrideDepth;
    }
}
