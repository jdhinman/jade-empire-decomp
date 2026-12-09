// Function: je_crt_005613a0
// Address:  0x005613a0 (733 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:26:07.347Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005613a0
/*
 * Notes:
 * Subsystem & Role:
 * CPanelMain::DeletePanel (cpanelmain.cpp) is the central GUI panel teardown dispatcher in the Jade Empire UI manager. Given a panel identifier in the range 1..109, it routes destruction and auxiliary cleanup logic for each active panel entry stored in CPanelMain::m_ppPanels (offset +0x8c).
 * 
 * Parameters & Key Offsets:
 * - this (CPanelMain*, ecx): main UI panel coordinator. Offset +0x8c holds CGUIPanelBase** m_ppPanels, indexed directly by nPanelId.
 * - nPanelId (int): panel enumeration ID dispatched via a 109-entry indirect jump table (values 1..109, with ID 15 falling through to default).
 * - CGUIPanelBase virtual methods: SetVisible(int) at vtable +0x3c and DestroyPanel(int) at vtable +0x44.
 * - Global pointers: g_pAppManager->m_pServerExoApp (+0xa0) and g_pExoBase->m_pDebug (+0x08).
 * 
 * Algorithm & Side Effects:
 * - Standard panels (most IDs) check m_ppPanels[nPanelId] != NULL, call DestroyPanel(0), and clear the array slot to NULL.
 * - Immediate-release panels (IDs 8, 19, 27, 29, 35, 48, 49, 55, 83, 103) call DestroyPanel(1) instead.
 * - Panel 24 notifies CServerExoApp::NotifyPanelClosed(0x156) before calling DestroyPanel(0).
 * - Panels 3 and 4 invoke specialized cleanup routines before calling DestroyPanel(1).
 * - Panel 44 closes itself, calls DestroyPanel(1), clears its slot, invokes CPanelMain::UpdatePanelState(1, 1), constructs a temporary CPanelModalHelper to call ApplyState(1, 1), and restores visibility on panel 61 (m_ppPanels[61]->SetVisible(1)) if present.
 * - Panel 65 runs DeactivatePanel65() and CleanupPanel65(), then re-checks m_ppPanels[65] before calling DestroyPanel(0) and nulling the slot.
 * - Panel 109 is an intentional no-op; any out-of-range ID or ID 15 triggers CExoDebug::Assert at .\cpanelmain.cpp line 6698 (0x1a2a) with "Unhandled Delete Panel in the case statement".
 * 
 * Compiler Codegen Notes:
 * The 9-target indirect byte-index jump table is generated from the sparse 1..109 switch with default. The temporary CPanelModalHelper().ApplyState(1, 1) in case 44 reuses the dead nPanelId stack slot with zero extra frame allocation, producing 0-frame SEH (state 0 -> -1) and allowing MSVC 7.1 to interleave the m_ppPanels[61] load with the inlined virtual destructor vptr restore.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CServerExoApp {
    void NotifyPanelClosed(int nPanelCode);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CGUIPanelBase {
    virtual void VFunc00();             // +0x00
    virtual void VFunc04();             // +0x04
    virtual void VFunc08();             // +0x08
    virtual void VFunc0c();             // +0x0c
    virtual void VFunc10();             // +0x10
    virtual void VFunc14();             // +0x14
    virtual void VFunc18();             // +0x18
    virtual void VFunc1c();             // +0x1c
    virtual void VFunc20();             // +0x20
    virtual void VFunc24();             // +0x24
    virtual void VFunc28();             // +0x28
    virtual void VFunc2c();             // +0x2c
    virtual void VFunc30();             // +0x30
    virtual void VFunc34();             // +0x34
    virtual void VFunc38();             // +0x38
    virtual void SetVisible(int bVis);  // +0x3c
    virtual void VFunc40();             // +0x40
    virtual void DestroyPanel(int bFlag); // +0x44

    void CleanupPanel3();
    void CleanupPanel4();
    void ClosePanel44();
    void DeactivatePanel65();
    void CleanupPanel65();
};

struct CPanelModalHelper {
    virtual ~CPanelModalHelper() {}
    void ApplyState(int nArg1, int nArg2);
};

struct CPanelMain {
    unsigned char m_pad00[0x8c];
    CGUIPanelBase** m_ppPanels;         // +0x8c

    void UpdatePanelState(int bArg1, int bArg2);
    void DeletePanel(int nPanelId);
};

void CPanelMain::DeletePanel(int nPanelId) {
    switch (nPanelId) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 16:
    case 17:
    case 18:
    case 20:
    case 21:
    case 22:
    case 23:
    case 25:
    case 26:
    case 28:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 45:
    case 46:
    case 47:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
    case 102:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
        if (m_ppPanels[nPanelId] != 0) {
            m_ppPanels[nPanelId]->DestroyPanel(0);
            m_ppPanels[nPanelId] = 0;
        }
        break;

    case 24:
        if (m_ppPanels[nPanelId] != 0) {
            g_pAppManager->m_pServerExoApp->NotifyPanelClosed(0x156);
            m_ppPanels[nPanelId]->DestroyPanel(0);
            m_ppPanels[nPanelId] = 0;
        }
        break;

    case 3:
        if (m_ppPanels[nPanelId] != 0) {
            m_ppPanels[3]->CleanupPanel3();
            m_ppPanels[nPanelId]->DestroyPanel(1);
            m_ppPanels[nPanelId] = 0;
        }
        break;

    case 4:
        if (m_ppPanels[nPanelId] != 0) {
            m_ppPanels[4]->CleanupPanel4();
            m_ppPanels[nPanelId]->DestroyPanel(1);
            m_ppPanels[nPanelId] = 0;
        }
        break;

    case 8:
    case 19:
    case 27:
    case 29:
    case 35:
    case 48:
    case 49:
    case 55:
    case 83:
    case 103:
        if (m_ppPanels[nPanelId] != 0) {
            m_ppPanels[nPanelId]->DestroyPanel(1);
            m_ppPanels[nPanelId] = 0;
        }
        break;

    case 44:
        if (m_ppPanels[44] != 0) {
            CGUIPanelBase* pPanel = m_ppPanels[44];
            pPanel->ClosePanel44();
            pPanel->DestroyPanel(1);
            m_ppPanels[nPanelId] = 0;
            UpdatePanelState(1, 1);
            CPanelModalHelper().ApplyState(1, 1);
            {
                CGUIPanelBase* pPanel61 = m_ppPanels[61];
                if (pPanel61 != 0) {
                    pPanel61->SetVisible(1);
                }
            }
        }
        break;

    case 65:
        if (m_ppPanels[65] != 0) {
            m_ppPanels[65]->DeactivatePanel65();
            m_ppPanels[65]->CleanupPanel65();
            if (m_ppPanels[65] != 0) {
                m_ppPanels[65]->DestroyPanel(0);
                m_ppPanels[65] = 0;
            }
        }
        break;

    case 109:
        break;

    default:
        g_pExoBase->m_pDebug->Assert(0x1a2a, ".\\cpanelmain.cpp", "Unhandled Delete Panel in the case statement");
        break;
    }
}
