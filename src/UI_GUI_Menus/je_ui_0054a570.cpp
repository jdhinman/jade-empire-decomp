// Function: je_ui_0054a570
// Address:  0x0054a570 (336 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:35:54.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a570
/*
 * Notes:
 * CPanelCustomStats::SetDescription(int32_t nStrRef) (VA 0x0054a570, 336 bytes) populates the scrollable description box on the custom character-stats creation panel (cpanelcustomstats.cpp).
 * 
 * First, it clears the embedded CGuiScrollList m_listDescription at offset +0x4b8 via ClearItems() (0x00522230). It then queries m_pDescriptionProto (this+0x9dc) via virtual slot 16 (vtable+0x40, GetPrototype()), asserting via g_pExoBase->m_pDebug->Assert(0x2e1, ".\\cpanelcustomstats.cpp", "Custom Stats description has a bad prototype") (0x006531f0) if null.
 * 
 * Next, it allocates a 0x1f0-byte CGuiLabel with operator new (0x006b27aa) and constructs it via 0x00513d20 under an SEH unwind frame (state 0 -> -1). It initializes the label from the prototype via virtual slot 27 (vtable+0x6c, InitFromPrototype(&pProto->m_rect, pProto)) and sets its text StrRef on label+0x1b8 via SetStrRef (0x005292f0), falling back to StrRef 0x1fe63 when nStrRef is 0. It copies label->m_rect (+0x04), measures the wrapped text height via MeasureHeight(-1) (0x005277c0 on label+0x15c), applies the new extent through virtual slot 1 (SetExtent), and adds the label to m_listDescription via AddControl(pLabel, 1, 1, 0, 0, 1) (0x00523dd0). Finally, it sets or clears the scrollbar-visible bitfield (bit 15 at list+0x514, byte [ebx+0x515] bit 7) via inline SetScrollBarVisible depending on whether rect.m_nHeight > m_listDescription.m_rect.m_nHeight (this+0x4c8).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CGuiRect {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CGuiTextFormatter {
public:
    int32_t MeasureHeight(int32_t nMaxWidth);
};

class CGuiTextContent {
public:
    void SetStrRef(int32_t nStrRef);
};

class CGuiControl {
public:
    virtual ~CGuiControl();                                         // 0x00
    virtual void SetExtent(CGuiRect* pRect);                        // 0x04
    virtual void VSlot02(); virtual void VSlot03(); virtual void VSlot04(); virtual void VSlot05();
    virtual void VSlot06(); virtual void VSlot07(); virtual void VSlot08(); virtual void VSlot09();
    virtual void VSlot10(); virtual void VSlot11(); virtual void VSlot12(); virtual void VSlot13();
    virtual void VSlot14(); virtual void VSlot15();
    virtual CGuiControl* GetPrototype();                            // 0x40 (slot 16)
    virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19(); virtual void VSlot20();
    virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23(); virtual void VSlot24();
    virtual void VSlot25(); virtual void VSlot26();
    virtual void InitFromPrototype(CGuiRect* pRect, CGuiControl* pProto); // 0x6c (slot 27)

    CGuiRect m_rect; // 0x004
};

class CGuiLabel : public CGuiControl {
public:
    uint8_t m_pad014[0x148];       // 0x014 .. 0x15c
    CGuiTextFormatter m_formatter; // 0x15c
    uint8_t m_pad15d[0x5b];        // 0x15d .. 0x1b8
    CGuiTextContent m_content;     // 0x1b8
    uint8_t m_pad1b9[0x37];        // 0x1b9 .. 0x1f0

    CGuiLabel();
};

class CGuiScrollList : public CGuiControl {
public:
    uint8_t m_pad014[0x500];       // 0x014 .. 0x514
    uint32_t m_nFlagsLow : 15;     // 0x514 bits 0..14
    uint32_t m_bShowScrollBar : 1; // 0x514 bit 15 (0x8000 -> byte [0x515] bit 7)
    uint32_t m_nFlagsHigh : 16;    // 0x514 bits 16..31
    uint8_t m_pad518[0xc];         // 0x518 .. 0x524

    void ClearItems();
    void SetScrollBarVisible(int32_t bVis) { m_bShowScrollBar = bVis ? 1 : 0; }
    void AddControl(CGuiControl* const& pControl, int32_t nArg1, int32_t nArg2, int32_t nArg3, int32_t nArg4, int32_t nArg5);
};

class CPanelCustomStats {
public:
    uint8_t m_pad000[0x4b8];          // 0x000 .. 0x4b8
    CGuiScrollList m_listDescription; // 0x4b8 .. 0x9dc
    CGuiControl* m_pDescriptionProto; // 0x9dc

    void SetDescription(int32_t nStrRef);
};

void CPanelCustomStats::SetDescription(int32_t nStrRef) {
    m_listDescription.ClearItems();

    CGuiControl* pProto = m_pDescriptionProto->GetPrototype();
    if (!pProto) {
        g_pExoBase->m_pDebug->Assert(0x2e1, ".\\cpanelcustomstats.cpp", "Custom Stats description has a bad prototype");
    }

    CGuiControl* pLabel = new CGuiLabel();
    pLabel->InitFromPrototype(&pProto->m_rect, pProto);

    if (!nStrRef) {
        ((CGuiLabel*)pLabel)->m_content.SetStrRef(0x1fe63);
    } else {
        ((CGuiLabel*)pLabel)->m_content.SetStrRef(nStrRef);
    }

    CGuiRect rect = pLabel->m_rect;
    rect.m_nHeight = ((CGuiLabel*)pLabel)->m_formatter.MeasureHeight(-1);
    pLabel->SetExtent(&rect);

    m_listDescription.AddControl(pLabel, 1, 1, 0, 0, 1);

    if (rect.m_nHeight > m_listDescription.m_rect.m_nHeight) {
        m_listDescription.SetScrollBarVisible(1);
    } else {
        m_listDescription.SetScrollBarVisible(0);
    }
}
