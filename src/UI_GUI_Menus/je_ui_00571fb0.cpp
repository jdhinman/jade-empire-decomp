// Function: je_ui_00571fb0
// Address:  0x00571fb0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:51:22.195Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571fb0
/*
 * Notes:
 * Role & Subsystem:
 * Mouse-wheel scroll dispatcher (CGuiScrollPanel::OnMouseWheel) in the BioWare Aurora GUI menu subsystem (UI_GUI_Menus.cpp). Inspects the signed wheel delta in an incoming input event payload and delegates to either the upward scroll handler (0x571f10) or downward scroll handler (0x571e70).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the owning CGuiScrollPanel instance.
 * - nInputId ([esp+0x4]): Input event/action identifier forwarded unchanged to the target scroll handler.
 * - pEvent ([esp+0x8]): Pointer to SMouseWheelEvent containing signed 32-bit m_nWheelDelta at offset +0x38.
 * 
 * Algorithm & Side Effects:
 * Reads pEvent->m_nWheelDelta (+0x38). If strictly greater than 0, calls this->OnScrollUp(nInputId, 1) (0x571f10); otherwise calls this->OnScrollDown(nInputId, -1) (0x571e70). All list/panel scrolling and audio feedback occur inside the target handler.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) compiles both branches into in-place tail calls: loads pEvent into EAX, compares DWORD PTR [eax+0x38] against 0 with jle, overwrites [esp+0x8] with 1 or -1 while preserving ECX (this) and [esp+0x4] (nInputId), and jumps directly to 0x571f10 or 0x571e70.
 */

struct SMouseWheelEvent {
    unsigned char m_pad00[0x38];
    int m_nWheelDelta;
};

class CGuiScrollPanel {
public:
    void OnScrollUp(int nInputId, int nDirection);
    void OnScrollDown(int nInputId, int nDirection);
    void OnMouseWheel(int nInputId, SMouseWheelEvent* pEvent);
};

void CGuiScrollPanel::OnMouseWheel(int nInputId, SMouseWheelEvent* pEvent) {
    if (pEvent->m_nWheelDelta > 0) {
        OnScrollUp(nInputId, 1);
    } else {
        OnScrollDown(nInputId, -1);
    }
}
