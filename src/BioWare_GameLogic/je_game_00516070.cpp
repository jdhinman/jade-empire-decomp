// Function: je_game_00516070
// Address:  0x00516070 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:45:55.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00516070
/*
 * Notes:
 * CGuiCompositePanel::RenderPanel (BioWare_GameLogic.cpp, 0x00516070, 296 bytes) updates layout and renders a clipped composite GUI panel: background control, overlay-flagged controls in its dynamic control array, embedded 0x98-byte child slot widgets, and foreground control.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CGuiCompositePanel* instance:
 *   - +0x04/+0x08/+0x0C/+0x10: m_nX, m_nY, m_nWidth, m_nHeight (uint32_t) panel clip dimensions.
 *   - +0x30: m_aControls (CGuiControlArray / CExoArrayList<CGuiChildControl*>) with bounds assert at ../commoninclude\exobase.h line 0x72B.
 *   - +0x50: m_nAlpha (uint32_t) opacity parameter passed to BeginGuiClipRect.
 *   - +0x54: m_ClipRect (12 bytes) clip region descriptor pointer.
 *   - +0x60: m_pBackground (CGuiChildControl*) background widget rendered via vtable +0x0C.
 *   - +0x810: m_Foreground (embedded 0x98-byte CGuiChildControl) foreground widget rendered via vtable +0x0C.
 *   - +0x8AC: m_aSlots (array of embedded 0x98-byte CGuiChildControl widgets), count stored at +0x1290 (m_nSlotCount).
 * - CGuiChildControl (0x98 bytes): vtable +0x0C RenderControl(float), vtable +0x2C RenderOverlay(float), m_nControlFlags at +0x38 (bit 0x02 enables overlay render pass).
 * - fDeltaTime (float): elapsed frame delta passed to each child render call.
 * 
 * Algorithm & Side Effects:
 * Calls UpdateLayout(), caches m_aControls.m_nCount, and opens a scissor/clip region via BeginGuiClipRect. If visible (non-zero return), renders m_pBackground, loops through m_aControls invoking RenderOverlay(fDeltaTime) for every non-null control with bit 0x02 set, iterates m_aSlots[0..m_nSlotCount-1] calling RenderControl(fDeltaTime), renders m_Foreground, and closes the clip region via EndGuiClipRect().
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) hoists m_aControls.m_nCount into ebx across BeginGuiClipRect, uses stride-0x98 pointer advancement (add edi, 0x98) over m_aSlots, and matches all 99 instructions on the first compile.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SRectBounds {
    uint32_t m_aData[4];
};

extern int32_t __cdecl BeginGuiClipRect(uint32_t x, uint32_t y, uint32_t w, uint32_t h, SRectBounds* pClip, int32_t nFlag, uint32_t nAlpha);
extern void __cdecl EndGuiClipRect();

class CGuiChildControl {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {}
    virtual void RenderControl(float fDeltaTime) {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {}
    virtual void RenderOverlay(float fDeltaTime) {}

    uint8_t m_pad04[0x34];
    uint8_t m_nControlFlags;
    uint8_t m_pad39[0x5F];
};

class CGuiControlArray {
public:
    int32_t m_nCount;
    int32_t m_nAlloc;
    CGuiChildControl** m_ppElements;

    CGuiChildControl*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFailed(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_ppElements[nIndex];
    }
};

class CGuiCompositePanel {
public:
    uint32_t m_nField00;
    uint32_t m_nX;
    uint32_t m_nY;
    uint32_t m_nWidth;
    uint32_t m_nHeight;
    uint8_t m_pad14[0x1C];
    CGuiControlArray m_aControls;
    uint8_t m_pad3C[0x14];
    uint32_t m_nAlpha;
    uint8_t m_ClipRect[0x0C];
    CGuiChildControl* m_pBackground;
    uint8_t m_pad64[0x7AC];
    CGuiChildControl m_Foreground;
    uint8_t m_pad8A8[0x04];
    CGuiChildControl m_aSlots[16];
    uint8_t m_pad122C[0x64];
    int32_t m_nSlotCount;

    void UpdateLayout();
    void RenderPanel(float fDeltaTime);
};

void CGuiCompositePanel::RenderPanel(float fDeltaTime) {
    UpdateLayout();
    int32_t nControlCount = m_aControls.m_nCount;
    if (BeginGuiClipRect(m_nX, m_nY, m_nWidth, m_nHeight, (SRectBounds*)m_ClipRect, 0, m_nAlpha)) {
        m_pBackground->RenderControl(fDeltaTime);
        for (int32_t i = 0; i < nControlCount; ++i) {
            if (m_aControls[i] && (m_aControls[i]->m_nControlFlags & 2)) {
                m_aControls[i]->RenderOverlay(fDeltaTime);
            }
        }
        for (int32_t j = 0; j < m_nSlotCount; ++j) {
            m_aSlots[j].RenderControl(fDeltaTime);
        }
        m_Foreground.RenderControl(fDeltaTime);
        EndGuiClipRect();
    }
}
