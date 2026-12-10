// Function: je_crt_00588480
// Address:  0x00588480 (371 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:27:07.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00588480
/*
 * Notes:
 * CGridSkillPanel::OnToggleCell toggles selection of the focused cell (m_nCurCol at +0x3128, m_nCurRow at +0x312c) in a 5-column skill/style grid when activated by control handle 1 or &g_nTriggerControlSentinel. It checks CanToggleCell(&nControlId); on failure, it plays GUI sound 6 and calls ShowToggleError(nControlId). On success, it queries m_cSelectedBits (+0x3070) via IsCellSelected(m_nCurRow + 1, m_nCurCol + 1), looks up the cell's skill row from m_pGrid2DA (+0xd4) and point cost from 2DA table 0x57 column 2, then clears or sets bit (m_nCurCol + m_nCurRow * 5) in the 64-bit mask m_cSelectedBits.m_nBits (guarded by (unsigned)(m_nCurRow + 1) <= 12 using _allshl) while refunding or deducting m_nRemainingPoints (+0x3134). Finally, it calls RefreshGridDisplay(), highlights newly selected cells via HighlightCell, and plays GUI sound 9.
 */

struct C2DA {
    void GetINTEntry(int nRow, int nCol, int* pOutVal);
};

struct C2DARules {
    C2DA* Get2DA(int nTableId);
};

struct CRulesManager {
    C2DARules* m_p2DARules;
};

struct CGuiManager {
    void PlayGuiSound(int nSoundId);
};

struct CAppManager {
    unsigned int m_pad00[45];
    CGuiManager* m_pGuiManager;
};

extern CRulesManager* g_pRulesManager;
extern CAppManager* g_pAppManager;
extern unsigned int g_nTriggerControlSentinel;

struct CSkillBitset {
    unsigned __int64 m_nBits;

    int IsCellSelected(int nRowPlus1, int nColPlus1);

    void SetCellState(int nRowPlus1, int nCol, int bClear) {
        if ((unsigned int)nRowPlus1 <= 12) {
            unsigned __int64 nMask = (((unsigned __int64)1) << nCol) << ((nRowPlus1 - 1) * 5);
            if (bClear) {
                m_nBits &= ~nMask;
            } else {
                m_nBits |= nMask;
            }
        }
    }
};

struct CGridSkillPanel {
    unsigned int m_pad00[53];
    C2DA* m_pGrid2DA;
    unsigned int m_padD8[3046];
    CSkillBitset m_cSelectedBits;
    unsigned int m_pad3078[44];
    int m_nCurCol;
    int m_nCurRow;
    unsigned int m_pad3130;
    int m_nRemainingPoints;

    int CanToggleCell(int* pOutErrorCode);
    void RefreshGridDisplay();
    void HighlightCell(int nCol, int nRow);
    void ShowToggleError(int nErrorCode);
    void OnToggleCell(int nEventType, int nControlId);
};

void CGridSkillPanel::OnToggleCell(int nEventType, int nControlId) {
    if (nControlId != 1 && nControlId != (int)&g_nTriggerControlSentinel) {
        return;
    }
    if (CanToggleCell(&nControlId) != 0) {
        int bAlreadySelected = 0;
        if (m_cSelectedBits.IsCellSelected(m_nCurRow + 1, m_nCurCol + 1) != 0) {
            bAlreadySelected = 1;
        }
        C2DA* pCostTable = g_pRulesManager->m_p2DARules->Get2DA(0x57);
        int nEntryRow;
        m_pGrid2DA->GetINTEntry(m_nCurRow, m_nCurCol + 2, &nEntryRow);
        pCostTable->GetINTEntry(nEntryRow, 2, &nControlId);
        if (bAlreadySelected != 0) {
            m_cSelectedBits.SetCellState(m_nCurRow + 1, m_nCurCol, 1);
            m_nRemainingPoints += nControlId;
        } else {
            m_cSelectedBits.SetCellState(m_nCurRow + 1, m_nCurCol, 0);
            m_nRemainingPoints -= nControlId;
        }
        RefreshGridDisplay();
        if (bAlreadySelected == 0) {
            HighlightCell(m_nCurCol, m_nCurRow);
        }
        g_pAppManager->m_pGuiManager->PlayGuiSound(9);
    } else {
        g_pAppManager->m_pGuiManager->PlayGuiSound(6);
        ShowToggleError(nControlId);
    }
}
