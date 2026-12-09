// Function: je_crt_005486c0
// Address:  0x005486c0 (1477 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:25:51.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005486c0
/*
 * Notes:
 * CPanelControlDisplay::Update drives per-frame keybinding capture, cooldown countdown, and conflict-confirmation UI dialogs in the controls options panel (`cpanelcontroldisplay.cpp`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`CPanelControlDisplay*`, `ecx`/`esi`): `short m_nSelectedAction` (`+0x5f2`), `int m_nDelayTimer` (`+0x34b4`), `unsigned long m_nLastTick` (`+0x34b8`), `int m_nActiveSlot` (`+0x34bc`), `CInputConfig m_inputConfig` (`+0x34c0`, bindings table at `+0x34c4`, stride 3 ints per action), `int m_nEnableExtraAction` (`+0x3684`), `int m_nConflictAction` (`+0x6760`), `int m_nConflictSlot` (`+0x6764`), `int m_nPendingKey` (`+0x6768`), `int m_nState` (`+0x6778`, `3`=listening, `4`=conflict modal, `5`=rebind applied).
 * - `nDelta` (`int`, `[esp+0x330]`): forwarded to `CPanelBase::Update(nDelta)` when no conflict/cancel return occurred.
 * 
 * Algorithm & Side Effects:
 * 1. Zeroes `char szDialogMsg[128]` via `memset`. If `m_nDelayTimer > 0`, adds `m_nLastTick - GetTickCount()`, clamping to `0` and calling `RefreshBindings()` upon expiry.
 * 2. Otherwise, when `m_nState == 3`, polls DirectInput keyboard state (`g_pKeyState[0..254] & 0x80`, skipping `0xb7`, `0xc9`, `0xd1`) across slots 1..2 and actions `0..35` (skipping action `0x23` when `m_nEnableExtraAction == 0`). Re-pressing the current binding cancels to state `5`; colliding with another action opens dialog panel `7`, formats TLK string `0x1fe5e` (`STR_RES`, 16 B) via `sprintf`, binds Yes/No labels (`0x8980`/`0x8981`) and callbacks (`5`, `0x29`), sets state `4`, and returns.
 * 3. If no keyboard key bound and `4 <= nSelected <= 11`, polls DirectInput mouse buttons `0..3` (`0x100 + nBtn`) with identical cancel/conflict handling (`.\cpanelcontroldisplay.cpp` asserts `0x31d`/`0x379`).
 * 4. On non-conflicting capture, writes `m_aBindings[nSelected * 3 + m_nActiveSlot]`, sets state `5`, refreshes, and delegates to `CPanelBase::Update`.
 * 
 * Compiler Codegen Notes:
 * 16-byte `STR_RES` (`CExoString + 4 B`) yields the exact `/GS`-protected `sub esp, 0x310` frame, `memset` emits `rep stosd` + 8-dword clear, implicit `SetMessage(szDialogMsg)` coalesces `add esp, 0x8`, and `GetAssertHandler()` + `else if` matches all 373/373 instructions.
 */

extern "C" {
    __declspec(dllimport) unsigned long __stdcall GetTickCount();
    int __cdecl sprintf(char* szBuf, const char* szFmt, ...);
    void* __cdecl memset(void* dst, int val, unsigned int count);
}

struct CExoString {
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();

    const char* CStr() const;
};

struct STR_RES {
    CExoString m_sText;
    int m_nSoundLength;
};

struct CExoAssertHandler {
    void HandleAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CTlkTable {
    unsigned char m_pad00[0x0c];
    unsigned char m_bFlag0c; // +0x0c

    void GetString(int nStrRef, STR_RES* pOut, int nGender, int bFlag);
    void GetStringReset(int nStrRef, STR_RES* pOut, int nGender, int bFlag) {
        m_bFlag0c = 0;
        GetString(nStrRef, pOut, nGender, bFlag);
    }
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoAssertHandler* m_pAssertHandler; // +0x08
    CExoAssertHandler* GetAssertHandler() { return m_pAssertHandler; }
    unsigned char m_pad0c[0x04];
    CTlkTable* m_pTlkTable;              // +0x10
};

extern CExoBase* g_pExoBase;

struct CPanelControlDisplay;
typedef void (*PanelButtonCallback)(CPanelControlDisplay*, int);

extern void OnConfirmRebind(CPanelControlDisplay*, int);
extern void OnCancelRebind(CPanelControlDisplay*, int);

struct CGUIButton {
    int m_nDummy;
    void SetCallback(int nEventId, CPanelControlDisplay* pTarget, PanelButtonCallback pfnCallback);
};

struct CGUITextLabel {
    int m_nDummy;
    void SetTextByStrRef(int nStrRef);
};

struct CGUIDialogPanel {
    unsigned char m_pad00[0x2c4];
    CGUIButton m_btnYes;                // +0x2c4
    unsigned char m_pad2c8[0x288];
    CGUITextLabel m_lblYes;             // +0x550
    unsigned char m_pad554[0x34];
    CGUIButton m_btnNo;                 // +0x588
    unsigned char m_pad58c[0x288];
    CGUITextLabel m_lblNo;              // +0x814

    void SetMessage(CExoString sMessage);
};

struct CGUIManager {
    void ShowDialog(int nDialogId, int bFlag);
    CGUIDialogPanel* GetPanel(int nPanelId);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CGUIManager* m_pGUIManager;         // +0xb4
};

extern CAppManager* g_pAppManager;

struct CMouseState {
    unsigned char m_pad00[0x0c];
    unsigned char m_rgbButtons[4];      // +0x0c
};

extern unsigned char* g_pKeyState;
extern CMouseState* g_pMouseState;

struct CInputConfig {
    int m_nHeader;                      // +0x00 (+0x34c0)
    int m_aBindings[3 * 36];            // +0x04 (+0x34c4)

    int GetKeyForAction(int nAction, int nSlot);
    int GetActionForMouseKey(int nMouseKey, int nSlot);
    const char* GetKeyName(int nKeyCode, char* szBuf);
    void GetActionName(int nAction, char* szBuf);
};

struct CPanelBase {
    void Update(int nDelta);
};

struct CPanelControlDisplay : CPanelBase {
    unsigned char m_pad00[0x5f2];
    short m_nSelectedAction;            // +0x5f2
    unsigned char m_pad5f4[0x2ec0];
    int m_nDelayTimer;                  // +0x34b4
    unsigned long m_nLastTick;          // +0x34b8
    int m_nActiveSlot;                  // +0x34bc
    CInputConfig m_inputConfig;         // +0x34c0
    unsigned char m_pad3674[0x10];
    int m_nEnableExtraAction;           // +0x3684
    unsigned char m_pad3688[0x30d8];
    int m_nConflictAction;              // +0x6760
    int m_nConflictSlot;                // +0x6764
    int m_nPendingKey;                  // +0x6768
    unsigned char m_pad676c[0x0c];
    int m_nState;                       // +0x6778

    void RefreshBindings();
    void Update(int nDelta);
};

void CPanelControlDisplay::Update(int nDelta)
{
    int nSelected = m_nSelectedAction;
    char szDialogMsg[128];
    memset(szDialogMsg, 0, sizeof(szDialogMsg));

    if (m_nDelayTimer > 0) {
        m_nDelayTimer += (int)(m_nLastTick - GetTickCount());
        if (m_nDelayTimer <= 0) {
            RefreshBindings();
            m_nDelayTimer = 0;
        }
    } else if (m_nState == 3) {
        int bBound = 0;

        for (int nKey = 0; nKey < 0xff; ++nKey) {
            if ((g_pKeyState[nKey] & 0x80) && nKey != 0xb7 && nKey != 0xc9 && nKey != 0xd1) {
                for (int nSlot = 1; nSlot < 3; ++nSlot) {
                    for (int nAction = 0; nAction < 0x24; ++nAction) {
                        if (nAction == 0x23 && m_nEnableExtraAction == 0) {
                            continue;
                        }
                        if (nAction == nSelected && m_inputConfig.GetKeyForAction(nAction, nSlot) == nKey) {
                            m_nConflictAction = -1;
                            m_nPendingKey = -1;
                            m_nConflictSlot = -1;
                            m_nState = 5;
                            RefreshBindings();
                            return;
                        }
                        if (m_inputConfig.GetKeyForAction(nAction, nSlot) == nKey) {
                            STR_RES sFmt;
                            g_pExoBase->m_pTlkTable->GetStringReset(0x1fe5e, &sFmt, 0, 1);

                            char szKeyName[64];
                            char szConflict[128];
                            char szAction[128];
                            m_inputConfig.GetActionName(nAction, szConflict);
                            m_inputConfig.GetActionName(nSelected, szAction);

                            g_pAppManager->m_pGUIManager->ShowDialog(7, 0);
                            CGUIDialogPanel* pDialog = g_pAppManager->m_pGUIManager->GetPanel(7);
                            if (pDialog == 0) {
                                g_pExoBase->GetAssertHandler()->HandleAssert(0x31d, ".\\cpanelcontroldisplay.cpp", 0);
                            }

                            sprintf(szDialogMsg, sFmt.m_sText.CStr(), m_inputConfig.GetKeyName(nKey, szKeyName), szConflict, szAction);
                            m_nConflictAction = nAction;
                            m_nConflictSlot = nSlot;
                            m_nPendingKey = nKey;
                            pDialog->SetMessage(szDialogMsg);
                            pDialog->m_lblYes.SetTextByStrRef(0x8980);
                            pDialog->m_lblNo.SetTextByStrRef(0x8981);
                            pDialog->m_btnYes.SetCallback(5, this, OnConfirmRebind);
                            pDialog->m_btnNo.SetCallback(5, this, OnCancelRebind);
                            pDialog->m_btnYes.SetCallback(0x29, this, OnConfirmRebind);
                            pDialog->m_btnNo.SetCallback(0x29, this, OnCancelRebind);
                            m_nState = 4;
                            return;
                        }
                    }
                }
                bBound = 1;
                m_nPendingKey = nKey;
            }
        }

        if (!bBound) {
            if (nSelected >= 4 && nSelected <= 11) {
                for (int nBtn = 0; nBtn < 4; ++nBtn) {
                    if (g_pMouseState->m_rgbButtons[nBtn] != 0) {
                        for (int nSlot = 1; nSlot < 3; ++nSlot) {
                            int nFound = m_inputConfig.GetActionForMouseKey(nBtn + 0x100, nSlot);
                            if (nFound + 4 == 0x23 && m_nEnableExtraAction == 0) {
                                continue;
                            }
                            if (nFound + 4 == nSelected) {
                                m_nConflictAction = -1;
                                m_nPendingKey = -1;
                                m_nConflictSlot = -1;
                                m_nState = 5;
                                RefreshBindings();
                                return;
                            }
                            if (nFound != -1) {
                                g_pAppManager->m_pGUIManager->ShowDialog(7, 0);
                                CGUIDialogPanel* pDialog = g_pAppManager->m_pGUIManager->GetPanel(7);
                                if (pDialog == 0) {
                                    g_pExoBase->GetAssertHandler()->HandleAssert(0x379, ".\\cpanelcontroldisplay.cpp", 0);
                                }

                                char szKeyName[32];
                                memset(szKeyName, 0, sizeof(szKeyName));
                                STR_RES sFmt;
                                g_pExoBase->m_pTlkTable->GetStringReset(0x1fe5e, &sFmt, 0, 1);

                                char szConflict[128];
                                char szAction[128];
                                m_inputConfig.GetActionName(nFound + 4, szConflict);
                                m_inputConfig.GetActionName(nSelected, szAction);

                                sprintf(szDialogMsg, sFmt.m_sText.CStr(), m_inputConfig.GetKeyName(nBtn + 0x100, szKeyName), szConflict, szAction);
                                m_nConflictAction = nFound + 4;
                                m_nConflictSlot = nSlot;
                                m_nPendingKey = nBtn + 0x100;
                                pDialog->SetMessage(szDialogMsg);
                                pDialog->m_lblYes.SetTextByStrRef(0x8980);
                                pDialog->m_lblNo.SetTextByStrRef(0x8981);
                                pDialog->m_btnYes.SetCallback(5, this, OnConfirmRebind);
                                pDialog->m_btnNo.SetCallback(5, this, OnCancelRebind);
                                pDialog->m_btnYes.SetCallback(0x29, this, OnConfirmRebind);
                                pDialog->m_btnNo.SetCallback(0x29, this, OnCancelRebind);
                                m_nState = 4;
                                return;
                            }
                        }
                        m_nPendingKey = nBtn + 0x100;
                        bBound = 1;
                    }
                }
            }
        }

        if (bBound) {
            if (m_nPendingKey != -1) {
                m_inputConfig.m_aBindings[nSelected * 3 + m_nActiveSlot] = m_nPendingKey;
            }
            m_nState = 5;
            RefreshBindings();
        }
    }

    CPanelBase::Update(nDelta);
}
