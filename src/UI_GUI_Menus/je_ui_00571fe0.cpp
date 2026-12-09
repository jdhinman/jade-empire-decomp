// Function: je_ui_00571fe0
// Address:  0x00571fe0 (713 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:22:22.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571fe0
/*
 * Notes:
 * CGuiOptionsSubPanel::HandleEvent(void* pSender, void* pEventTag) handles option-reset and refresh notifications for the gameplay/difficulty options subpanel, reloading persisted option values or showing a confirmation dialog when difficulty changes are locked.
 * 
 * Parameters & Key Offsets:
 * - `pSender` (`void*`, unused) and `pEventTag` (`void*`): exits immediately unless `pEventTag == (void*)1` or `pEventTag == &g_nOptionsResetEventTag`.
 * - `this` (`CGuiOptionsSubPanel*`): `m_pOwner` (`+0x28`), `m_aRows` (`+0xef0`), `m_nSelectedOption` (`+0x140e`, `short`), `m_aSpinners` (`+0x143c`), `m_nOptionCount` (`+0x192c`), `m_DescBox` (`+0x1b40`), `m_bOptionLocked` (`+0x1d6c`), and `m_bDebugJadeMaster` (`+0x1d70`).
 * - `g_pGameApp` (`CGameApp*`): `m_pWorldClient` (`+0xa0`), `m_bHasMasterSave` (`+0xed4c`), and `m_bJadeMasterLocked` (`+0xed50`).
 * - `g_aOptionDescStrRefs[8][4]`: 2D StrRef lookup table indexed by `[nSelected][nCurVal]`.
 * 
 * Algorithm & Side Effects:
 * 1. When unlocked (`!m_bOptionLocked && (!g_pGameApp->m_bJadeMasterLocked || m_bDebugJadeMaster)`), constructs a stack `CGameOptions` (`0x220` bytes) and calls `LoadFromIni()`.
 * 2. Iterates `0 .. m_nOptionCount - 1`, checking each row widget's `m_nOptionId` (`+0x1c4`); for IDs `0x9b` and `0xa4`, updates the matching spinner's `m_nValue` (`+0x4c`) from `options.m_nOptionB0` (`+0xb0`) or `options.m_nOptionB8` (`+0xb8`), and calls `UpdateOptionRow(0, m_aRows.GetAt(i))`.
 * 3. Updates `m_DescBox` via `SetStrRef(g_aOptionDescStrRefs[nSelected][nCurVal])`. For the difficulty row (`nSelected == 0`), dims (`0.3f`) or enables (`1.0f`) spinner alpha (`+0x1e4`) for Jade Master (`nCurVal == 3`) and displays either the debug override text string or StrRefs `0x1fcea` / `0x1fceb` / `0x1fc9a`.
 * 4. When locked, pushes modal dialog screen `7` via `m_pOwner->GetScreenManager()`, sets mode `1`, and displays StrRef `0x1fcea` (Jade Master locked) or `0x6d8e`/`0x6d8f` based on `CGameState::m_bCannotChangeDifficulty` (`+0x588`).
 * 
 * Compiler Codegen Notes:
 * - Uses `/GS` security cookie around the `0x220`-byte `CGameOptions` local and two C++ EH states (0 for `CGameOptions`, 1 for the implicit temporary `CExoString` passed to `m_DescBox.SetText("...")`).
 * - Storing the case value in `int nVal` inside `switch` lets MSVC tail-merge `m_aSpinners.GetAt(i)->m_nValue = nVal` while keeping `m_aRows` in `ebx` and `nVal` in `ebp`.
 * - Assigning `CGuiScreenManager* pMgr = m_pOwner->GetScreenManager();` before `pMgr->GetScreen(7)` forces the virtual call `call DWORD PTR [edx]` before `push 7`.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
};

struct CGameOptions {
    unsigned char m_pad00[0xb0];
    int m_nOptionB0;
    int m_nOptionB4;
    int m_nOptionB8;
    int m_anKeyBindings[10];
    unsigned char m_padE4[0x13c]; // total 0x220

    CGameOptions();
    ~CGameOptions();
    void LoadFromIni();
};

struct CGuiOptionWidget {
    unsigned char m_pad00[0x1c4];
    int m_nOptionId;
};

struct CGuiOptionRow {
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
    virtual CGuiOptionWidget* GetWidget();
};

struct CGuiSpinner {
    unsigned char m_pad00[0x4c];
    int m_nValue;
    unsigned char m_pad50[0x194];
    float m_fAlpha;
};

template <typename T>
struct CGuiWidgetList {
    unsigned char m_pad00[0x10];
    T* GetAt(int nIndex);
};

struct CGuiTextBox {
    unsigned char m_pad00[0x10];
    void SetStrRef(int nStrRef);
    void SetText(const CExoString& sText);
};

struct CGuiDialog {
    void SetMode(int nMode);
    void SetMessageStrRef(int nStrRef);
};

struct CGuiScreenManager {
    void PushScreen(int nScreenId, int nFlag);
    CGuiDialog* GetScreen(int nScreenId);
};

struct CGuiPanelOwner {
    virtual CGuiScreenManager* GetScreenManager();
};

struct CGameState {
    unsigned char m_pad00[0x588];
    int m_bCannotChangeDifficulty;
};

struct CWorldClient {
    CGameState* GetGameState();
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CWorldClient* m_pWorldClient;
    unsigned char m_padA4[0xeca8];
    int m_bHasMasterSave;
    int m_bJadeMasterLocked;
};

extern CGameApp* g_pGameApp;
extern int g_nOptionsResetEventTag;
extern int g_aOptionDescStrRefs[8][4];

struct CGuiOptionsSubPanel {
    unsigned char m_pad00[0x28];
    CGuiPanelOwner* m_pOwner;
    unsigned char m_pad2C[0xec4];
    CGuiWidgetList<CGuiOptionRow> m_aRows;
    unsigned char m_padF00[0x50e];
    short m_nSelectedOption;
    unsigned char m_pad1410[0x2c];
    CGuiWidgetList<CGuiSpinner> m_aSpinners;
    unsigned char m_pad144C[0x4e0];
    int m_nOptionCount;
    unsigned char m_pad1930[0x210];
    CGuiTextBox m_DescBox;
    unsigned char m_pad1B50[0x21c];
    int m_bOptionLocked;
    int m_bDebugJadeMaster;

    void UpdateOptionRow(int nFlag, CGuiOptionRow* pRow);
    void HandleEvent(void* pSender, void* pEventTag);
};

void CGuiOptionsSubPanel::HandleEvent(void* pSender, void* pEventTag) {
    if (pEventTag != (void*)1 && pEventTag != &g_nOptionsResetEventTag) {
        return;
    }

    if (!m_bOptionLocked && (!g_pGameApp->m_bJadeMasterLocked || m_bDebugJadeMaster)) {
        CGameOptions options;
        options.LoadFromIni();

        for (int i = 0; i < m_nOptionCount; ++i) {
            CGuiOptionRow* pRow = m_aRows.GetAt(i);
            int nVal;
            switch (pRow->GetWidget()->m_nOptionId) {
                case 0x9b:
                    nVal = options.m_nOptionB0;
                    m_aSpinners.GetAt(i)->m_nValue = nVal;
                    break;
                case 0xa4:
                    nVal = options.m_nOptionB8;
                    m_aSpinners.GetAt(i)->m_nValue = nVal;
                    break;
            }
            UpdateOptionRow(0, m_aRows.GetAt(i));
        }

        int nSelected = m_nSelectedOption;
        CGuiSpinner* pSpinner = m_aSpinners.GetAt(nSelected);
        int nCurVal = pSpinner->m_nValue;
        m_DescBox.SetStrRef(g_aOptionDescStrRefs[nSelected][nCurVal]);

        if (nSelected == 0) {
            if (nCurVal == 3) {
                if (m_bDebugJadeMaster) {
                    pSpinner->m_fAlpha = 1.0f;
                } else {
                    pSpinner->m_fAlpha = 0.3f;
                }
                if (g_pGameApp->m_bHasMasterSave || m_bDebugJadeMaster) {
                    if (m_bDebugJadeMaster) {
                        m_DescBox.SetText("Ability to change in and out of Jade Master difficulty is currently enabled for debugging purposes.");
                    } else if (g_pGameApp->m_bJadeMasterLocked) {
                        m_DescBox.SetStrRef(0x1fcea);
                    } else if (g_pGameApp->m_bHasMasterSave) {
                        m_DescBox.SetStrRef(0x1fceb);
                    } else {
                        m_DescBox.SetStrRef(0x1fc9a);
                    }
                }
            } else {
                if (g_pGameApp->m_bJadeMasterLocked && !m_bDebugJadeMaster) {
                    pSpinner->m_fAlpha = 0.3f;
                } else {
                    pSpinner->m_fAlpha = 1.0f;
                }
            }
        }
    } else {
        CGameState* pState = g_pGameApp->m_pWorldClient->GetGameState();
        int nStrRef;
        if (g_pGameApp->m_bJadeMasterLocked && !m_bDebugJadeMaster) {
            nStrRef = 0x1fcea;
        } else {
            nStrRef = (pState->m_bCannotChangeDifficulty) ? 0x6d8e : 0x6d8f;
        }
        m_pOwner->GetScreenManager()->PushScreen(7, 0);
        CGuiScreenManager* pMgr = m_pOwner->GetScreenManager();
        CGuiDialog* pDialog = pMgr->GetScreen(7);
        pDialog->SetMode(1);
        pDialog->SetMessageStrRef(nStrRef);
    }
}
