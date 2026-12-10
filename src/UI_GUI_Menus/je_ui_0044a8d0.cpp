// Function: je_ui_0044a8d0
// Address:  0x0044a8d0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:02:28.745Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044a8d0
/*
 * Notes:
 * CGuiMinigamePanel::AdvanceTurn updates turn-counter state for a 7-slot UI minigame panel, resets the round when needed, decrements the remaining-turns counter, and refreshes the underlying GUI control.
 * 
 * Key fields on CGuiMinigamePanel: m_nCounter (+0x08), m_nStateA (+0x0C), m_nStateB (+0x10), m_nRemaining (+0x20), two 7-element arrays of 8-byte SSlotPair entries m_aSlotsPrimary (+0x24, with m_nValue at +0x28 stride 8) and m_aSlotsSecondary (+0x5C, with m_nValue at +0x60 stride 8), and m_pContainer (+0x94, pointing to a container holding CGuiControl* m_pControl at +0x0C).
 * 
 * Algorithm: scans slots i = 0..6 for any entry where either m_aSlotsSecondary[i].m_nValue != 9999 (0x270F) or m_aSlotsPrimary[i].m_nValue != 9999. On the first active slot found, if m_nCounter > 1, it zeroes m_nCounter and calls ResetRound(); then it increments m_nCounter and breaks out of the loop. Next, if m_nRemaining is non-zero, it decrements m_nRemaining. Finally, it invokes m_pContainer->m_pControl->SetState(m_nStateA, m_nStateB, 0).
 * 
 * Under MSVC 7.1 /O2, placing m_aSlotsSecondary directly after m_aSlotsPrimary lets the loop index both arrays off a single 8-byte-striding pointer eax ([eax+0x38] and [eax]) with 0x270F hoisted into edx, matching all 36 instructions with zero stack delta.
 */

class CGuiControl {
public:
    void SetState(int nArg0, int nArg1, int nArg2);
};

struct SPanelContainer {
    int m_nPad0[3];
    CGuiControl* m_pControl;
};

struct SSlotPair {
    int m_nA;
    int m_nValue;
};

class CGuiMinigamePanel {
public:
    int m_nPad0[2];
    int m_nCounter;
    int m_nStateA;
    int m_nStateB;
    int m_nPad14[3];
    int m_nRemaining;
    SSlotPair m_aSlotsPrimary[7];
    SSlotPair m_aSlotsSecondary[7];
    SPanelContainer* m_pContainer;

    void ResetRound();
    void AdvanceTurn();
};

void CGuiMinigamePanel::AdvanceTurn() {
    for (int i = 0; i < 7; ++i) {
        if (m_aSlotsSecondary[i].m_nValue != 9999 || m_aSlotsPrimary[i].m_nValue != 9999) {
            if (m_nCounter > 1) {
                m_nCounter = 0;
                ResetRound();
            }
            ++m_nCounter;
            break;
        }
    }
    if (m_nRemaining != 0) {
        --m_nRemaining;
    }
    m_pContainer->m_pControl->SetState(m_nStateA, m_nStateB, 0);
}
