// Function: je_crt_0058ef90
// Address:  0x0058ef90 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:37:12.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058ef90
/*
 * Notes:
 * CGuiInventoryPanel::OnConfirmAction handles confirmation events on an inventory/item selection GUI panel in Jade Empire. It accepts two stack parameters (nControlId and nEventCode, ret 0x8). If m_nPanelState (this+0xd4) equals 1, it returns immediately; otherwise it proceeds only when nEventCode equals 1 or matches the global event descriptor address (&g_GuiEventTag).
 * 
 * Next, it retrieves the active player's currently equipped item via g_pGameApp->m_pWorld (+0xa0)->GetActivePlayer()->GetEquippedItem() and looks up the currently highlighted inventory entry via m_aItems[m_nSelectedIndex] (embedded CExoArrayList<CInventoryEntry*> at +0x898..0x8a0, selected index at +0x2484, with operator[] bounds-checking and asserting at ../commoninclude\exobase.h line 0x72b). It compares the CExoString tags at selected+0x2f8 and equipped+0x20 using CExoString::operator==.
 * 
 * If the tags match, it opens modal/info panel 7 via m_pOwner->GetGuiManager()->OpenPanel(7, 0) (m_pOwner at +0x28, virtual slot 0), fetches panel 7 into pPopup, sets its message StrRef to 0x1e411, and displays it via ShowPopup(1). Otherwise, it forwards (nControlId, nEventCode) to OnSelectItem(). Under MSVC 7.1 (/O2), binding pGui to a local before GetPanel(7) keeps push 7 after the virtual GetGuiManager() call while OpenPanel(7, 0) hoists its arguments ahead of the call, matching all 70 instructions identically.
 */

extern int g_GuiEventTag;

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoStringObj {
    char* m_sString;
    unsigned int m_nBufferLength;

    int operator==(const CExoStringObj& rhs) const;
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CInventoryEntry {
    unsigned char m_pad00[0x2f8];
    CExoStringObj m_sTag;
};

struct CEquippedItem {
    unsigned char m_pad00[0x20];
    CExoStringObj m_sTag;
};

class CPlayerCreature {
public:
    CEquippedItem* GetEquippedItem();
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

class CGuiPopupPanel {
public:
    void SetMessageStrRef(int nStrRef);
    void ShowPopup(int bShow);
};

class CGuiManager {
public:
    void OpenPanel(int nPanelId, int bModal);
    CGuiPopupPanel* GetPanel(int nPanelId);
};

class CGuiOwner {
public:
    virtual CGuiManager* GetGuiManager();
};

class CGuiInventoryPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;
    unsigned char m_pad2C[0xa8];
    int m_nPanelState;
    unsigned char m_padD8[0x7c0];
    CExoArrayList<CInventoryEntry*> m_aItems;
    unsigned char m_pad8A4[0x1be0];
    int m_nSelectedIndex;

    void OnSelectItem(int nControlId, int nEventCode);
    void OnConfirmAction(int nControlId, int nEventCode);
};

void CGuiInventoryPanel::OnConfirmAction(int nControlId, int nEventCode) {
    if (m_nPanelState == 1) {
        return;
    }
    if (nEventCode == 1 || nEventCode == (int)&g_GuiEventTag) {
        CEquippedItem* pEquipped = g_pGameApp->m_pWorld->GetActivePlayer()->GetEquippedItem();
        if (m_aItems[m_nSelectedIndex]->m_sTag == pEquipped->m_sTag) {
            m_pOwner->GetGuiManager()->OpenPanel(7, 0);
            CGuiManager* pGui = m_pOwner->GetGuiManager();
            CGuiPopupPanel* pPopup = pGui->GetPanel(7);
            pPopup->SetMessageStrRef(0x1e411);
            pPopup->ShowPopup(1);
        } else {
            OnSelectItem(nControlId, nEventCode);
        }
    }
}
