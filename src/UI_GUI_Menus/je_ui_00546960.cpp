// Function: je_ui_00546960
// Address:  0x00546960 (670 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:03:32.965Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00546960
/*
 * Notes:
 * CGuiStyleMenu::OnMenuButtonEvent (UI_GUI_Menus.cpp, VA 0x00546960, 670 bytes, __thiscall ret 8) handles button activation events for a style/slot selection GUI menu.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): CGuiStyleMenu instance. Focused widget pointer at +0x2C; three 0x2C4-byte action buttons at +0x2228, +0x24EC, and +0x27B0 (state bitfield at +0x38); three 0x54C-strided slot widget flag fields at +0x10C, +0x658, and +0xBA4; 0x54C-strided slot array at +0xB3E (int16_t style/item type); status label at +0x3478; selected index at +0x34BC; style-name lookup table at +0x34C0; confirmation mode flag at +0x6778.
 * - `nControlId` ([ebp+8]): unused control ID.
 * - `pEventTag` ([ebp+0xC]): activation trigger tag (matched against literal 1 or global event tag at 0x0075B528).
 * 
 * Algorithm & Edge Cases:
 * 1. Returns immediately if focus is currently on any of the three action buttons (+0x2228, +0x24EC, +0x27B0).
 * 2. Reads `m_aSlots[m_nSelectedSlot].m_nStyleType`. If it is 0x1D or 0x0D, opens modal panel 7 via the GUI manager (`SetPanelVisible(7, 0)`, `GetPanel(7)`), sets modal flag 1 and StrRef 0x1FE6E, and registers menu callbacks for events 5 and 0x29.
 * 3. Otherwise, zeroes a 128-byte stack buffer, validates `pEventTag` and `m_bConfirmMode == 1`, fetches localized format StrRef 0x1FE5A (for types 4..0x0B) or 0x1FE5B (otherwise) via CTlkTable (clearing alternate flag +0x0C), formats the looked-up name with `sprintf`, updates the status label, refreshes layout, and resets bitfield state flags (clearing bits 3..5, setting bit 2) on all six widgets.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 /O2 /GS /EHsc /G7: 0x54C indexing decomposes into shift/add/lea, /GS places `char szStyleName[128]` adjacent to the stack cookie above `uint32_t aFormattedBuf[32]`, and individual bitfield assignments prevent hoisting the +0xBA4 load above the +0x658 store.
 */

typedef int int32_t;
typedef short int16_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" {
    int32_t __cdecl sprintf(char* dst, const char* fmt, ...);
    void* __cdecl memset(void* dst, int32_t val, uint32_t size);
}

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nExtra;
    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    const char* CStr() const;
};

struct CTlkString {
    uint32_t m_aData[4];
    CTlkString();
    ~CTlkString();
    const char* CStr() const;
};

struct CTlkTable {
    uint8_t m_pad[0x0c];
    uint8_t m_bUseAlternate;
    void FetchString(int32_t nStrRef, CTlkString* pOut, int32_t nGender, int32_t bStripTokens);
    void GetString(int32_t nStrRef, CTlkString* pOut, int32_t nGender, int32_t bStripTokens) {
        m_bUseAlternate = 0;
        FetchString(nStrRef, pOut, nGender, bStripTokens);
    }
};

struct CAppTlkHolder {
    uint32_t m_pad[4];
    CTlkTable* m_pTlkTable;
};

extern CAppTlkHolder* g_pTlkApp;

struct CPanelEventRouter {
    void RegisterHandler(int32_t nEventId, void* pTarget, void* pCallback);
};

struct CGuiPanel {
    uint8_t m_pad[0x2c4];
    CPanelEventRouter m_eventRouter;
    void SetModalFlag(int32_t bModal);
    void SetMessageStrRef(int32_t nStrRef);
};

struct CGuiManager {
    void SetPanelVisible(int32_t nPanelId, int32_t bVisible);
    CGuiPanel* GetPanel(int32_t nPanelId);
};

struct CAppGuiHolder {
    uint8_t m_pad[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CAppGuiHolder* g_pGuiApp;
extern void* g_pfnConfirmCallbackA;
extern void* g_pfnConfirmCallbackB;
extern int32_t g_nActivateEventTag;

struct CWidgetStateFlags {
    uint32_t m_nBaseFlags : 2;
    uint32_t m_bEnabled : 1;
    uint32_t m_bHighlight : 1;
    uint32_t m_bPressed : 1;
    uint32_t m_bFocused : 1;
    uint32_t m_nReserved : 26;

    void SetIdleEnabled() {
        m_bEnabled = 1;
        m_bHighlight = 0;
        m_bPressed = 0;
        m_bFocused = 0;
    }
};

struct CGuiWidget {
    uint8_t m_padHead[0x38];
    CWidgetStateFlags m_flags;
    uint8_t m_padTail[0x2c4 - 0x3c];
};

struct CGuiTextLabel {
    void SetText(const CExoString& sText);
};

struct CStyleNameLookup {
    void GetStyleName(int32_t nStyleType, char* szOutBuffer);
};

struct CStyleListSlot {
    int16_t m_nStyleType;
    uint8_t m_pad[0x54c - 2];
};

struct CGuiStyleMenu {
    union {
        struct {
            uint8_t m_pad0[0x2c];
            CGuiWidget* m_pFocusedWidget;
            uint8_t m_pad1[0x10c - 0x30];
            CWidgetStateFlags m_primarySlotFlags;
            uint8_t m_pad2[0x658 - 0x110];
            CWidgetStateFlags m_secondarySlotFlags;
            uint8_t m_pad3[0xba4 - 0x65c];
            CWidgetStateFlags m_tertiarySlotFlags;
            uint8_t m_pad4[0x2228 - 0xba8];
            CGuiWidget m_actionBtnA;
            CGuiWidget m_actionBtnB;
            CGuiWidget m_actionBtnC;
            uint8_t m_pad5[0x3478 - (0x27b0 + 0x2c4)];
            CGuiTextLabel m_statusLabel;
            uint8_t m_pad6[0x34bc - 0x3478 - 1];
            int32_t m_nSelectedSlot;
            CStyleNameLookup m_styleLookup;
            uint8_t m_pad7[0x6778 - 0x34c0 - 1];
            int32_t m_bConfirmMode;
        };
        struct {
            uint8_t m_padSlots[0xb3e];
            CStyleListSlot m_aSlots[8];
        };
    };

    void RefreshMenuLayout();
    void OnMenuButtonEvent(int32_t nControlId, const void* pEventTag);
};

void CGuiStyleMenu::OnMenuButtonEvent(int32_t nControlId, const void* pEventTag) {
    CGuiWidget* pFocused = m_pFocusedWidget;
    CGuiWidget* pBtnA = &m_actionBtnA;
    if (pFocused == pBtnA) {
        return;
    }
    CGuiWidget* pBtnB = &m_actionBtnB;
    if (pFocused == pBtnB) {
        return;
    }
    CGuiWidget* pBtnC = &m_actionBtnC;
    if (pFocused == pBtnC) {
        return;
    }

    int32_t nStyleType = m_aSlots[m_nSelectedSlot].m_nStyleType;
    if (nStyleType != 0x1d && nStyleType != 0x0d) {
        char szStyleName[128];
        uint32_t aFormattedBuf[32];
        memset(aFormattedBuf, 0, sizeof(aFormattedBuf));

        if (pEventTag == (const void*)1 || pEventTag == &g_nActivateEventTag) {
            if (m_bConfirmMode == 1) {
                if (nStyleType >= 4 && nStyleType <= 0x0b) {
                    CTlkString sFormat;
                    g_pTlkApp->m_pTlkTable->GetString(0x1fe5a, &sFormat, 0, 1);
                    m_styleLookup.GetStyleName(nStyleType, szStyleName);
                    sprintf((char*)aFormattedBuf, sFormat.CStr(), szStyleName);
                } else {
                    CTlkString sFormat;
                    g_pTlkApp->m_pTlkTable->GetString(0x1fe5b, &sFormat, 0, 1);
                    m_styleLookup.GetStyleName(nStyleType, szStyleName);
                    sprintf((char*)aFormattedBuf, sFormat.CStr(), szStyleName);
                }
                {
                    CExoString sFormatted((char*)aFormattedBuf);
                    m_statusLabel.SetText(sFormatted);
                }
                RefreshMenuLayout();
                m_primarySlotFlags.SetIdleEnabled();
                m_secondarySlotFlags.SetIdleEnabled();
                m_tertiarySlotFlags.SetIdleEnabled();
                pBtnA->m_flags.SetIdleEnabled();
                pBtnB->m_flags.SetIdleEnabled();
                pBtnC->m_flags.SetIdleEnabled();
            }
        }
    } else {
        g_pGuiApp->m_pGuiManager->SetPanelVisible(7, 0);
        CGuiPanel* pPanel = g_pGuiApp->m_pGuiManager->GetPanel(7);
        pPanel->SetModalFlag(1);
        pPanel->SetMessageStrRef(0x1fe6e);
        pPanel->m_eventRouter.RegisterHandler(5, this, &g_pfnConfirmCallbackA);
        pPanel->m_eventRouter.RegisterHandler(0x29, this, &g_pfnConfirmCallbackB);
    }
}
