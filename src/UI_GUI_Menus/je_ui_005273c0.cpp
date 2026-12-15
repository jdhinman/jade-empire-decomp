// Function: je_ui_005273c0
// Address:  0x005273c0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:00:40.556Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005273c0
/*
 * Notes:
 * CGuiControl::GetSurfaceRect (UI_GUI_Menus.cpp, __thiscall, ECX=this, 1 hidden sret arg, ret 0x4) returns a 16-byte CGuiRect describing the surface bounds of a GUI control.
 * 
 * Layout & Interfaces:
 * - this+0x68 (IGuiSurface* m_pSurface): optional backing surface object pointer.
 *   - vtable+0x08 (slot 2): int32_t GetHeight()
 *   - vtable+0x0C (slot 3): int32_t GetWidth()
 * - Return value (CGuiRect, 16 bytes, returned via hidden sret pointer at [esp+0x14] after 4 pushes; EAX returns sret):
 *   - +0x00 (int32_t m_nLeft): always 0
 *   - +0x04 (int32_t m_nTop): always 0
 *   - +0x08 (int32_t m_nWidth): surface width (vtable+0x0C), or 0 if m_pSurface is null
 *   - +0x0C (int32_t m_nHeight): surface height (vtable+0x08), or 0 if m_pSurface is null
 * 
 * Algorithm & Edge Cases:
 * Zero-initializes all four fields of a local CGuiRect. If m_pSurface is non-null, queries width via vtable slot 3 and height via vtable slot 2 (reloading m_pSurface from this+0x68 before each virtual call). Copies the 4 fields into the caller-supplied sret buffer and returns the sret pointer in EAX.
 * 
 * Codegen Notes:
 * Initializing the fields in reverse order (m_nHeight, m_nWidth, m_nTop, m_nLeft) causes MSVC 7.1 (/O2) to scalar-replace the struct into EAX/EDI/EBX/EBP in the exact zeroing order (EBP, EAX, EDI, EBX) and reuse EBP for the null check against this+0x68.
 */

#include "je_common.h"

struct CGuiRect
{
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class IGuiSurface
{
public:
    virtual void VFunc0() = 0;
    virtual void VFunc1() = 0;
    virtual int32_t GetHeight() = 0;
    virtual int32_t GetWidth() = 0;
};

class CGuiControl
{
public:
    uint8_t      m_pad00[0x68]; // 0x00 .. 0x67
    IGuiSurface* m_pSurface;    // 0x68

    CGuiRect GetSurfaceRect();
};

CGuiRect CGuiControl::GetSurfaceRect()
{
    CGuiRect rect;
    rect.m_nHeight = 0;
    rect.m_nWidth = 0;
    rect.m_nTop = 0;
    rect.m_nLeft = 0;
    if (m_pSurface != 0)
    {
        rect.m_nWidth = m_pSurface->GetWidth();
        rect.m_nHeight = m_pSurface->GetHeight();
    }
    return rect;
}
