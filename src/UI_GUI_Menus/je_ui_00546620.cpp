// Function: je_ui_00546620
// Address:  0x00546620 (820 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:06:23.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00546620
/*
 * Notes:
 * Subsystem & Role:
 * CPanelControlDisplay::Update(float fDelta) drives the per-frame update and interactive key-rebinding state machine for the control configuration GUI panel (originating from .\cpanelcontroldisplay.cpp, UI_GUI_Menus subsystem).
 * 
 * Parameters & Key Struct Layout:
 * - `this` (CPanelControlDisplay*): inherits CGuiPanel and exposes m_nSelectedRow (int16_t at +0x5f2), m_nInputDelay (int at +0x2d78), m_nLastTime (uint32_t at +0x2d7c), m_controlMap (CControlMapping at +0x2d80), m_bSpecialBindEnabled (int at +0x2f44), m_aKeyBindings[20] (int array at +0x3054), m_nConflictSlot (+0x6020), m_nPendingKeyCode (+0x6024), and m_nBindState (+0x6038).
 * - `g_pInputState` (uint8_t[256]): polled across key indices 0x30..0x4f for high bit 0x80.
 * - `CGuiConfirmDialog`: obtained via g_pAppManager->GetGuiManager()->GetOverlayPanel(7), exposing m_btnConfirm (+0x2c4; inner CGuiTextField at +0x550) and m_btnCancel (+0x588; inner CGuiTextField at +0x814).
 * 
 * Algorithm & Side Effects:
 * 1. Maps m_nSelectedRow to a binding slot index, adding 4 for rows >= 6, and zeroes a 256-byte local formatting buffer via memset.
 * 2. When m_nInputDelay > 0, decrements it using GetTickCount() delta from m_nLastTime; once <= 0, calls RefreshDisplay() and clears the delay.
 * 3. Otherwise, if m_nBindState == 3 (listening for a new key), scans keys 0x30..0x4f. If a pressed key is already bound to slot j (ignoring slot 19 unless m_bSpecialBindEnabled != 0):
 *    - If j equals the target slot, cancels the bind (-1/-1, state 5), calls RefreshDisplay(), and returns early.
 *    - Otherwise opens confirmation overlay 7 (asserting at cpanelcontroldisplay.cpp:2411 if missing), fetches localized format string 0x1fe5e and the conflicting action name via CTlkTable (clearing m_bUseGender at +0xc), formats the conflict prompt via sprintf, stores conflict slot and pending key, passes the formatted CExoString by value to SetMessage, sets button labels (0x8980/0x8981) and click/confirm callbacks (events 5 and 41), transitions m_nBindState to 4, and returns early.
 * 4. If a non-conflicting key was found, commits m_nPendingKeyCode to m_aKeyBindings[nSelectedIndex], sets state 5, and refreshes. Finally delegates to CGuiPanel::Update(fDelta).
 * 
 * Compiler Codegen Notes:
 * The 256-byte char buffer triggers /GS security cookie protection with `rep stosd` zeroing. Both local TLK strings are 16-byte CTlkString instances (inheriting 12-byte CExoString) with a 2-state SEH unwind chain, and SetMessage receives a 12-byte CExoString constructed directly on the stack via `add esp, 8` reuse of sprintf's 20-byte argument area. Accessing m_pGuiManager through the inline CAppManager::GetGuiManager() getter aligns MSVC 7.1 /O2 /G7 scratch-register round-robin allocation across L113..L174 for a 100% exact 211-instruction match.
 */

#include <stdio.h>
#include <string.h>

typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) uint32_t __stdcall GetTickCount();

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();
    const char* CStr() const;
};

class CTlkString : public CExoString {
public:
    uint32_t m_nExtra;
};

class CTlkTable {
public:
    int m_nPad0[3];
    uint8_t m_bUseGender;

    void FetchStringInternal(uint32_t nStrRef, CExoString& sOut, int bParam3, int bParam4);
    void FetchString(uint32_t nStrRef, CExoString& sOut, int bParam3, int bParam4) {
        m_bUseGender = 0;
        FetchStringInternal(nStrRef, sOut, bParam3, bParam4);
    }
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pExoDebug;
    int m_nPad1;
    CTlkTable* m_pTlkTable;
};

class CGuiTextField {
public:
    int m_nDummy;
    void SetStrRef(int nStrRef);
};

class CPanelControlDisplay;
typedef void (*ControlDisplayCallback)(CPanelControlDisplay* pPanel);

class CGuiButton {
public:
    int m_nPad0[163];
    CGuiTextField m_textField;
    int m_nPad1[13];

    void RegisterCallback(int nEventType, CPanelControlDisplay* pOwner, ControlDisplayCallback pCallback);
};

class CGuiConfirmDialog {
public:
    int m_nPad0[177];
    CGuiButton m_btnConfirm;
    CGuiButton m_btnCancel;

    void SetMessage(CExoString sMessage);
};

class CGuiManager {
public:
    void ShowOverlay(int nOverlayId, int bForce);
    CGuiConfirmDialog* GetOverlayPanel(int nOverlayId);
};

class CAppManager {
public:
    int m_nPad0[45];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

class CInputState {
public:
    uint8_t m_aKeyState[256];
};

class CControlMapping {
public:
    int GetActionId(int nSlot);
    int GetActionStrRef(int nActionId);
    const char* GetKeyName(int nSlot);
};

class CGuiPanel {
public:
    void Update(float fDelta);
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;
extern CInputState* g_pInputState;

extern void OnConfirmRebindKey(CPanelControlDisplay* pPanel);
extern void OnCancelRebindKey(CPanelControlDisplay* pPanel);

class CPanelControlDisplay : public CGuiPanel {
public:
    int m_nPad0[380];
    int16_t m_nPadHalf;
    int16_t m_nSelectedRow;
    int m_nPad1[2529];
    int m_nInputDelay;
    uint32_t m_nLastTime;
    CControlMapping m_controlMap;
    int m_nPad2[112];
    int m_bSpecialBindEnabled;
    int m_nPad3[67];
    int m_aKeyBindings[20];
    int m_nPad4[3039];
    int m_nConflictSlot;
    int m_nPendingKeyCode;
    int m_nPad5[4];
    int m_nBindState;

    void RefreshDisplay();
    void Update(float fDelta);
};

void CPanelControlDisplay::Update(float fDelta) {
    int nSelectedIndex = m_nSelectedRow;
    if (nSelectedIndex >= 6) {
        nSelectedIndex += 4;
    }

    char szBuffer[256];
    memset(szBuffer, 0, sizeof(szBuffer));

    if (m_nInputDelay > 0) {
        uint32_t nNow = GetTickCount();
        m_nInputDelay += m_nLastTime - nNow;
        if (m_nInputDelay <= 0) {
            RefreshDisplay();
            m_nInputDelay = 0;
        }
    } else if (m_nBindState == 3) {
        int bKeyFound = 0;
        for (int i = 0; i < 32; ++i) {
            if (g_pInputState->m_aKeyState[i + 0x30] & 0x80) {
                for (int j = 0; j < 20; ++j) {
                    if (m_aKeyBindings[j] == i + 0x30) {
                        if (j != 19 || m_bSpecialBindEnabled != 0) {
                            if (j == nSelectedIndex) {
                                m_nConflictSlot = -1;
                                m_nPendingKeyCode = -1;
                                m_nBindState = 5;
                                RefreshDisplay();
                                return;
                            }

                            CTlkString sFormat;
                            g_pExoBase->m_pTlkTable->FetchString(0x1fe5e, sFormat, 0, 1);

                            g_pAppManager->GetGuiManager()->ShowOverlay(7, 0);
                            CGuiConfirmDialog* pDialog = g_pAppManager->GetGuiManager()->GetOverlayPanel(7);
                            if (pDialog == 0) {
                                g_pExoBase->m_pExoDebug->Assert(0x96b, ".\\cpanelcontroldisplay.cpp", 0);
                            }

                            int nActionId = m_controlMap.GetActionId(j);
                            int nStrRef = m_controlMap.GetActionStrRef(nActionId);

                            CTlkString sActionName;
                            g_pExoBase->m_pTlkTable->FetchString(nStrRef, sActionName, 1, 1);

                            sprintf(szBuffer, sFormat.CStr(), sActionName.CStr(),
                                    m_controlMap.GetKeyName(j),
                                    m_controlMap.GetKeyName(nSelectedIndex));

                            m_nConflictSlot = j;
                            m_nPendingKeyCode = i + 0x30;
                            pDialog->SetMessage(szBuffer);

                            pDialog->m_btnConfirm.m_textField.SetStrRef(0x8980);
                            pDialog->m_btnCancel.m_textField.SetStrRef(0x8981);

                            pDialog->m_btnConfirm.RegisterCallback(5, this, OnConfirmRebindKey);
                            pDialog->m_btnCancel.RegisterCallback(5, this, OnCancelRebindKey);
                            pDialog->m_btnConfirm.RegisterCallback(41, this, OnConfirmRebindKey);
                            pDialog->m_btnCancel.RegisterCallback(41, this, OnCancelRebindKey);

                            m_nBindState = 4;
                            return;
                        }
                    }
                }
                bKeyFound = 1;
                m_nPendingKeyCode = i + 0x30;
            }
        }
        if (bKeyFound != 0) {
            if (m_nPendingKeyCode != -1) {
                m_aKeyBindings[nSelectedIndex] = m_nPendingKeyCode;
            }
            m_nBindState = 5;
            RefreshDisplay();
        }
    }

    CGuiPanel::Update(fDelta);
}
