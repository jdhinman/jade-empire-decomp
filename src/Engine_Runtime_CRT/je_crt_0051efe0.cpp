// Function: je_crt_0051efe0
// Address:  0x0051efe0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:58:24.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051efe0
/*
 * Notes:
 * CGuiHighlightControl::RenderControl (0x0051EFE0, 93 bytes, Engine_Runtime_CRT.cpp) renders a selectable/highlighted GUI control by drawing its base widget, choosing between selected or normal background surfaces, and overlaying its foreground surface.
 * 
 * Parameters & Layout:
 * - this (CGuiHighlightControl*): GUI control subclass with vtable slot +0x30 (RenderBase(void*)), flag word m_nControlFlags at +0x38 (bit 0x1 indicates selected/highlighted state), and three embedded CGuiRenderSurface members at +0xA8 (m_NormalSurface), +0x16C (m_SelectedSurface), and +0x230 (m_ForegroundSurface), each implementing virtual Render(void*) at vtable +0x0C.
 * - pRenderCtx (void*): GUI rendering context forwarded to each surface (ret 0x4).
 * 
 * Algorithm & Side Effects:
 * Invokes virtual RenderBase(pRenderCtx) (vtable +0x30), then tests m_nControlFlags & 1 (+0x38). When set, renders m_SelectedSurface (+0x16C) followed by m_ForegroundSurface (+0x230); otherwise renders m_NormalSurface (+0xA8) followed by m_ForegroundSurface (+0x230).
 * 
 * Modding & Codegen Notes:
 * Direct twin of CGuiToggleControl::RenderControl (0x0051ECF0) with shifted surface member offsets (+0xA8/+0x16C/+0x230). Placing a single shared m_ForegroundSurface.Render(pRenderCtx) after the if/else triggers MSVC 7.1's hoisted push edi and tail-duplicated epilogue.
 */

#include "je_common.h"

class CGuiRenderSurface {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Render(void* pRenderCtx);
};

class CGuiHighlightControl {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void RenderBase(void* pRenderCtx) = 0;

    unsigned char m_pad04[0x34];
    unsigned int m_nControlFlags;
    unsigned char m_pad3C[0x6C];
    CGuiRenderSurface m_NormalSurface;
    unsigned char m_padAC[0xC0];
    CGuiRenderSurface m_SelectedSurface;
    unsigned char m_pad170[0xC0];
    CGuiRenderSurface m_ForegroundSurface;

    void RenderControl(void* pRenderCtx);
};

void CGuiHighlightControl::RenderControl(void* pRenderCtx) {
    RenderBase(pRenderCtx);
    if (m_nControlFlags & 1) {
        ((CGuiRenderSurface*)&m_SelectedSurface)->Render(pRenderCtx);
    } else {
        ((CGuiRenderSurface*)&m_NormalSurface)->Render(pRenderCtx);
    }
    ((CGuiRenderSurface*)&m_ForegroundSurface)->Render(pRenderCtx);
}
