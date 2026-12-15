// Function: je_crt_0052d780
// Address:  0x0052d780 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:16:46.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052d780
/*
 * Notes:
 * CGuiEventHandler::OnNotification(int nEventId, int nResult) is a GUI notification callback method in the Jade Empire UI subsystem that conditionally opens and configures panel 0x19 (25) based on a signed result/status code.
 * 
 * Using the __thiscall convention (this pointer in ECX saved in ESI, 2 stack parameters, ret 0x8), the method inspects its second parameter nResult ([esp+0x8]). If nResult lies in the closed interval [-1, 1] and is non-positive (i.e., -1 or 0), the callback returns immediately without modifying UI state. For all other values (nResult < -1 or nResult >= 1), it accesses the owning interface pointer m_pGuiOwner at +0x28 and invokes virtual slot 0 (GetGuiManager()) three times to perform three sequential operations on panel 0x19:
 * 1. Calls CGuiManager::ShowPanel(0x19, 0) to activate/display panel 0x19.
 * 2. Fetches panel 0x19 via CGuiManager::GetPanel(0x19) and calls CGuiPanel::SetState(2).
 * 3. Fetches panel 0x19 again via CGuiManager::GetPanel(0x19) and sets its localized title via CGuiPanel::SetTitleStrRef(0x1f443) (TLK StrRef 128067).
 * 
 * Under MSVC 7.1 /O2 /Oy, capturing m_pGuiOwner->GetGuiManager() in a local pointer before chaining GetPanel(0x19)->SetState(2) and GetPanel(0x19)->SetTitleStrRef(0x1f443) prevents the compiler from hoisting the constant argument pushes (0x2 and 0x1f443) ahead of the virtual GetGuiManager() calls, while the first ShowPanel(0x19, 0) call pushes 0x0 and 0x19 directly before the virtual call.
 */

#include "je_common.h"

class CGuiPanel {
public:
    void SetState(int nState);
    void SetTitleStrRef(uint32_t nStrRef);
};

class CGuiManager {
public:
    void ShowPanel(int nPanelId, int bShow);
    CGuiPanel* GetPanel(int nPanelId);
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager();
};

class CGuiEventHandler {
public:
    void OnNotification(int nEventId, int nResult);

    uint8_t m_pad00[0x28];
    CGuiOwner* m_pGuiOwner;  // 0x28
};

void CGuiEventHandler::OnNotification(int nEventId, int nResult)
{
    if (nResult >= -1 && nResult <= 1) {
        if (nResult <= 0) {
            return;
        }
    }

    m_pGuiOwner->GetGuiManager()->ShowPanel(0x19, 0);
    CGuiManager* pMgr = m_pGuiOwner->GetGuiManager();
    pMgr->GetPanel(0x19)->SetState(2);
    pMgr = m_pGuiOwner->GetGuiManager();
    pMgr->GetPanel(0x19)->SetTitleStrRef(0x1f443);
}
