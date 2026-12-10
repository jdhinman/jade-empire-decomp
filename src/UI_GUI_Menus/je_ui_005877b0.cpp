// Function: je_ui_005877b0
// Address:  0x005877b0 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:58:15.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005877b0
/*
 * Notes:
 * CGuiMerchantPanel::OnConfirmTransaction (0x005877B0, 289 bytes, UI_GUI_Menus.cpp) handles confirmation of a pending merchant purchase or sale in the Jade Empire store interface.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiMerchantPanel*, ecx -> esi): merchant menu panel instance.
 *   - +0x00D4 m_pStoreSession (CStoreSession*): active store transaction session destroyed via scalar deleting destructor after commit.
 *   - +0x305C m_nMerchantId (uint32_t): merchant identifier passed to CommitStorePurchase.
 *   - +0x3060 m_aCartItems (array/table): pending transaction item buffer passed by address.
 *   - +0x3134 m_nRemainingSilver (int32_t): post-transaction player silver balance.
 * - pUnused (void*, [esp+4]): unused GUI callback sender argument.
 * - pActionTag (void*, [esp+8]): confirmation tag compared against sentinel 1 or global g_cConfirmActionTag (0x0075B528).
 * - g_pAppManager (0x0076C924): +0xA0 CServerExoApp* (GetMainPlayer at 0x00424700 returns CNWSCreature* with m_nSilver at +0x83C and CommitStorePurchase at 0x004CEBA0); +0xB4 CGuiManager* (+0x60 m_pActiveDialog, +0x70 m_pOverlayDialog, ClosePanel at 0x005613A0, GetPanel at 0x0055D9F0).
 * 
 * Algorithm & Side Effects:
 * 1. If pActionTag equals (void*)1 or &g_cConfirmActionTag, computes the silver delta (player->m_nSilver - m_nRemainingSilver) and invokes CNWSCreature::CommitStorePurchase with the merchant ID, cart items pointer, store session pointer, and delta.
 * 2. Updates the main player creature's silver field (+0x83C) to m_nRemainingSilver.
 * 3. Deletes and nulls m_pStoreSession if non-null.
 * 4. Closes GUI panel 7 (merchant panel), hides and nulls both the active dialog (+0x60) and overlay dialog (+0x70) via vtable slot +0x44 (SetVisible(0)), and if panel 0x1B (inventory/HUD panel) is open, refreshes it via 0x0057CC40.
 * 
 * Codegen Details:
 * - Binding pPlayer and pApp locals before the CommitStorePurchase call reproduces MSVC 7.1's exact scratch register allocation (edx for silver delta, eax for m_pStoreSession, ecx hoisted for CServerExoApp* before stack pushes) and inline CGuiManager dialog-clearing helpers reproduce the exact esi reuse and zero-store sequence.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CGuiDialog {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void SetVisible(int32_t bVisible);
};

class CGuiInventoryPanel {
public:
    void RefreshPanel();
};

class CGuiManager {
public:
    unsigned char m_pad00[0x60];
    CGuiDialog* m_pActiveDialog;
    unsigned char m_pad64[0x0C];
    CGuiDialog* m_pOverlayDialog;

    void ClosePanel(int32_t nPanelId);
    CGuiInventoryPanel* GetPanel(int32_t nPanelId);

    void ClearActiveDialog() {
        if (m_pActiveDialog) {
            m_pActiveDialog->SetVisible(0);
            m_pActiveDialog = 0;
        }
    }

    void ClearOverlayDialog() {
        if (m_pOverlayDialog) {
            m_pOverlayDialog->SetVisible(0);
            m_pOverlayDialog = 0;
        }
    }
};

class CStoreSession {
public:
    virtual ~CStoreSession();
};

class CNWSCreature {
public:
    unsigned char m_pad00[0x83C];
    int32_t m_nSilver;

    void CommitStorePurchase(uint32_t nMerchantId, void* pCartItems, CStoreSession* pSession, int32_t nSilverDelta);
};

class CServerExoApp {
public:
    CNWSCreature* GetMainPlayer();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;
extern int32_t g_cConfirmActionTag;

class CGuiMerchantPanel {
public:
    unsigned char m_pad00[0xD4];
    CStoreSession* m_pStoreSession;
    unsigned char m_padD8[0x2F84];
    uint32_t m_nMerchantId;
    int32_t m_aCartItems;
    unsigned char m_pad3064[0xD0];
    int32_t m_nRemainingSilver;

    void OnConfirmTransaction(void* pUnused, void* pActionTag);
};

void CGuiMerchantPanel::OnConfirmTransaction(void* pUnused, void* pActionTag) {
    if (pActionTag == (void*)1 || pActionTag == &g_cConfirmActionTag) {
        CNWSCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetMainPlayer();
        CServerExoApp* pApp = g_pAppManager->m_pServerExoApp;
        pApp->GetMainPlayer()->CommitStorePurchase(
            m_nMerchantId,
            &m_aCartItems,
            m_pStoreSession,
            pPlayer->m_nSilver - m_nRemainingSilver);
        g_pAppManager->m_pServerExoApp->GetMainPlayer()->m_nSilver = m_nRemainingSilver;

        if (m_pStoreSession) {
            delete m_pStoreSession;
            m_pStoreSession = 0;
        }

        g_pAppManager->m_pGuiManager->ClosePanel(7);
        g_pAppManager->m_pGuiManager->ClearActiveDialog();
        g_pAppManager->m_pGuiManager->ClearOverlayDialog();

        if (g_pAppManager->m_pGuiManager->GetPanel(0x1B) != 0) {
            g_pAppManager->m_pGuiManager->GetPanel(0x1B)->RefreshPanel();
        }
    }
}
