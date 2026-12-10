// Function: je_crt_005204e0
// Address:  0x005204e0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:56.980Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005204e0
/*
 * Notes:
 * CGuiScrollTextBox::SetTextSource (Engine_Runtime_CRT.cpp, 0x005204e0, 95 bytes) binds a new text/list data source to a scrollable GUI text control, resizes the control vertically to fit its content, and recalculates line metrics.
 * 
 * Parameters (thiscall, ret 0x4):
 * - pSource (void*): Data source bound to the embedded CGuiScrollData controller.
 * 
 * Key struct layout (CGuiScrollTextBox):
 * - vtable (+0x00): Slot 1 (+0x04) is virtual SetExtent(const SGuiExtent*).
 * - m_rcExtent (+0x04): 16-byte SGuiExtent (m_nLeft +0x04, m_nTop +0x08, m_nWidth +0x0C, m_nHeight +0x10).
 * - m_cTextBlock (+0x15C): Embedded CGuiTextBlock providing ComputeRequiredHeight(int) (0x5277c0).
 * - m_pFontMetrics (+0x1B4): Pointer to CGuiFontMetrics with virtual GetLineHeight() at vtable slot 19 (+0x4C).
 * - m_cScrollData (+0x1B8): Embedded scroll source helper with BindSource(void*) (0x529280).
 * - m_nLineHeight (+0x20C), m_nVisibleLineCount (+0x214): Cached vertical pagination metrics.
 * 
 * Algorithm and side effects:
 * Binds pSource, queries ComputeRequiredHeight(-1) into m_rcExtent.m_nHeight, resets m_nTop and m_nLeft to 0, calls virtual SetExtent(&m_rcExtent), fetches nLineHeight from m_pFontMetrics->GetLineHeight(), stores m_nLineHeight, and computes m_nVisibleLineCount = (uint32_t)m_rcExtent.m_nHeight / nLineHeight.
 * 
 * Compiler codegen notes:
 * Using unsigned 32-bit division emits xor edx, edx; div ecx cleanly with no sign-extension cdq and matches the single-register esi frame.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiTextBlock {
public:
    uint32_t m_pad00[(0x58) / 4];

    uint32_t ComputeRequiredHeight(int nMaxWidth);
};

class CGuiFontMetrics {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual uint32_t GetLineHeight(); // +0x4C (slot 19)
};

class CGuiScrollData {
public:
    uint32_t m_pad00[(0x54) / 4];

    void BindSource(void* pSource);
};

class CGuiScrollTextBox {
public:
    virtual void Unused00();
    virtual void SetExtent(const SGuiExtent* pExtent); // +0x04

    SGuiExtent m_rcExtent;          // +0x04 .. +0x14
    uint32_t m_pad14[(0x15C - 0x14) / 4];
    CGuiTextBlock m_cTextBlock;     // +0x15C .. +0x1B4
    CGuiFontMetrics* m_pFontMetrics;// +0x1B4
    CGuiScrollData m_cScrollData;   // +0x1B8 .. +0x20C
    uint32_t m_nLineHeight;         // +0x20C
    uint32_t m_pad210;              // +0x210
    uint32_t m_nVisibleLineCount;   // +0x214

    void SetTextSource(void* pSource);
};

void CGuiScrollTextBox::SetTextSource(void* pSource)
{
    m_cScrollData.BindSource(pSource);
    m_rcExtent.m_nHeight = (int)m_cTextBlock.ComputeRequiredHeight(-1);
    m_rcExtent.m_nTop = 0;
    m_rcExtent.m_nLeft = 0;
    SetExtent(&m_rcExtent);
    uint32_t nLineHeight = m_pFontMetrics->GetLineHeight();
    m_nLineHeight = nLineHeight;
    m_nVisibleLineCount = (uint32_t)m_rcExtent.m_nHeight / nLineHeight;
}
