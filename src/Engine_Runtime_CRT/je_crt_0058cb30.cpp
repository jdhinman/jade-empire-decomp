// Function: je_crt_0058cb30
// Address:  0x0058cb30 (830 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:22:10.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058cb30
/*
 * Notes:
 * Updates and repositions the hover tooltip window for a martial-style or technique slot in CGuiStylePanel::UpdateTooltip(int nSlotIndex) (Jade Empire GUI subsystem).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (CGuiStylePanel*): panel width at +0x0c; `m_aTabs` (CExoArrayList<CGuiStyleTab*>) at +0x898; `m_aSlots` (CExoArrayList<CGuiStyleSlot>) at +0x8a4; embedded `m_TooltipWindow` (CGuiWindow) at +0x16e8 with visibility bit 0x2 in `m_nFlags` at +0x1720 (+0x38 within window); `m_TooltipBorder` at +0x17d8; `m_TooltipTextBox` at +0x1844; `m_TooltipText` at +0x18a0; `m_nSelectedTab` at +0x2484; `m_nTooltipSlotIndex` at +0x2488; `m_nActiveTab` at +0x24a4; `m_nSplitIndex` at +0x24b8.
 * - `nSlotIndex`: hovered slot index, or -1 to clear/hide the tooltip.
 * 
 * Algorithm & Side Effects:
 * 1. If `nSlotIndex == -1`, clears flag bit 2 on `m_TooltipWindow` and returns immediately.
 * 2. Bounds-checks `nSlotIndex < m_aSlots.m_nLength`; returns without modifying visibility if out of range.
 * 3. Reads `m_aTabs[m_nActiveTab]->m_fAlpha` (+0x310) via checked array access (asserting `../commoninclude\exobase.h` line 0x72b on invalid index). If `m_fAlpha > 0.95f` and `!IsSlotAvailable(nSlotIndex)`, hides the tooltip and returns.
 * 4. Marks the tooltip visible (`pTooltip->m_nFlags |= 2`), copies the slot's `CGuiRect` (+0x04) and `m_nEntryId` (+0x4c), and resolves the active tab's category name (`+0x2f8`) through `g_pAppManager->m_pDataManager->FindCategory`.
 * 5. Branches on `nSlotIndex >= m_nSplitIndex` to query resource type 2 (combat style record via vtable +0x18, validated with +0x94, title via +0x48) or resource type 11 (technique record via vtable +0x30, data pointer check +0x58, value-returned `CTlkString` title). Missing or invalid records exit cleanly after unwinding `sTitle`.
 * 6. Populates `m_TooltipText` with `sTitle.GetString(0)`, sizes the tooltip box (clamping text width to 200 px plus twice the border size, then computing wrapped height plus twice the border size), centers it horizontally beneath the slot using arithmetic right shifts (`>> 1`), clamps horizontal bounds to `[0, m_nWidth - tooltipRect.m_nWidth]`, and records `m_nTooltipSlotIndex = nSlotIndex`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /EHsc` with 3-state SEH guarding the local `CTlkString` and two temporary string returns sharing stack slot `[esp+0x18]`.
 * - `CGuiRect`'s default constructor body initializing `m_nHeight`, `m_nWidth`, `m_nTop`, `m_nLeft` in reverse order reproduces both the reverse zero-stores before `GetString(0)` and `c2.dll`'s `SymCmp` ordering for `lea ebx, [ecx+edx*1]`.
 * - Holding `CGuiWindow* pTooltip = &m_TooltipWindow` and flipping `pTooltip->m_nFlags |= 2u` before copying `slotRect` preserves exact `ebx/esi/ebp/edi` coloring and the 0x50-byte stack frame.
 */

#include <stddef.h>

class CExoAssertHandler {
public:
    void AssertFail(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0;
    int m_nPad4;
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    ~CExoString();
};

class CTlkString : public CExoString {
public:
    int m_nStrRef;
    int m_nGender;

    CTlkString() : m_nStrRef(-1), m_nGender(1) {}
    CTlkString& operator=(const CTlkString& other);
    CExoString GetString(int nGender);
};

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;

    CGuiRect() {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

class CGuiWindow {
public:
    virtual void Destroy();
    virtual void SetRect(const CGuiRect* pRect);
    int m_nPad04[13];
    unsigned int m_nFlags;
};

class CGuiBorder {
public:
    int m_nPad[20];
    int GetBorderSize();
};

class CGuiTextBox {
public:
    int GetTextHeight(int nWidth);
    int GetTextWidth(int nFlags);
};

class CGuiTextControl {
public:
    void SetText(const CExoString& sText);
};

class CStyleRecord {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual const CTlkString* GetTitle(); // +0x48
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual void Pad90();
    virtual int IsValid(); // +0x94
};

class CTechniqueRecord {
public:
    int m_nPad00[22];
    void* m_pData; // +0x58

    CTlkString GetTitle();
};

class CGameResourceEntry {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual CStyleRecord* GetStyleRecord(); // +0x18
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual CTechniqueRecord* GetTechniqueRecord(); // +0x30
};

class CDataManager {
public:
    int FindCategory(const CExoString* pCategoryName);
    CGameResourceEntry* GetResourceEntry(int nCategory, int nType, int nEntryId, int bCreate);
};

class CAppManager {
public:
    int m_nPad00[40];
    CDataManager* m_pDataManager; // +0xa0
};

extern CAppManager* g_pAppManager;

class CGuiStyleTab {
public:
    int m_nPad00[190];
    CExoString m_sCategoryName; // +0x2f8
    int m_nPad304[3];
    float m_fAlpha; // +0x310
};

struct CGuiStyleSlot {
    int m_nFlags;
    CGuiRect m_Rect; // +0x04
    int m_nPad14[14];
    int m_nEntryId; // +0x4c
    int m_nPad50[104];
};

template <typename T>
class CExoArrayList {
public:
    int m_nLength;
    int m_nAllocSize;
    T* m_pElements;

    T& operator[](int nIndex);
    T& GetChecked(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pExoBase->m_pAssertHandler->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiStylePanel {
public:
    int m_nPad00[3];
    int m_nWidth; // +0x0c
    int m_nPad10[546];
    CExoArrayList<CGuiStyleTab*> m_aTabs; // +0x898
    CExoArrayList<CGuiStyleSlot> m_aSlots; // +0x8a4
    int m_nPad8b0[910];
    CGuiWindow m_TooltipWindow; // +0x16e8
    int m_nPad1724[45];
    CGuiBorder m_TooltipBorder; // +0x17d8
    int m_nPad1828[7];
    CGuiTextBox m_TooltipTextBox; // +0x1844
    int m_nPad1848[22];
    CGuiTextControl m_TooltipText; // +0x18a0
    int m_nPad18a4[760];
    int m_nSelectedTab; // +0x2484
    int m_nTooltipSlotIndex; // +0x2488
    int m_nPad248c[6];
    int m_nActiveTab; // +0x24a4
    int m_nPad24a8[4];
    int m_nSplitIndex; // +0x24b8

    int IsSlotAvailable(int nSlotIndex);
    void UpdateTooltip(int nSlotIndex);
};

void CGuiStylePanel::UpdateTooltip(int nSlotIndex) {
    if (nSlotIndex == -1) {
        m_TooltipWindow.m_nFlags &= ~2u;
        return;
    }

    if (nSlotIndex >= m_aSlots.m_nLength) {
        return;
    }

    if (m_aTabs.GetChecked(m_nActiveTab)->m_fAlpha > 0.95f && !IsSlotAvailable(nSlotIndex)) {
        m_TooltipWindow.m_nFlags &= ~2u;
        return;
    }

    CGuiWindow* pTooltip = &m_TooltipWindow;
    pTooltip->m_nFlags |= 2u;

    CGuiRect slotRect = m_aSlots[nSlotIndex].m_Rect;
    CTlkString sTitle;

    int nEntryId = m_aSlots[nSlotIndex].m_nEntryId;
    CDataManager* pDataMgr = g_pAppManager->m_pDataManager;
    int nCategory = pDataMgr->FindCategory(&m_aTabs[m_nSelectedTab]->m_sCategoryName);

    if (nSlotIndex >= m_nSplitIndex) {
        CDataManager* pMgr = g_pAppManager->m_pDataManager;
        CGameResourceEntry* pRes = pMgr->GetResourceEntry(nCategory, 2, nEntryId, 1);
        if (!pRes) {
            return;
        }
        CStyleRecord* pStyle = pRes->GetStyleRecord();
        if (!pStyle || !pStyle->IsValid()) {
            return;
        }
        sTitle = *pStyle->GetTitle();
    } else {
        CDataManager* pMgr = g_pAppManager->m_pDataManager;
        CGameResourceEntry* pRes = pMgr->GetResourceEntry(nCategory, 11, nEntryId, 1);
        if (!pRes) {
            return;
        }
        CTechniqueRecord* pTech = pRes->GetTechniqueRecord();
        if (!pTech || !pTech->m_pData) {
            return;
        }
        sTitle = pTech->GetTitle();
    }

    CGuiRect tooltipRect;

    m_TooltipText.SetText(sTitle.GetString(0));

    tooltipRect.m_nTop = slotRect.m_nHeight + slotRect.m_nTop;

    int nWidth = m_TooltipTextBox.GetTextWidth(1);
    if (nWidth > 200) {
        nWidth = 200;
    }
    tooltipRect.m_nWidth = m_TooltipBorder.GetBorderSize() * 2 + nWidth;
    pTooltip->SetRect(&tooltipRect);

    tooltipRect.m_nHeight = m_TooltipTextBox.GetTextHeight(tooltipRect.m_nWidth) + m_TooltipBorder.GetBorderSize() * 2;
    tooltipRect.m_nLeft = slotRect.m_nLeft + (slotRect.m_nWidth >> 1) - (tooltipRect.m_nWidth >> 1);
    pTooltip->SetRect(&tooltipRect);

    if (tooltipRect.m_nWidth + tooltipRect.m_nLeft > m_nWidth) {
        tooltipRect.m_nLeft = m_nWidth - tooltipRect.m_nWidth;
        pTooltip->SetRect(&tooltipRect);
    } else if (tooltipRect.m_nLeft < 0) {
        tooltipRect.m_nLeft = 0;
        pTooltip->SetRect(&tooltipRect);
    }

    m_nTooltipSlotIndex = nSlotIndex;
}
