// Function: je_ui_0054bc00
// Address:  0x0054bc00 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T04:40:46.141Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054bc00
/*
 * Notes:
 * CMenuScreen::OnEvent handles a GUI click/activate event. When nEvent is 1 or g_GuiEventActivate, it closes panel 7, and if control 0x5f exists attaches this screen as its owner, closes panel 0x61, and if control 5 exists shows and refreshes it. Uses __thiscall (this in ECX, function ret 0x8). m_pGuiManager at +0x28, GetPanel is virtual slot 0. GetControl/ClosePanel are non-virtual __thiscall methods. __forceinline helpers control argument evaluation order relative to the virtual GetPanel() call without introducing stack locals that alter register allocation.
 */

struct CGuiControl
{
    void AttachOwner(void* pOwner);
    void Show();
    void Refresh();
};

struct CGuiPanel
{
    void         ClosePanel(int nPanelId);
    CGuiControl* GetControl(int nControlId);
};

struct CGuiManager
{
    virtual CGuiPanel* GetPanel();
};

extern char g_GuiEventActivate;

enum { GUI_EVENT_CLICK = 1 };

struct CMenuScreen
{
    char         m_aData[0x28];
    CGuiManager* m_pGuiManager;

    void OnEvent(void* pSender, int nEvent);
};

__forceinline CGuiControl* JE_GetCtrl5f(CGuiPanel* p) { return p->GetControl(0x5f); }
__forceinline CGuiControl* JE_GetCtrl5(CGuiPanel* p) { return p->GetControl(5); }

void CMenuScreen::OnEvent(void* pSender, int nEvent)
{
    if (nEvent == GUI_EVENT_CLICK || nEvent == (int)&g_GuiEventActivate) {
        m_pGuiManager->GetPanel()->ClosePanel(7);
        if (JE_GetCtrl5f(m_pGuiManager->GetPanel()) != 0) {
            JE_GetCtrl5f(m_pGuiManager->GetPanel())->AttachOwner(this);
        }
        m_pGuiManager->GetPanel()->ClosePanel(0x61);
        if (m_pGuiManager->GetPanel()->GetControl(5) != 0) {
            JE_GetCtrl5(m_pGuiManager->GetPanel())->Show();
            JE_GetCtrl5(m_pGuiManager->GetPanel())->Refresh();
        }
    }
}
