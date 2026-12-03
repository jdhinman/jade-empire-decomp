// Function: je_game_00412ab0
// Address:  0x00412ab0 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:50:36.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412ab0
/*
 * Notes:
 * Virtual destructor for an in-game overlay panel inheriting from CGamePanelBase. On entry (SEH state 0), it installs the derived vtable and deletes the owned polymorphic child object at this+0xc4 if non-null, nulling the pointer afterward. Next, it queries the active player through g_pGameApp+0xa0 (CWorldMgr::GetPlayer) and checks the player HUD pointer at player+0x7ec via an inline GetHud() getter; if non-null, it calls SetVisible(1) to restore HUD visibility upon panel closure. It then checks the owner callback pointer at this+0x28 and, if non-null, dispatches notification event 0x106f. Finally, it transitions to SEH state -1 and invokes the base CGamePanelBase destructor before restoring FS:[0].
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CChildObj {
public:
    virtual ~CChildObj();
};

class CHudObj {
public:
    void SetVisible(int32_t bVisible);
};

struct CPlayerObj {
    uint8_t m_pad00[0x7ec];
    CHudObj* m_pHud7EC;
    CHudObj* GetHud() { return m_pHud7EC; }
};

class CWorldMgr {
public:
    CPlayerObj* GetPlayer();
};

struct CGameApp {
    uint8_t m_pad00[0xa0];
    CWorldMgr* m_pWorldMgr;
};

extern CGameApp* g_pGameApp;

class COwnerObj {
public:
    void Notify(int32_t nEventId);
};

class CGamePanelBase {
public:
    virtual ~CGamePanelBase();
    uint8_t m_pad04[0x24];
    COwnerObj* m_pOwner28;
    uint8_t m_pad2C[0x98];
};

class CGamePanel : public CGamePanelBase {
public:
    CChildObj* m_pChildC4;

    virtual ~CGamePanel();
};

CGamePanel::~CGamePanel() {
    if (m_pChildC4) {
        delete m_pChildC4;
        m_pChildC4 = 0;
    }
    if (g_pGameApp->m_pWorldMgr->GetPlayer()->GetHud() != 0) {
        g_pGameApp->m_pWorldMgr->GetPlayer()->GetHud()->SetVisible(1);
    }
    if (m_pOwner28 != 0) {
        m_pOwner28->Notify(0x106f);
    }
}
