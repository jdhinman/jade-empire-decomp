// Function: je_crt_0056efe0
// Address:  0x0056efe0 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:52:33.441Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056efe0
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiPauseMenu::OnControlFocus` (0x0056efe0, 243 bytes) is a `__thiscall` UI focus/selection callback in the pause/options menu subsystem (`Engine_Runtime_CRT.cpp` / GUI menus). When a menu control receives focus or selection feedback, it updates the contextual help text control (`m_cHelpText`) with the appropriate TLK string reference based on whether the Back button or a list entry is focused, and persists the last focused list index.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX` -> `ESI`): `CGuiPauseMenu*`:
 *   - vtable `+0x08` (slot 2): `UpdateSelection(void* pListBox, int32_t nFlag)`.
 *   - `+0x28` (`m_pPanelHolder`): Panel holder (vtable slot 0 `GetPanel()`, panel `+0x88` `m_nOverlayFlag`).
 *   - `+0x398` (`m_cBackButton`): Embedded `CGuiControl` back/exit button.
 *   - `+0x84c` (`m_cListBox`): Embedded list box containing `int16_t m_nSelectedIndex` at `+0xd6a` (offset `+0x51e` within the list box).
 *   - `+0xf50` (`m_cHelpText`): Embedded `CGuiHelpText` control updated via `SetTextStrRef` (`0x005292f0`).
 * - `pControl` (`CGuiControl*`, `[esp+0x4]`): Invoking control (vtable `+0x48` `IsSelectable()`).
 * - `nEvent` (`int32_t`, `[esp+0x8]`): Event code; values `<= 0` return immediately.
 * - `g_pClientExoApp` (0x0076c924): `+0xa0` `m_pClientState` (`+0x120` `m_nRestrictedMode`), `+0xb4` `m_pGuiManager` (`+0x88` `m_nOverlayActive`).
 * - `g_aMenuHelpStrRefs` (0x006ff148 base, indexed at `[nIndex+2]` / `0x6ff150` and `[nIndex+1]` / `0x6ff14c`) and `g_nLastSelectedMenuIndex` (0x0076cc80).
 * 
 * Algorithm & Side Effects:
 * 1. Returns early if `nEvent <= 0` or `!pControl->IsSelectable()`.
 * 2. If `pControl == &m_cBackButton`, sets `m_cHelpText` to StrRef `0x15a2a` when `GetPanel()->m_nOverlayFlag != 0`, else `0x1fc28`, and returns without touching `g_nLastSelectedMenuIndex`.
 * 3. Otherwise calls `UpdateSelection(&m_cListBox, 0)`, sign-extends `m_nSelectedIndex` into `nIndex`, and checks if `nIndex + 2 == 7` and `m_pGuiManager->m_nOverlayActive == 0`.
 * 4. In that special entry case, displays `g_aMenuHelpStrRefs[nIndex + 2]` when `m_pClientState->m_nRestrictedMode == 0` or StrRef `0x1b243` otherwise; for all other entries, displays `g_aMenuHelpStrRefs[nIndex + 1]`.
 * 5. Records `g_nLastSelectedMenuIndex = nIndex`.
 * 
 * Edge Cases & Compiler Codegen Details:
 * - MSVC 7.1 `/O2` keeps the explicit `lea edx, [edi+2]; cmp edx, 7` comparison from `nIndex + 2 == 7` and tail-duplicates the trailing `mov ds:<addr>, edi; pop edi; pop esi; ret 0x8` epilogue across all three list-entry branches.
 */

class CGuiControl {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17();
    virtual int32_t IsSelectable();
};

class CGuiPanel {
public:
    uint8_t m_pad00[0x88];
    int32_t m_nOverlayFlag;
};

class CGuiPanelHolder {
public:
    virtual CGuiPanel* GetPanel();
};

class CGuiHelpText {
public:
    void SetTextStrRef(int32_t nStrRef);
};

class CGuiManager {
public:
    uint8_t m_pad00[0x88];
    int32_t m_nOverlayActive;
};

class CClientState {
public:
    uint8_t m_pad00[0x120];
    int32_t m_nRestrictedMode;
};

class CClientExoApp {
public:
    uint8_t       m_pad00[0xa0];
    CClientState* m_pClientState;
    uint8_t       m_padA4[0x10];
    CGuiManager*  m_pGuiManager;
};

extern CClientExoApp* g_pClientExoApp;
extern int32_t g_aMenuHelpStrRefs[16];
extern int32_t g_nLastSelectedMenuIndex;

class CGuiPauseMenu {
public:
    uint8_t          m_pad04[0x24];
    CGuiPanelHolder* m_pPanelHolder;
    uint8_t          m_pad2c[0x36c];
    CGuiControl      m_cBackButton;
    uint8_t          m_pad39c[0x4b0];
    uint8_t          m_cListBox[0x51e];
    int16_t          m_nSelectedIndex;
    uint8_t          m_padD6c[0x1e4];
    CGuiHelpText     m_cHelpText;

    virtual void Slot00();
    virtual void Slot01();
    virtual void UpdateSelection(void* pListBox, int32_t nFlag);

    void OnControlFocus(CGuiControl* pControl, int32_t nEvent);
};

void CGuiPauseMenu::OnControlFocus(CGuiControl* pControl, int32_t nEvent) {
    if (nEvent <= 0) {
        return;
    }

    if (!pControl->IsSelectable()) {
        return;
    }

    if (pControl == &m_cBackButton) {
        if (m_pPanelHolder->GetPanel()->m_nOverlayFlag != 0) {
            m_cHelpText.SetTextStrRef(0x15a2a);
        } else {
            m_cHelpText.SetTextStrRef(0x1fc28);
        }
        return;
    }

    UpdateSelection(&m_cListBox, 0);

    int32_t nIndex = m_nSelectedIndex;
    if (nIndex + 2 == 7 && g_pClientExoApp->m_pGuiManager->m_nOverlayActive == 0) {
        if (g_pClientExoApp->m_pClientState->m_nRestrictedMode == 0) {
            m_cHelpText.SetTextStrRef(g_aMenuHelpStrRefs[nIndex + 2]);
        } else {
            m_cHelpText.SetTextStrRef(0x1b243);
        }
    } else {
        m_cHelpText.SetTextStrRef(g_aMenuHelpStrRefs[nIndex + 1]);
    }

    g_nLastSelectedMenuIndex = nIndex;
}
