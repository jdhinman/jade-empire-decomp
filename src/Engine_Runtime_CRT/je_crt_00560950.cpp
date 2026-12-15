// Function: je_crt_00560950
// Address:  0x00560950 (566 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:15:47.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00560950
/*
 * Notes:
 * CGuiDialogPanel::ShowSingleOption (Engine_Runtime_CRT.cpp, __thiscall, ECX=this, 2 stack args, ret 0x8, SEH) builds a single selectable option item in the dialog option list box and refreshes dialog panel visibility.
 * 
 * Parameters & Layout:
 * - pOptionText (const void*, [esp+0x5C]): text payload passed to CGuiTextField::SetText (+0x1B8).
 * - nOptionParam (int32_t, [esp+0x60]): option identifier stored at this+0xA04.
 * - CGuiDialogPanel fields: m_lstOptions (+0xD4, with m_nFlags at +0x38, m_rectItem at +0x4E0/this+0x5B4, m_nItemStyle at +0x524/this+0x5F8, m_fScrollX/Y at +0x538/+0x53C), m_ctrlPrimary (+0x620, flags +0x658), m_ctrlSecondary (+0x810, flags +0x848), m_bOptionVisible (+0xA00), m_nOptionParam (+0xA04), m_oidSpeaker (+0xA08), m_bHasOptions (+0xA24).
 * 
 * Algorithm & Side Effects:
 * Allocates a 1-element CExoArrayList<CGuiOptionItem*> and constructs a 0x2B8-byte CGuiOptionItem initialized with m_lstOptions.m_rectItem and m_nItemStyle. Sets text, resizes height to contentHeight + 2 * borderMargin, clears border textures via CExoResRefObj(""), registers callbacks 5 and 9, assigns aItems[0] (with exobase.h line 0x72B bounds check), populates and selects index 0 in m_lstOptions, hides m_ctrlPrimary/m_ctrlSecondary, updates layout, sets fade timers to 0.01f, and shows m_lstOptions.
 */

#include "je_common.h"

struct CExoAssertHandler
{
    void HandleAssert(int32_t nLine, const char* szFile, int32_t nParam);
};

struct CExoBase
{
    uint8_t            m_pad00[8];
    CExoAssertHandler* m_pAssert;
};

extern CExoBase* g_pExoBase;
extern uint32_t  g_oidInvalid;

struct CExoStringObj
{
    uint32_t m_data[3]; // 12 bytes
    CExoStringObj();
    ~CExoStringObj();
};

struct CExoResRefObj
{
    uint32_t m_data[4]; // 16 bytes
    CExoResRefObj& operator=(const char* szName);
};

struct CGuiRect
{
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;

    CGuiRect()
    {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

template <class T>
class CExoArrayList
{
public:
    int32_t m_nNum;
    int32_t m_nAllocated;
    T*      m_pArray;

    CExoArrayList()
        : m_nNum(0), m_nAllocated(0), m_pArray(0)
    {
    }

    ~CExoArrayList()
    {
        if (m_pArray != 0)
        {
            delete[] m_pArray;
        }
    }

    void Allocate(int32_t nSize);

    T& operator[](int32_t nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum)
        {
            g_pExoBase->m_pAssert->HandleAssert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pArray[nIndex];
    }
};

struct CGuiTextLayout
{
    uint8_t m_pad00[0x5C];
    int32_t GetContentHeight(int32_t nMaxWidth);
};

struct CGuiTextField
{
    uint8_t m_pad00[0x90];
    void SetText(const void* pText);
};

struct CGuiBorder
{
    uint8_t m_pad00[0x70];
    int32_t GetBorderMargin();
    void SetTexture(const CExoResRefObj& resRef, int32_t nFlags);
    void SetHighlightTexture(const CExoResRefObj& resRef, int32_t nFlags);
};

class CGuiControlBase
{
public:
    CGuiControlBase();

    virtual void VFunc00() {}
    virtual void SetRect(const CGuiRect* pRect) {} // 0x04 (slot 1)
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void InitControl(const CGuiRect* pRect, int32_t nParam) {} // 0x74 (slot 29)

    void RegisterCallback(int32_t nEventId, void* pTarget, void (*pfnCallback)());

    uint8_t        m_pad04[0x158]; // 0x04 .. 0x15B
    CGuiTextLayout m_textLayout;   // 0x15C .. 0x1B7
    CGuiTextField  m_textField;    // 0x1B8 .. 0x247
    CGuiBorder     m_border;       // 0x248 .. 0x2B7
}; // size = 0x2B8

class CGuiOptionItem : public CGuiControlBase
{
public:
    CGuiOptionItem() {}
};

class CGuiPanelControl
{
public:
    uint8_t m_pad00[0x38];
    int32_t m_nFlags;

    void SetVisible(int32_t bVisible)
    {
        if (bVisible)
        {
            m_nFlags |= 2;
        }
        else
        {
            m_nFlags &= ~2;
        }
    }
}; // size = 0x3C

class CGuiOptionList
{
public:
    uint8_t  m_pad00[0x38];  // 0x000 .. 0x037
    int32_t  m_nFlags;       // 0x038
    uint8_t  m_pad3C[0x4A4]; // 0x03C .. 0x4DF
    CGuiRect m_rectItem;     // 0x4E0 .. 0x4EF (this+0x5B4)
    uint8_t  m_pad4F0[0x34]; // 0x4F0 .. 0x523
    int32_t  m_nItemStyle;   // 0x524          (this+0x5F8)
    uint8_t  m_pad528[0x10]; // 0x528 .. 0x537
    float    m_fScrollX;     // 0x538
    float    m_fScrollY;     // 0x53C

    void SetItems(CExoArrayList<CGuiOptionItem*>* pItems, int32_t bA, int32_t bB, int32_t bC, int32_t bD);
    void SelectItem(int32_t nIndex, int32_t bFlag);

    void SetFade(float fTime)
    {
        m_fScrollY = fTime;
        m_fScrollX = fTime;
    }

    void SetVisible(int32_t bVisible)
    {
        if (bVisible)
        {
            m_nFlags |= 2;
        }
        else
        {
            m_nFlags &= ~2;
        }
    }
}; // size = 0x540

extern void OnDialogOptionCallback();

class CGuiDialogPanel
{
public:
    uint8_t          m_pad00[0xD4];    // 0x000 .. 0x0D3
    CGuiOptionList   m_lstOptions;     // 0x0D4 .. 0x613
    uint8_t          m_pad614[0x0C];   // 0x614 .. 0x61F
    CGuiPanelControl m_ctrlPrimary;    // 0x620 .. 0x65B (flags at 0x658)
    uint8_t          m_pad65C[0x1B4];  // 0x65C .. 0x80F
    CGuiPanelControl m_ctrlSecondary;  // 0x810 .. 0x84B (flags at 0x848)
    uint8_t          m_pad84C[0x1B4];  // 0x84C .. 0x9FF
    int32_t          m_bOptionVisible; // 0xA00
    int32_t          m_nOptionParam;   // 0xA04
    uint32_t         m_oidSpeaker;     // 0xA08
    uint8_t          m_padA0C[0x18];   // 0xA0C .. 0xA23
    int32_t          m_bHasOptions;    // 0xA24

    void UpdateDialogLayout(int32_t bFlag);
    void ShowSingleOption(const void* pOptionText, int32_t nOptionParam);
};

void CGuiDialogPanel::ShowSingleOption(const void* pOptionText, int32_t nOptionParam)
{
    CExoResRefObj resRef;
    CGuiRect rect;
    CExoArrayList<CGuiOptionItem*> aItems;
    CExoStringObj sUnused;

    int32_t nStyle = m_lstOptions.m_nItemStyle;
    rect = m_lstOptions.m_rectItem;
    aItems.Allocate(1);
    aItems.m_nNum = 1;

    CGuiOptionItem* pItem = new CGuiOptionItem();
    pItem->InitControl(&rect, nStyle);
    pItem->m_textField.SetText(pOptionText);

    rect.m_nHeight = pItem->m_textLayout.GetContentHeight(-1) + pItem->m_border.GetBorderMargin() * 2;
    pItem->SetRect(&rect);

    resRef = "";
    pItem->m_border.SetTexture(resRef, 0);
    resRef = "";
    pItem->m_border.SetHighlightTexture(resRef, 0);

    pItem->RegisterCallback(5, this, OnDialogOptionCallback);
    pItem->RegisterCallback(9, this, OnDialogOptionCallback);

    m_bHasOptions = 1;
    aItems[0] = pItem;

    m_lstOptions.SetItems(&aItems, 1, 0, 0, 1);
    m_lstOptions.SelectItem(0, 0);

    m_nOptionParam = nOptionParam;
    m_oidSpeaker = g_oidInvalid;
    m_bOptionVisible = 1;
    m_ctrlPrimary.SetVisible(0);
    m_ctrlSecondary.SetVisible(0);

    UpdateDialogLayout(0);
    m_lstOptions.SetFade(0.01f);
    m_lstOptions.SetVisible(1);
}
