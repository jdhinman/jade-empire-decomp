// Function: je_crt_00556180
// Address:  0x00556180 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:36:19.471Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556180
/*
 * Notes:
 * CUIFocusMenu::HandlePreviousFocus(void* pSender, int32_t nDirection) (0x00556180, 150 bytes) handles backward focus cycling across five embedded UI menu widgets whenever nDirection == -1.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CUIFocusMenu panel instance.
 *   - vtable +0x08 (SetFocusedWidget(CUIWidget* pWidget, int32_t bNotify)): switches active keyboard/controller focus to pWidget with bNotify = 0.
 *   - +0x2c (CUIWidget* m_pFocusedWidget): pointer to the currently focused child widget.
 *   - +0xd4 (CUIWidget m_aWidgets[5]): five contiguous 0x2c4-byte embedded widgets at offsets +0xd4, +0x398, +0x65c, +0x920, and +0xbe4.
 * - pSender (stack +0x4): unused event sender pointer.
 * - nDirection (stack +0x8, int32_t): navigation delta; only -1 (0xffffffff) triggers focus cycling.
 * 
 * Algorithm & Side Effects:
 * When nDirection == -1, compares m_pFocusedWidget against the five embedded widget addresses in order (&m_aWidgets[4], [0], [1], [2], [3]) and focuses the preceding widget cyclically (4->3, 0->4, 1->0, 2->1, 3->2), defaulting to &m_aWidgets[3] if none match.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) tail-calls SetFocusedWidget via jmp DWORD PTR [eax+0x8] on the four edx-argument branches while sharing a single non-tail call DWORD PTR [edx+0x8] block between the two esi-argument branches (&m_aWidgets[1] -> [0] and &m_aWidgets[3] -> [2]).
 */

struct CUIWidget {
    uint8_t m_data[0x2c4];
};

class CUIFocusMenu {
public:
    uint8_t    m_pad04[0x28];
    CUIWidget* m_pFocusedWidget;
    uint8_t    m_pad30[0xa4];
    CUIWidget  m_aWidgets[5];

    virtual void Slot00();
    virtual void Slot01();
    virtual void SetFocusedWidget(CUIWidget* pWidget, int32_t bNotify);

    void HandlePreviousFocus(void* pSender, int32_t nDirection);
};

void CUIFocusMenu::HandlePreviousFocus(void* pSender, int32_t nDirection) {
    if (nDirection == -1) {
        if (m_pFocusedWidget == &m_aWidgets[4]) {
            SetFocusedWidget(&m_aWidgets[3], 0);
        } else if (m_pFocusedWidget == &m_aWidgets[0]) {
            SetFocusedWidget(&m_aWidgets[4], 0);
        } else if (m_pFocusedWidget == &m_aWidgets[1]) {
            SetFocusedWidget(&m_aWidgets[0], 0);
        } else if (m_pFocusedWidget == &m_aWidgets[2]) {
            SetFocusedWidget(&m_aWidgets[1], 0);
        } else if (m_pFocusedWidget == &m_aWidgets[3]) {
            SetFocusedWidget(&m_aWidgets[2], 0);
        } else {
            SetFocusedWidget(&m_aWidgets[3], 0);
        }
    }
}
