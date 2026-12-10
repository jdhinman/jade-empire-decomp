// Function: je_crt_0051ecf0
// Address:  0x0051ecf0 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:56:42.137Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ecf0
/*
 * Notes:
 * CGuiToggleControl::RenderControl (0x0051ECF0, 93 bytes, Engine_Runtime_CRT.cpp) renders a toggleable GUI widget by invoking its base render pass followed by either its active or inactive visual surface and a shared overlay surface.
 * 
 * Parameters & Layout:
 * - this (CGuiToggleControl*): GUI control subclass with vtable slot +0x30 (RenderBase(void*)), bitfield/flag word m_nControlFlags at +0x38 (bit 0x1 selects active state), and three embedded CGuiRenderSurface members at +0x98 (m_InactiveSurface), +0x15C (m_OverlaySurface), and +0x1F0 (m_ActiveSurface), each implementing virtual Render(void*) at vtable +0x0C.
 * - pRenderCtx (void*): GUI rendering context forwarded to each surface (ret 0x4).
 * 
 * Algorithm & Side Effects:
 * First calls virtual RenderBase(pRenderCtx) (vtable +0x30). Next tests bit 0 of m_nControlFlags (+0x38): if set, renders m_ActiveSurface (+0x1F0) followed by m_OverlaySurface (+0x15C); otherwise renders m_InactiveSurface (+0x98) followed by m_OverlaySurface (+0x15C).
 * 
 * Modding & Codegen Notes:
 * Paired with sibling CGuiHighlightControl::RenderControl (0x0051EFE0). Under MSVC 7.1 /O2, placing a single shared m_OverlaySurface.Render(pRenderCtx) after the if/else causes the compiler to hoist push edi above je and tail-duplicate the overlay render and epilogue into both branches.
 */

#include "je_common.h"

class CGuiRenderSurface {
public:
    virtual void Pad00();
    virtual void Pad01();
    virtual void Pad02();
    virtual void Render(void* pRenderCtx);
};

class CGuiToggleControl {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void RenderBase(void* pRenderCtx) = 0;

    unsigned char m_pad04[0x34];
    unsigned int m_nControlFlags;
    unsigned char m_pad3C[0x5C];
    CGuiRenderSurface m_InactiveSurface;
    unsigned char m_pad9C[0xC0];
    CGuiRenderSurface m_OverlaySurface;
    unsigned char m_pad160[0x90];
    CGuiRenderSurface m_ActiveSurface;

    void RenderControl(void* pRenderCtx);
};

void CGuiToggleControl::RenderControl(void* pRenderCtx) {
    RenderBase(pRenderCtx);
    if (m_nControlFlags & 1) {
        ((CGuiRenderSurface*)&m_ActiveSurface)->Render(pRenderCtx);
    } else {
        ((CGuiRenderSurface*)&m_InactiveSurface)->Render(pRenderCtx);
    }
    ((CGuiRenderSurface*)&m_OverlaySurface)->Render(pRenderCtx);
}
