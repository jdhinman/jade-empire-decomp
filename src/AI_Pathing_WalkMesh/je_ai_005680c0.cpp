// Function: je_ai_005680c0
// Address:  0x005680c0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:53.356Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_005680c0
/*
 * Notes:
 * Confirm/accept handler on the 0x2d74-byte walk-mesh GUI panel. It runs only for event id 1 or the address of the global alternate-event marker; every other event is ignored. On accept it asks the services object at +0x28 to play UI sound 1, fetches panel 0x6c through virtual slot 0, and closes that panel. If a player object was cached at +0x2d70 and the cached id at +0x2d6c is not -1, it notifies that player. The constructor writes -1 into +0x2d6c when no player exists, so the signed compare is required. The first stack argument is unused. There is no null check on +0x28; a missing services pointer crashes on the sound call.
 */

extern unsigned int g_nAltEventTag;

struct PanelObj {
    void Close();
};

struct GuiServices {
    void PlaySound(int id);
    virtual PanelObj* GetPanel(int id);
};

struct PlayerObj {
    void Notify(int id);
};

struct WalkMeshPanel {
    unsigned char pad00[0x28];
    GuiServices* m_pServices;
    unsigned char pad2c[0x2d6c - 0x2c];
    int m_nPlayerId;
    PlayerObj* m_pPlayer;

    void OnConfirm(int control, int eventType);
};

void WalkMeshPanel::OnConfirm(int control, int eventType)
{
    if (eventType != 1 && eventType != (int)&g_nAltEventTag)
        return;
    m_pServices->PlaySound(1);
    PanelObj* panel = m_pServices->GetPanel(0x6c);
    panel->Close();
    if (m_pPlayer != 0) {
        if (m_nPlayerId >= 0)
            m_pPlayer->Notify(m_nPlayerId);
    }
}
