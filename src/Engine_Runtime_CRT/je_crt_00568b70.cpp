// Function: je_crt_00568b70
// Address:  0x00568b70 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:09:51.943Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00568b70
/*
 * Notes:
 * OnConfirmEvent is a thiscall GUI callback with sender and event id, returning with ret 8. It ignores every event except 1 and the confirm-token address used throughout Jade Empire menus. On confirm it asks the owner at this+0x28 for its GUI manager, shows panel 7 non-modally, then resolves that panel again through GetGuiManager and GetPanel(7). The panel text is set from StrRef 0x1fe66. Three callbacks are registered on the control host at panel+0x2c4 for events 5, 9, and 0x29, each with this as context. Finally the panel is hidden with SetVisible(0). Modders replacing the confirm dialog must keep those three event ids and the +0x2c4 handler-host offset.
 */

extern int g_kConfirmEventToken;

struct CGuiHandlerHost {
    void SetEventHandler(int nEventId, void* pContext, void* pCallback);
};

struct CGuiPanel {
    unsigned char m_pad00[0x2c4];
    CGuiHandlerHost m_handlers;

    void SetStrRef(int nStrRef);
    void SetVisible(int bVisible);
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
    void ShowPanel(int nPanelId, int bModal);
};

struct CGuiOwner {
    virtual CGuiManager* GetGuiManager();
};

class CConfirmPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;

    void OnConfirmEvent(int nSenderId, int nEventId);
};

void OnConfirmOk();
void OnConfirmAlt();
void OnConfirmCancel();

void CConfirmPanel::OnConfirmEvent(int nSenderId, int nEventId) {
    if (nEventId == 1 || nEventId == (int)&g_kConfirmEventToken) {
        m_pOwner->GetGuiManager()->ShowPanel(7, 0);
        CGuiManager* pGui = m_pOwner->GetGuiManager();
        CGuiPanel* pPanel = pGui->GetPanel(7);
        pPanel->SetStrRef(0x1fe66);
        pPanel->m_handlers.SetEventHandler(5, this, (void*)OnConfirmOk);
        pPanel->m_handlers.SetEventHandler(9, this, (void*)OnConfirmAlt);
        pPanel->m_handlers.SetEventHandler(0x29, this, (void*)OnConfirmCancel);
        pPanel->SetVisible(0);
    }
}
