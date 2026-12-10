// Function: je_crt_0057b6f0
// Address:  0x0057b6f0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:08:40.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057b6f0
/*
 * Notes:
 * CTechniquePanel::OnControlEvent handles selection confirmation events on the technique panel, validating the active selection index against the available list count before opening sub-screen 43.
 * 
 * Parameters: int nControlId (unused) and void* pEvent (checked against sentinel (void*)1 or &g_nConfirmEvent; ret 8).
 * 
 * Key globals and fields: g_pAppManager->m_pClientExoApp (+0xA0) provides GetControlledCreature(), CTechniquePanel::m_pGuiManager (+0x28) exposes virtual GetDialog() at vtable +0x0, m_nSelectedIndex (+0x16DE, signed 16-bit short), and m_nItemCount (+0x390C). Bounds violations invoke g_pExoBase->m_pDebug->Assert (+0x8).
 * 
 * Algorithm: Returns immediately unless pEvent equals (void*)1 or &g_nConfirmEvent. Sign-extends m_nSelectedIndex into edi and checks that GetControlledCreature() is non-null. If non-null, asserts 0 <= nIdx < m_nItemCount (../commoninclude\exobase.h line 1835) and invokes m_pGuiManager->GetDialog()->OpenScreen(43, 0).
 * 
 * Compiler codegen details: MSVC 7.1 sign-extends the 16-bit index via movsx edi, word ptr [esi+0x16DE] before the controlled-creature check and uses vtable slot 0 to obtain the dialog pointer.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CControlledCreature;

class CClientExoApp {
public:
    CControlledCreature* GetControlledCreature();
};

class CAppManager {
public:
    int m_nPad0[40];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CGuiDialog;

class CGuiManager {
public:
    virtual CGuiDialog* GetDialog();
};

class CGuiDialog {
public:
    void OpenScreen(int nScreenId, int nArg);
};

extern int g_nConfirmEvent;

class CTechniquePanel {
public:
    int m_nPad0[10];
    CGuiManager* m_pGuiManager;
    int m_nPad1[1452];
    short m_nPad2;
    short m_nSelectedIndex;
    int m_nPad3[2187];
    int m_nItemCount;

    void OnControlEvent(int nControlId, void* pEvent);
};

void CTechniquePanel::OnControlEvent(int nControlId, void* pEvent) {
    if (pEvent == (void*)1 || pEvent == &g_nConfirmEvent) {
        int nIdx = m_nSelectedIndex;
        if (g_pAppManager->m_pClientExoApp->GetControlledCreature()) {
            if (nIdx < 0 || nIdx >= m_nItemCount) {
                g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
            }
            m_pGuiManager->GetDialog()->OpenScreen(43, 0);
        }
    }
}
