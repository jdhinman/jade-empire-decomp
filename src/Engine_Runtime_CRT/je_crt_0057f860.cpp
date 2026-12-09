// Function: je_crt_0057f860
// Address:  0x0057f860 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:23:11.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057f860
/*
 * Notes:
 * CGuiNotificationQueue::PostNotification routes HUD notification events across five categories (type IDs 4, 5, 7, 6, and default) in the Jade Empire GUI subsystem. It accepts five stack parameters (nType plus four payload integers, ret 0x14) and evaluates an ordered if / else-if chain on nType.
 * 
 * For type 4, it invokes ClearCategory(4) on this and returns immediately. For type 5, it ignores the notification and returns without side effects. For type 7, it requires nParam4 to be non-zero and verifies that panel 0x30 is not currently open via m_pOwner->GetGuiManager()->GetPanel(0x30) (m_pOwner at this+0x28, virtual slot 0); when clear, it enqueues the entry via AddEntry(7, nParam1, nParam2, nParam3, nParam4), runs post-add handling via OnEntryAdded(nParam4), and sets input state flag 0x10 on m_pOwner.
 * 
 * For type 6, it fetches the active player creature through g_pGameApp->m_pWorld (+0xa0)->GetActivePlayer(), checks that the player exists and its state flag at +0x1230 is zero, and calls AddEntry(6, nParam1, nParam2, nParam3, nParam4). All other notification types fall through to AddEntry(nType, nParam1, nParam2, nParam3, nParam4). Under MSVC 7.1 (/O2), binding pGui to a local pointer before GetPanel(0x30) keeps push 0x30 ordered after the virtual GetGuiManager() call, matching all 79 instructions cleanly.
 */

struct CPlayerCreature {
    unsigned char m_pad00[0x1230];
    int m_nStateFlag;
};

class CGameWorld {
public:
    CPlayerCreature* GetActivePlayer();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
};

extern CGameApp* g_pGameApp;

class CGuiPanel;

class CGuiManager {
public:
    CGuiPanel* GetPanel(int nPanelId);
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager();
    void SetInputState(int nFlag);
};

class CGuiNotificationQueue {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;

    void ClearCategory(int nType);
    void AddEntry(int nType, int nParam1, int nParam2, int nParam3, int nParam4);
    void OnEntryAdded(int nParam4);
    void PostNotification(int nType, int nParam1, int nParam2, int nParam3, int nParam4);
};

void CGuiNotificationQueue::PostNotification(int nType, int nParam1, int nParam2, int nParam3, int nParam4) {
    if (nType == 4) {
        ClearCategory(4);
    } else if (nType == 5) {
    } else if (nType == 7) {
        if (nParam4) {
            CGuiManager* pGui = m_pOwner->GetGuiManager();
            if (!pGui->GetPanel(0x30)) {
                AddEntry(7, nParam1, nParam2, nParam3, nParam4);
                OnEntryAdded(nParam4);
                m_pOwner->SetInputState(0x10);
            }
        }
    } else if (nType == 6) {
        CPlayerCreature* pPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
        if (pPlayer && pPlayer->m_nStateFlag == 0) {
            AddEntry(6, nParam1, nParam2, nParam3, nParam4);
        }
    } else {
        AddEntry(nType, nParam1, nParam2, nParam3, nParam4);
    }
}
