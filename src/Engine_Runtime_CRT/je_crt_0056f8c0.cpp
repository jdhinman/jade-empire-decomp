// Function: je_crt_0056f8c0
// Address:  0x0056f8c0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:32:35.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f8c0
/*
 * Notes:
 * Subsystem: GUI Listbox Input / Previous-Scroll Handler (Engine_Runtime_CRT.cpp).
 * Role: Handles directional/button input events for a GUI list panel's previous-item scroll trigger; if the event originated from a focused or associated scroll control and matches one of four valid repeat/trigger input codes, scrolls the list backward by `-1`.
 * 
 * Parameters & Key Struct Offsets (`CGuiListPanel*` in `ecx`):
 * - `+0x810`: `CGuiControl m_sharedControl` (shared list container control whose address is compared against `pControl`).
 * - `+0xd5c`: `int m_nScrollState` (scroll state passed by pointer to `ScrollList(-1, &m_nScrollState)` at `0x56f810`).
 * - `+0x1c70`: `CGuiControl m_prevControl` (embedded previous-button control matched against `pControl`).
 * - `pControl` (`CGuiControl*`, `[esp+0x4]`): event source control; virtual `+0x44` (`IsPrimaryFocus`) and `+0x50` (`IsSecondaryFocus`) are queried first.
 * - `nInputCode` (`int`, `[esp+0x8]`): input event code; triggers scroll when equal to `1`, `3`, `-1`, or `-3`.
 * 
 * Algorithm & Companion Function:
 * Short-circuit evaluates `pControl->IsPrimaryFocus() || pControl->IsSecondaryFocus() || pControl == &m_prevControl || pControl == &m_sharedControl`. When satisfied and `nInputCode` is in `{1, 3, -1, -3}`, invokes `ScrollList(-1, &m_nScrollState)`. Directly paired with its twin `OnScrollNext` (`0x56f920`), which compares against `+0x1e60` and passes direction `+1`. Modders remapping gamepad/keyboard list scrolling can adjust the accepted input codes `{1, 3, -1, -3}` or step direction `-1`.
 */

class CGuiControl {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40();
    virtual int IsPrimaryFocus();     // +0x44
    virtual void V48(); virtual void V4c();
    virtual int IsSecondaryFocus();   // +0x50
};

class CGuiListPanel {
public:
    unsigned char m_pad00[0x810];
    CGuiControl m_sharedControl;      // +0x810
    unsigned char m_pad814[0x548];
    int m_nScrollState;               // +0xd5c
    unsigned char m_padd60[0xf10];
    CGuiControl m_prevControl;        // +0x1c70

    void ScrollList(int nDirection, int* pScrollState);
    void OnScrollPrev(CGuiControl* pControl, int nInputCode);
};

void CGuiListPanel::OnScrollPrev(CGuiControl* pControl, int nInputCode) {
    if (pControl->IsPrimaryFocus() || pControl->IsSecondaryFocus() ||
        pControl == &m_prevControl || pControl == &m_sharedControl) {
        if (nInputCode == 1 || nInputCode == 3 || nInputCode == -1 || nInputCode == -3) {
            ScrollList(-1, &m_nScrollState);
        }
    }
}
