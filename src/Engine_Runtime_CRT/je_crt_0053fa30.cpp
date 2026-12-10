// Function: je_crt_0053fa30
// Address:  0x0053fa30 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:07:55.684Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053fa30
/*
 * Notes:
 * CGuiDialogScreen::OnNavigationInput translates vertical directional navigation inputs on a dialog screen into scroll-up or scroll-down commands dispatched to the embedded scroll list at offset +0x23B4.
 * 
 * Parameters: int nDirX (unused horizontal axis) and int nDirY (vertical input code: -1 or -3 for scroll up, 1 or 3 for scroll down).
 * 
 * Algorithm: if nDirY equals -1 or -3, tail-calls virtual m_scrollList.HandleCommand(13, 1) (vtable offset +0x18 on m_scrollList at this + 0x23B4). Otherwise, if nDirY equals 1 or 3, tail-calls m_scrollList.HandleCommand(25, 1). For all other values of nDirY, returns without taking action.
 * 
 * Under MSVC 7.1 /O2, because both branches end in a virtual call with identical 8-byte stack-argument layout (two int arguments matching this function's own ret 0x8 frame), the compiler optimizes both into sibling tail jumps overwriting [esp+0x4] and [esp+0x8] in place before jmp [reg+0x18], matching all 20 instructions with zero stack delta.
 */

class CGuiScrollList {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14();
    virtual void HandleCommand(int nCommand, int nParam);
};

class CGuiDialogScreen {
public:
    int m_nPad0[2285];
    CGuiScrollList m_scrollList;

    void OnNavigationInput(int nDirX, int nDirY);
};

void CGuiDialogScreen::OnNavigationInput(int nDirX, int nDirY) {
    if (nDirY == -1 || nDirY == -3) {
        m_scrollList.HandleCommand(13, 1);
    } else if (nDirY == 1 || nDirY == 3) {
        m_scrollList.HandleCommand(25, 1);
    }
}
