// Function: je_crt_0056eb40
// Address:  0x0056eb40 (293 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:31:45.656Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056eb40
/*
 * Notes:
 * Subsystem & Role: Aurora GUI constructor for CGuiOneLabelPanel (derived from CGuiPanel), initializing a two-label panel from the "onelabel" GUI layout resource.
 * 
 * Parameters & Layout: __thiscall taking one stack argument (nParam) forwarded to CGuiPanel (base size 0xD8). CGuiPanel holds a 16-byte CGuiExtent (m_nLeft, m_nTop, m_nWidth, m_nHeight) at +0x04. CGuiOneLabelPanel embeds two 0x1F0-byte CGuiLabel members: m_labelPrimary at +0xD8 and m_labelSecondary at +0x2C8.
 * 
 * Algorithm & Side Effects:
 * Constructs CGuiPanel(nParam), installs the derived vtable, and default-constructs m_labelPrimary and m_labelSecondary (EH states 0..2). Loads "onelabel" via LoadLayout(const CResRefEx&), binds m_labelPrimary to "Label1" and m_labelSecondary to "Label2" (bRequired=1) via BindControl with temporary CExoStringEx conversions (EH states 3..4), calls FinalizeLayout(), disables m_labelPrimary via SetControlEnabled(&m_labelPrimary, 0), registers m_labelSecondary via RegisterControl(&m_labelSecondary), and applies initial dimensions via SetSize(extent.m_nWidth, extent.m_nHeight) from GetExtent().
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) overlays non-overlapping temporaries (CResRefEx, CExoStringEx, CGuiExtent) in a shared 16-byte stack slot alongside the 4-byte EH-saved `this` pointer (0x14 frame). Implicit const char* conversions emit `lea reg, [esp+...]; push reg` rather than pushing ctor EAX directly.
 */

#include "je_common.h"

struct CGuiExtent {
    int32_t m_nLeft;
    int32_t m_nTop;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringEx(const char* szText);
    ~CExoStringEx();
};

struct CResRefEx {
    char m_resRef[16];

    CResRefEx(const char* szResRef);
};

class CGuiLabel {
public:
    CGuiLabel();
    ~CGuiLabel();

    uint8_t m_pad[0x1f0];
};

class CGuiPanel {
public:
    CGuiPanel(uint32_t nParam);
    virtual ~CGuiPanel();

    void LoadLayout(const CResRefEx& resRef);
    void BindControl(CGuiLabel* pControl, const CExoStringEx& sName, int32_t bRequired);
    void FinalizeLayout();
    void SetControlEnabled(CGuiLabel* pControl, int32_t bEnabled);
    void RegisterControl(CGuiLabel* pControl);

    CGuiExtent GetExtent() const { return m_extent; }

    CGuiExtent m_extent;
    uint8_t m_pad14[0xc4];
};

class CGuiOneLabelPanel : public CGuiPanel {
public:
    CGuiOneLabelPanel(uint32_t nParam);
    virtual ~CGuiOneLabelPanel();

    void SetSize(int32_t nWidth, int32_t nHeight);

    CGuiLabel m_labelPrimary;
    CGuiLabel m_labelSecondary;
};

CGuiOneLabelPanel::CGuiOneLabelPanel(uint32_t nParam)
    : CGuiPanel(nParam),
      m_labelPrimary(),
      m_labelSecondary()
{
    LoadLayout("onelabel");
    BindControl(&m_labelPrimary, "Label1", 1);
    BindControl(&m_labelSecondary, "Label2", 1);
    FinalizeLayout();
    SetControlEnabled(&m_labelPrimary, 0);
    RegisterControl(&m_labelSecondary);
    CGuiExtent extent = GetExtent();
    SetSize(extent.m_nWidth, extent.m_nHeight);
}
