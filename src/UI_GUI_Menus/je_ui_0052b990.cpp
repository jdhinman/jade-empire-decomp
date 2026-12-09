// Function: je_ui_0052b990
// Address:  0x0052b990 (1217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:07:12.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052b990
/*
 * Notes:
 * Exact clean-room match for je_ui_0052b990.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char* file, const char* expr);
};

struct GameState {
    uint8_t pad0000[0x1230];
    int32_t m_nDemoMode;
};

struct StateManager {
    GameState* GetState();
};

struct FlagManager {
    int32_t GetFlag(int32_t id);
    void SetFlag(int32_t id, int32_t val);
};

struct Engine {
    uint8_t pad00[0x8];
    AssertLogger* m_pAssertLogger;
    uint8_t pad0C[0x94];
    StateManager* m_pStateMgr;
    uint8_t padA4[0x10];
    FlagManager* m_pFlagMgr;
};

struct GuiControl {
    void SetText(int32_t strRef, int32_t flag);
};

struct GuiPanel {
    GuiControl* GetControl(int32_t id);
    void Activate(int32_t id, int32_t arg);
    void Deactivate(int32_t id);
    void UpdateControl(GuiControl* pCtrl);
};

struct GuiManager {
    virtual GuiPanel* GetPanel();
    void UpdateControl(GuiControl* pCtrl);
};

struct MenuHeaderObj {
    void SetHeader(int32_t id);
};

struct MenuEntry {
    int32_t m_nHeaderId;
    uint32_t m_nMenuId;
    int32_t m_nTabId;
    uint32_t pad0C[9];
};

extern int32_t g_nCurrentMenuIndex;
extern Engine* g_pEngine;
extern const char g_szSourceFile[];
extern MenuEntry g_MenuEntries[9];

extern int32_t g_bFlag_A;
extern int32_t g_bFlag_B1;
extern int32_t g_bFlag_B2;
extern int32_t g_bFlag_Shared;
extern int32_t g_bFlag_161d;
extern int32_t g_nFlag_15f2;
extern int32_t g_bFlag_161e;
extern int32_t g_bFlag_1f0c;

struct MenuScreen {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08(int32_t tabId, int32_t flag);

    uint8_t pad04[0x24];
    GuiManager* m_pGuiPanel;
    uint8_t pad2C[0x674];
    MenuHeaderObj m_Header;
    uint8_t pad6A1[0x227];
    int32_t m_Field8C8;

    void HandleSubAction(int32_t* pField);
    void sub_0052b990();
};

void MenuScreen::sub_0052b990() {
    if (g_nCurrentMenuIndex < 0) {
        g_pEngine->m_pAssertLogger->Report(0x253, g_szSourceFile, 0);
    }
    if ((uint32_t)g_nCurrentMenuIndex >= 9) {
        g_pEngine->m_pAssertLogger->Report(0x254, g_szSourceFile, 0);
    }

    m_Header.SetHeader(g_MenuEntries[g_nCurrentMenuIndex].m_nHeaderId);

    int32_t bShowPrompt = 0;
    int32_t nPromptStrRef = -1;

    switch (g_MenuEntries[g_nCurrentMenuIndex].m_nMenuId) {
        case 0x00:
            g_pEngine->m_pFlagMgr->SetFlag(0x3, 0);
            bShowPrompt = g_bFlag_A;
            nPromptStrRef = 0x2d2a;
            break;

        case 0x01:
            g_pEngine->m_pFlagMgr->SetFlag(0x4, 0);
            if (g_bFlag_B1 != 0 || g_bFlag_B2 != 0) {
                bShowPrompt = 1;
            } else {
                bShowPrompt = 0;
            }
            nPromptStrRef = 0x2d29;
            break;

        case 0x02:
            g_pEngine->m_pFlagMgr->SetFlag(0x8, 0);
            break;

        case 0x03:
            g_pEngine->m_pFlagMgr->SetFlag(0x13, 0);
            HandleSubAction(&m_Field8C8);
            break;

        case 0xc0:
            g_pEngine->m_pFlagMgr->SetFlag(0x26, 0);
            bShowPrompt = g_bFlag_Shared;
            break;

        case 0x133a:
            if (g_pEngine->m_pFlagMgr->GetFlag(0x23) == 0) {
                g_pEngine->m_pFlagMgr->SetFlag(0x23, 0);
            }
            break;

        case 0x15f2:
            g_pEngine->m_pFlagMgr->SetFlag(0x24, 0);
            bShowPrompt = (g_nFlag_15f2 == 1);
            if (g_pEngine->m_pStateMgr->GetState()->m_nDemoMode != 0) {
                bShowPrompt = 1;
            }
            if (g_pEngine->m_pStateMgr->GetState()->m_nDemoMode != 0) {
                bShowPrompt = 1;
            }
            break;

        case 0x161d:
            g_pEngine->m_pFlagMgr->SetFlag(0x53, 0);
            bShowPrompt = g_bFlag_161d;
            if (g_pEngine->m_pStateMgr->GetState()->m_nDemoMode != 0) {
                bShowPrompt = 1;
            }
            break;

        case 0x161e:
            g_pEngine->m_pFlagMgr->SetFlag(0x1b, 0);
            bShowPrompt = g_bFlag_161e;
            if (g_pEngine->m_pStateMgr->GetState()->m_nDemoMode != 0) {
                bShowPrompt = 1;
            }
            nPromptStrRef = 0x2d2c;
            break;

        case 0x19cc:
            g_pEngine->m_pFlagMgr->SetFlag(0x31, 0);
            nPromptStrRef = 0x2d2b;
            bShowPrompt = g_bFlag_Shared;
            break;

        case 0x1f0c:
            g_pEngine->m_pFlagMgr->SetFlag(0x37, 0);
            bShowPrompt = g_bFlag_1f0c;
            if (g_pEngine->m_pStateMgr->GetState()->m_nDemoMode != 0) {
                bShowPrompt = 1;
            }
            nPromptStrRef = 0x2d2f;
            break;
    }

    if (bShowPrompt != 0) {
        if (m_pGuiPanel->GetPanel()->GetControl(0x4b) == 0) {
            m_pGuiPanel->GetPanel()->Activate(0x4b, 0);
        } else {
            m_pGuiPanel->UpdateControl(m_pGuiPanel->GetPanel()->GetControl(0x4b));
        }

        if (g_pEngine->m_pStateMgr->GetState()->m_nDemoMode == 0) {
            m_pGuiPanel->GetPanel()->UpdateControl(m_pGuiPanel->GetPanel()->GetControl(0x4b));
            GuiControl* pCtrl = m_pGuiPanel->GetPanel()->GetControl(0x4b);
            pCtrl->SetText(nPromptStrRef, 1);
        } else {
            GuiControl* pCtrl = m_pGuiPanel->GetPanel()->GetControl(0x4b);
            pCtrl->SetText(-1, 1);
        }
    } else {
        if (m_pGuiPanel->GetPanel()->GetControl(0x4b) != 0) {
            m_pGuiPanel->GetPanel()->Deactivate(0x4b);
        }
    }

    vfn_08(g_MenuEntries[g_nCurrentMenuIndex].m_nTabId, 0);
}
