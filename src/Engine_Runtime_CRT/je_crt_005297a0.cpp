// Function: je_crt_005297a0
// Address:  0x005297a0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:11:37.248Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005297a0
/*
 * Notes:
 * Subsystem: GUI control wrapper layout management (Engine_Runtime_CRT / CGuiControlWrapper).
 * Role: CGuiControlWrapper::SetBounds(const CGuiRect& rRect) updates the wrapper's cached bounding rectangle and propagates the new position and dimensions to the wrapped inner GUI control, triggering a refresh when the control has non-zero width and height.
 * Parameters and struct layout:
 * - this (ecx): CGuiControlWrapper instance. Field m_rcBounds (+0x04..+0x13) stores four 32-bit integers (m_nX, m_nY, m_nWidth, m_nHeight); m_pInnerControl (+0x58) points to the wrapped CGuiInnerControl.
 * - rRect ([esp+0x04]): const reference to the 16-byte CGuiRect specifying position and size.
 * - CGuiInnerControl vtable: RefreshControl(int) at +0x50, SetPosition(int, int) at +0x6C, SetSize(int, int) at +0x7C.
 * Algorithm and side effects:
 * Copies all four fields of rRect into m_rcBounds (+0x04..+0x10). If m_pInnerControl is non-null, calls SetPosition(rRect.m_nX, rRect.m_nY) and SetSize(rRect.m_nWidth, rRect.m_nHeight). It then re-checks m_pInnerControl and verifies both m_rcBounds.m_nHeight (+0x10) and m_rcBounds.m_nWidth (+0x0C) are non-zero before tail-calling m_pInnerControl->RefreshControl(-1).
 * Modding hooks and codegen details:
 * UI/widescreen mods resizing HUD widgets or dialog panels can adjust bounds here. MSVC 7.1 optimizes the final RefreshControl(-1) call into a sibling tail jump (`mov [esp+4], -1; jmp [edx+0x50]`) after restoring esi and edi.
 */

#include "je_common.h"

struct CGuiRect {
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
};

class CGuiInnerControl {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual void vfn14();
    virtual void vfn18();
    virtual void vfn1c();
    virtual void vfn20();
    virtual void vfn24();
    virtual void vfn28();
    virtual void vfn2c();
    virtual void vfn30();
    virtual void vfn34();
    virtual void vfn38();
    virtual void vfn3c();
    virtual void vfn40();
    virtual void vfn44();
    virtual void vfn48();
    virtual void vfn4c();
    virtual void RefreshControl(int nParam);
    virtual void vfn54();
    virtual void vfn58();
    virtual void vfn5c();
    virtual void vfn60();
    virtual void vfn64();
    virtual void vfn68();
    virtual void SetPosition(int nX, int nY);
    virtual void vfn70();
    virtual void vfn74();
    virtual void vfn78();
    virtual void SetSize(int nWidth, int nHeight);
};

class CGuiControlWrapper {
public:
    unsigned char m_pad00[0x4];
    CGuiRect m_rcBounds;
    unsigned char m_pad14[0x44];
    CGuiInnerControl* m_pInnerControl;

    void SetBounds(const CGuiRect& rRect);
};

void CGuiControlWrapper::SetBounds(const CGuiRect& rRect) {
    m_rcBounds = rRect;
    if (m_pInnerControl != 0) {
        m_pInnerControl->SetPosition(rRect.m_nX, rRect.m_nY);
        m_pInnerControl->SetSize(rRect.m_nWidth, rRect.m_nHeight);
        if (m_pInnerControl != 0 && m_rcBounds.m_nHeight != 0 && m_rcBounds.m_nWidth != 0) {
            m_pInnerControl->RefreshControl(-1);
        }
    }
}
