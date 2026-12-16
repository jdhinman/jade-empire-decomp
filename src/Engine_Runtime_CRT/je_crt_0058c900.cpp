// Function: je_crt_0058c900
// Address:  0x0058c900 (551 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:52:08.007Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058c900
/*
 * Notes:
 * Subsystem & Purpose: CPanelWorldMap::SetCurrentArea(int nAreaIndex) (VA 0x0058c900, 551 bytes, Engine_Runtime_CRT.cpp / BioWare GUI world map subsystem) updates the world-map area highlight box and floating tooltip label when hovering or selecting a world map destination, serving as the direct sibling of CPanelWorldMap::SetCurrentMapNote (0x0058cb30). Calling Convention & Registers: __thiscall (this in ECX, preserved in ESI; stack arg int nAreaIndex in EBX; callee-cleanup ret 0x4; void return; 0x30-byte local stack frame holding three 16-byte CGuiExtent structs: rcTooltip at [esp+0x10], rcHighlight at [esp+0x20], rcArea at [esp+0x30]). Struct Layouts & Callees: CPanelWorldMap inherits CGuiControl (vtable +0x04 SetExtent(CGuiExtent*), m_Extent at +0x04 with panel width at +0x0c) and contains m_aAreas (CExoArrayList<CGuiWorldMapArea*> at +0x898; bounds-checked operator[] asserts via g_pExoBase->m_pDebug->Assert at ../commoninclude\exobase.h line 0x72b, callee je_res_006531f0), m_AreaHighlight (+0xca8, extent at +0xcac), m_TooltipLabel (+0x16e8, visibility bit 0x2 at +0x1720, m_Border at +0x17d8 with GetBorderSize je_crt_00526c10, m_TextBox at +0x1844 with GetTextWidth je_ui_005277e0 and GetTextHeight je_ui_005277c0, m_TextField at +0x18a0 with SetTextByStrRef je_crt_005292f0), m_nSelectedAreaId (+0x247c), and m_nCurrentAreaIndex (+0x2484). Each CGuiWorldMapArea stores m_Extent (+0x2c4), m_nAreaNameStrRef (+0x2f4), and m_nAreaId (+0x30c). Edge Cases & Invariants: Passing nAreaIndex == -1 hides the tooltip (clears bit 0x2 at +0x1720) and returns immediately without touching m_nCurrentAreaIndex; indices >= m_aAreas.m_nCount return without modifying state; tooltip text width caps at 200 px and horizontal position clamps to [0, m_Extent.m_nWidth - rcTooltip.m_nWidth]. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen: Defining CGuiExtent's default constructor to zero m_nHeight, m_nWidth, m_nTop, m_nLeft in reverse order (matching sibling 0x0058cb30) both emits the reverse zero stores at [esp+0x1c..0x10] and orders c2.dll's SymCmp keys so rcTooltip.m_nWidth + rcTooltip.m_nLeft emits mov ecx,[esp+0x18]; mov edx,[esp+0x10]; lea ebp,[ecx+edx*1] for a 100% byte-identical match.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_Pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiExtent() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

class CGuiBorder {
public:
    int m_nBorderFlags;
    int GetBorderSize();
};

class CGuiTextBox {
public:
    int m_nLayoutFlags;
    int GetTextHeight(int nMaxWidth);
    int GetTextWidth(int nSingleLine);
};

class CGuiTextField {
public:
    int m_nFieldFlags;
    void SetTextByStrRef(int nStrRef);
};

class CGuiControl {
public:
    virtual void Destruct();
    virtual void SetExtent(CGuiExtent* pExtent);

    CGuiExtent m_Extent;
};

class CGuiAreaHighlight : public CGuiControl {
public:
    unsigned char m_Pad14[0xa2c];
};

class CGuiTooltipLabel : public CGuiControl {
public:
    unsigned char m_Pad14[0x24];
    unsigned int m_bEnabled : 1;
    unsigned int m_bVisible : 1;
    unsigned int m_nFlagRest : 30;
    unsigned char m_Pad3c[0xb4];
    CGuiBorder m_Border;             // +0xf0 (panel + 0x17d8)
    unsigned char m_PadF4[0x68];
    CGuiTextBox m_TextBox;           // +0x15c (panel + 0x1844)
    unsigned char m_Pad160[0x58];
    CGuiTextField m_TextField;       // +0x1b8 (panel + 0x18a0)
};

class CGuiWorldMapArea {
public:
    unsigned char m_Pad00[0x2c4];
    CGuiExtent m_Extent;             // +0x2c4
    unsigned char m_Pad2d4[0x20];
    int m_nAreaNameStrRef;           // +0x2f4
    unsigned char m_Pad2f8[0x14];
    int m_nAreaId;                   // +0x30c
};

class CPanelWorldMap : public CGuiControl {
public:
    unsigned char m_Pad14[0x884];
    CExoArrayList<CGuiWorldMapArea*> m_aAreas; // +0x898
    unsigned char m_Pad8a4[0x404];
    CGuiAreaHighlight m_AreaHighlight;         // +0xca8 (+0xcac m_Extent)
    CGuiTooltipLabel m_TooltipLabel;           // +0x16e8 (+0x1720 flags)
    unsigned char m_Pad18a4[0xbd8];
    int m_nSelectedAreaId;                     // +0x247c
    int m_nPad2480;
    int m_nCurrentAreaIndex;                   // +0x2484

    void SetCurrentArea(int nAreaIndex);
};

void CPanelWorldMap::SetCurrentArea(int nAreaIndex) {
    if (nAreaIndex == -1) {
        m_TooltipLabel.m_bVisible = 0;
        return;
    }

    if (nAreaIndex < m_aAreas.m_nCount) {
        m_TooltipLabel.m_bVisible = 1;
        CGuiTooltipLabel* pTooltip = &m_TooltipLabel;

        CGuiExtent rcArea = m_aAreas[nAreaIndex]->m_Extent;
        CGuiExtent rcHighlight = m_AreaHighlight.m_Extent;
        rcHighlight.m_nLeft = rcArea.m_nLeft - 4;
        rcHighlight.m_nTop = rcArea.m_nTop - 4;
        m_AreaHighlight.SetExtent(&rcHighlight);

        m_nSelectedAreaId = m_aAreas[nAreaIndex]->m_nAreaId;

        CGuiExtent rcTooltip;

        m_TooltipLabel.m_TextField.SetTextByStrRef(m_aAreas[nAreaIndex]->m_nAreaNameStrRef);

        rcTooltip.m_nTop = rcHighlight.m_nHeight + rcHighlight.m_nTop;

        int nTextWidth = m_TooltipLabel.m_TextBox.GetTextWidth(1);
        if (nTextWidth > 200) {
            nTextWidth = 200;
        }
        rcTooltip.m_nWidth = nTextWidth + m_TooltipLabel.m_Border.GetBorderSize() * 2;
        pTooltip->SetExtent(&rcTooltip);

        rcTooltip.m_nHeight = m_TooltipLabel.m_TextBox.GetTextHeight(rcTooltip.m_nWidth) + m_TooltipLabel.m_Border.GetBorderSize() * 2;
        rcTooltip.m_nLeft = (rcHighlight.m_nWidth >> 1) - (rcTooltip.m_nWidth >> 1) + rcHighlight.m_nLeft;
        pTooltip->SetExtent(&rcTooltip);

        if (rcTooltip.m_nWidth + rcTooltip.m_nLeft > m_Extent.m_nWidth) {
            rcTooltip.m_nLeft = m_Extent.m_nWidth - rcTooltip.m_nWidth;
            pTooltip->SetExtent(&rcTooltip);
        } else if (rcTooltip.m_nLeft < 0) {
            rcTooltip.m_nLeft = 0;
            pTooltip->SetExtent(&rcTooltip);
        }

        m_nCurrentAreaIndex = nAreaIndex;
    }
}
