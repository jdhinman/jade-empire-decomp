// Function: je_crt_0058bdd0
// Address:  0x0058bdd0 (399 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:17:24.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058bdd0
/*
 * Notes:
 * CGuiSelectionScreen::HandleFocusChange (Engine_Runtime_CRT.cpp / GUI screen focus handler, 0x0058bdd0, 399 bytes) updates the border and highlight textures on two embedded slot controls whenever UI focus shifts onto or away from the screen's three main action buttons.
 * 
 * Parameters & Key Struct Layout:
 * - Implicit `this` (CGuiSelectionScreen*) derives from `CGuiBaseScreen` and embeds two `CGuiSlotControl` panels at offsets +0x4B8 (`m_LeftPanelSlot`) and +0x6A8 (`m_RightPanelSlot`), plus three button controls at +0xE98 (`m_PrimaryButton`), +0x115C (`m_SecondaryButton`), and +0x1420 (`m_TertiaryButton`).
 * - `pControl` (`void*`) is the newly focused UI control, and `nFocusState` (`int`) is the focus transition state forwarded to `CGuiBaseScreen::OnControlFocusChanged` (`0x0051c970`).
 * - Each `CGuiSlotControl` resolves its `CGuiSubControl*` via vtable slot 16 (`+0x40`), which contains an embedded `CGuiBorderWidget` at offset +0xF0 exposing `SetHighlightTexture` (`0x00526ad0`) and `SetBorderTexture` (`0x00526a30`).
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether `pControl` points to `m_SecondaryButton`, `m_TertiaryButton`, or `m_PrimaryButton` (in that exact order).
 * 2. If focused on one of those three buttons, swaps both panels' highlight texture to `"UI_EX_BORDER2"` and border texture to `"UI_EX_BORDER1"` (index 0).
 * 3. Otherwise, resets both panels' highlight and border textures to `"MAINSELECT"` (index 0).
 * 4. Invokes the base class `OnControlFocusChanged(pControl, nFocusState)` to complete focus bookkeeping.
 * 
 * Modding & Codegen Notes:
 * - UI modders customizing selection highlight frames can override `"MAINSELECT"`, `"UI_EX_BORDER1"`, or `"UI_EX_BORDER2"` textures in override assets without altering screen logic.
 * - MSVC 7.1 `/O2` tail-merges the final `m_RightPanelSlot.SetSlotBorder(...)` call across both branches and reuses a single 16-byte stack slot (`esp+0x10`) for all 8 `CExoResRef` temporaries without emitting a `/GS` buffer cookie.
 */

#include "je_common.h"

class CExoResRef {
public:
    unsigned int m_nData[4];
    CExoResRef(const char* szName);
};

class CGuiBorderWidget {
public:
    void SetHighlightTexture(const CExoResRef& resName, int nIndex);
    void SetBorderTexture(const CExoResRef& resName, int nIndex);
};

struct CGuiSubControl {
    unsigned char m_pad00[0xF0];
    CGuiBorderWidget m_Border;

    void SetHighlightTexture(const CExoResRef& resName) {
        m_Border.SetHighlightTexture(resName, 0);
    }

    void SetBorderTexture(const CExoResRef& resName) {
        m_Border.SetBorderTexture(resName, 0);
    }
};

class CGuiSlotControl {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02();
    virtual void Pad03(); virtual void Pad04(); virtual void Pad05();
    virtual void Pad06(); virtual void Pad07(); virtual void Pad08();
    virtual void Pad09(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13(); virtual void Pad14();
    virtual void Pad15();
    virtual CGuiSubControl* GetSubControl();

    void SetSlotHighlight(const CExoResRef& resName) {
        GetSubControl()->SetHighlightTexture(resName);
    }

    void SetSlotBorder(const CExoResRef& resName) {
        GetSubControl()->SetBorderTexture(resName);
    }
};

class CGuiBaseScreen {
public:
    void OnControlFocusChanged(void* pControl, int nFocusState);
};

class CGuiSelectionScreen : public CGuiBaseScreen {
public:
    unsigned char m_pad00[0x4B8];
    CGuiSlotControl m_LeftPanelSlot;
    unsigned char m_pad4BC[0x1EC];
    CGuiSlotControl m_RightPanelSlot;
    unsigned char m_pad6AC[0x7EC];
    unsigned char m_PrimaryButton[0x2C4];
    unsigned char m_SecondaryButton[0x2C4];
    unsigned char m_TertiaryButton[0x100];

    void HandleFocusChange(void* pControl, int nFocusState);
};

void CGuiSelectionScreen::HandleFocusChange(void* pControl, int nFocusState) {
    if (pControl == (void*)m_SecondaryButton ||
        pControl == (void*)m_TertiaryButton ||
        pControl == (void*)m_PrimaryButton) {
        m_LeftPanelSlot.SetSlotHighlight("UI_EX_BORDER2");
        m_LeftPanelSlot.SetSlotBorder("UI_EX_BORDER1");
        m_RightPanelSlot.SetSlotHighlight("UI_EX_BORDER2");
        m_RightPanelSlot.SetSlotBorder("UI_EX_BORDER1");
    } else {
        m_LeftPanelSlot.SetSlotHighlight("MAINSELECT");
        m_LeftPanelSlot.SetSlotBorder("MAINSELECT");
        m_RightPanelSlot.SetSlotHighlight("MAINSELECT");
        m_RightPanelSlot.SetSlotBorder("MAINSELECT");
    }
    OnControlFocusChanged(pControl, nFocusState);
}
