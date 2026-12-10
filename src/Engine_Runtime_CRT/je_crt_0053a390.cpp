// Function: je_crt_0053a390
// Address:  0x0053a390 (348 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:13:43.032Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053a390
/*
 * Notes:
 * CCharGenCustomPanel::OnAcceptStep (0x0053a390, 348 B, Engine_Runtime_CRT.cpp) handles confirmation button clicks during custom character creation, advancing from the attribute-point allocation step (step 0) to the starting martial-style selection step (step 1) and finally committing the chosen stats and closing the panel.
 * 
 * Parameters and key class layout:
 * - nUnused (int): unused callback parameter; nClickCount (int): click/press counter (returns immediately when <= 0; callee cleans 8 bytes via ret 0x8).
 * - CCharGenCustomPanel: CGuiPanelHost* m_pHost (+0x28, virtual GetGuiManager() at vtable +0x00), int m_nPageStep (+0xD4), CGuiLabel m_headerLabel (+0x330), int m_nSelectedRow (+0x16CC), int m_nBodyPoints (+0x5C08), int m_nSpiritPoints (+0x5C0C), int m_nMindPoints (+0x5C10), int m_nUnspentPoints (+0x5C14), int m_nSelectedStyleIdx (+0x5C24), CStyleSelectionList m_styleList (+0x5C40), and SCharacterAllocResult* m_pResult (+0x5C58).
 * 
 * Algorithm & side effects:
 * 1. Resets UI pointer state via g_pAppManager->m_pGuiManager->SetPointerState(0), then switches on m_nPageStep.
 * 2. Case 0 (attribute allocation): if m_nUnspentPoints > 0, opens single-button warning dialog panel 7 with strref 0x10545 and returns. Otherwise runs ApplyStepTransition(1, -1.0f), resets m_nSelectedRow = -1 and m_nSelectedStyleIdx = 0, calls RefreshStyleStep(), sets m_headerLabel to strref 0xAB87, and advances m_nPageStep = 1.
 * 3. Case 1 (style selection): if m_pResult is non-null, writes m_nBodyPoints, m_nSpiritPoints, m_nMindPoints, and m_styleList.GetEntry(m_nSelectedStyleIdx)->m_nStyleId into *m_pResult. Closes panel 6 and refreshes panel 5 if present.
 * 
 * Compiler codegen details:
 * - Binding CGuiManager* pMgr = m_pHost->GetGuiManager() before calling pMgr->GetPanel(5)->RefreshCharGenPanel() schedules push 0x5 after call DWORD PTR [eax], matching all 89/89 instructions with zero diffs on MSVC 7.1 /O2.
 */

struct SCharacterAllocResult {
    int m_nBody;
    int m_nSpirit;
    int m_nMind;
    int m_nStyleId;
};

struct SStyleListEntry {
    uint32_t m_pad00[2];
    int m_nStyleId; // +0x08
};

class CStyleSelectionList {
public:
    SStyleListEntry* GetEntry(int nIndex);
};

class CGuiLabel {
public:
    void SetStrRef(int nStrRef);
};

class CConfirmDialogPanel {
public:
    void SetMessageStrRef(int nStrRef);
    void SetSingleButtonMode(int bSingle);
    void RefreshCharGenPanel();
};

class CGuiManager {
public:
    void SetPointerState(int nState);
    void ClosePanel(int nPanelId);
    void ShowPanel(int nPanelId, int bFlag);
    CConfirmDialogPanel* GetPanel(int nPanelId);
};

class CGuiPanelHost {
public:
    virtual CGuiManager* GetGuiManager(); // +0x00
};

class CAppManager {
public:
    uint32_t m_pad00[0xB4 / 4];
    CGuiManager* m_pGuiManager; // +0xB4
};

extern CAppManager* g_pAppManager;

class CCharGenCustomPanel {
public:
    uint32_t m_pad00[0x28 / 4];
    CGuiPanelHost* m_pHost;           // +0x28
    uint32_t m_pad2C[(0xD4 - 0x2C) / 4];
    int m_nPageStep;                  // +0xD4
    uint32_t m_padD8[(0x330 - 0xD8) / 4];
    CGuiLabel m_headerLabel;          // +0x330
    uint32_t m_pad334[(0x16CC - 0x334) / 4];
    int m_nSelectedRow;               // +0x16CC
    uint32_t m_pad16D0[(0x5C08 - 0x16D0) / 4];
    int m_nBodyPoints;                // +0x5C08
    int m_nSpiritPoints;              // +0x5C0C
    int m_nMindPoints;                // +0x5C10
    int m_nUnspentPoints;             // +0x5C14
    uint32_t m_pad5C18[3];
    int m_nSelectedStyleIdx;          // +0x5C24
    uint32_t m_pad5C28[(0x5C40 - 0x5C28) / 4];
    CStyleSelectionList m_styleList;  // +0x5C40
    uint32_t m_pad5C44[(0x5C58 - 0x5C44) / 4];
    SCharacterAllocResult* m_pResult; // +0x5C58

    void ApplyStepTransition(int bShow, float fBlend);
    void RefreshStyleStep();
    void OnAcceptStep(int nUnused, int nClickCount);
};

void CCharGenCustomPanel::OnAcceptStep(int nUnused, int nClickCount)
{
    (void)nUnused;
    if (nClickCount <= 0) {
        return;
    }

    g_pAppManager->m_pGuiManager->SetPointerState(0);

    switch (m_nPageStep) {
    case 0:
        if (m_nUnspentPoints > 0) {
            g_pAppManager->m_pGuiManager->ShowPanel(7, 0);
            CConfirmDialogPanel* pDialog = g_pAppManager->m_pGuiManager->GetPanel(7);
            pDialog->SetSingleButtonMode(1);
            pDialog->SetMessageStrRef(0x10545);
            return;
        }
        ApplyStepTransition(1, -1.0f);
        m_nSelectedRow = -1;
        m_nSelectedStyleIdx = 0;
        RefreshStyleStep();
        m_headerLabel.SetStrRef(0xAB87);
        m_nPageStep = 1;
        break;
    case 1:
        if (m_pResult != 0) {
            m_pResult->m_nBody = m_nBodyPoints;
            m_pResult->m_nSpirit = m_nSpiritPoints;
            m_pResult->m_nMind = m_nMindPoints;
            m_pResult->m_nStyleId = m_styleList.GetEntry(m_nSelectedStyleIdx)->m_nStyleId;
        }
        m_pHost->GetGuiManager()->ClosePanel(6);
        if (m_pHost->GetGuiManager()->GetPanel(5) != 0) {
            CGuiManager* pMgr = m_pHost->GetGuiManager();
            pMgr->GetPanel(5)->RefreshCharGenPanel();
        }
        break;
    }
}
