// Function: je_crt_00555a70
// Address:  0x00555a70 (400 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:10:17.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555a70
/*
 * Notes:
 * CGuiOneLabelPanel::CGuiOneLabelPanel constructs a single-label GUI panel in the Aurora UI subsystem, loading its "onelabel" GUI layout resource, configuring its embedded CGuiLabel ("Label1"), and sizing the panel to its initial dimensions.
 * 
 * Parameters & Key Offsets:
 * - pGuiManager (CGuiManager*, stack arg, ret 0x4): passed to base CGuiPanel::CGuiPanel (0x51A260, size 0xD8, dtor 0x51A2C0, EH state 0).
 * - CGuiPanel: m_nWidth at +0x0C, m_nHeight at +0x10.
 * - CGuiOneLabelPanel: installs vtable 0x6FD038; m_label (CGuiLabel) at +0xD8 (ctor 0x525A20, dtor 0x525960, EH state 1), with bitfield at +0x598 (label +0x4C0: clears bit 0, sets bit 1).
 * - Local CGuiLabelData (0x2B4 bytes at [esp+0x1C]): inherits CGuiControlData (0x1F0 bytes, ctor 0x513D20, dtor 0x513DF0, containing a char[] buffer triggering /GS) plus CGuiBorder m_border at +0x1F0 (0xC4 bytes, ctor 0x528630, dtor 0x526C80), with vtable 0x6F5D00 and inline compiler-generated destructor.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs CGuiLabelData labelData on the stack.
 * 2. Loads the "onelabel" GUI layout via LoadLayout(CGuiResRef("onelabel")) (0x51B970), loads control data for "Label1" via LoadControlData(&labelData, CExoStr("Label1"), 1) (0x51D3D0), and finalizes layout loading via FinishLoadLayout() (0x51D390).
 * 3. Initializes m_label via virtual SetupFromData (vtable +0x74) with labelData fields (+0x15C, +0x98, +0x1F0) and flags (1, 1, 0), updates m_label bitfields at +0x598, applies control data (0x51CBD0), registers m_label via AddControl (0x51D460), and calls Resize(m_nWidth, m_nHeight) (0x555840).
 * 
 * Compiler Codegen Notes:
 * - Placing the char[] /GS buffer in CGuiControlData and using uint32_t[4] for CGuiResRef reproduces exact /GS stack ordering (labelData at -0x2C4, this at -0x2C8, resLayout/sLabelName at -0x2D8) and all 6 EH states for a 95/95 match.
 */

#include "je_common.h"

struct CGuiResRef {
    uint32_t m_nData[4];
    CGuiResRef(const char* szResRef);
};

class CExoStr {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nHash;

    CExoStr(const char* szText);
    ~CExoStr();
};

class CGuiBorder {
public:
    unsigned char m_pad00[0xc4];

    CGuiBorder();
    ~CGuiBorder();
};

class CGuiControlData {
public:
    virtual ~CGuiControlData();
    CGuiControlData();

    char m_pad04[0x94];
    uint32_t m_field98;
    unsigned char m_pad9c[0xc0];
    uint32_t m_field15C;
    unsigned char m_pad160[0x90];
};

class CGuiLabelData : public CGuiControlData {
public:
    CGuiBorder m_border;

    CGuiLabelData() : CGuiControlData(), m_border() {}
};

class CGuiLabel {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void SetupFromData(
        void* pField15C,
        void* pField98,
        CGuiBorder* pBorder,
        int32_t bFlag1,
        int32_t bFlag2,
        int32_t bFlag3
    );

    CGuiLabel();
    ~CGuiLabel();

    unsigned char m_pad04[0x4bc];
    uint32_t m_bFlag0 : 1;
    uint32_t m_bFlag1 : 1;
    uint32_t m_nFlagsRest : 30;
};

class CGuiManager;

class CGuiPanel {
public:
    virtual ~CGuiPanel();
    CGuiPanel(CGuiManager* pGuiManager);

    unsigned char m_pad04[0x8];
    int32_t m_nWidth;
    int32_t m_nHeight;
    unsigned char m_pad14[0xc4];

    void LoadLayout(const CGuiResRef& resLayout);
    void LoadControlData(CGuiControlData* pData, const CExoStr& sName, int32_t bFlag);
    void FinishLoadLayout();
    void ApplyControlData(CGuiControlData* pData);
    void AddControl(CGuiLabel* pControl);
};

class CGuiOneLabelPanel : public CGuiPanel {
public:
    CGuiLabel m_label;

    CGuiOneLabelPanel(CGuiManager* pGuiManager);
    void Resize(int32_t nWidth, int32_t nHeight);
};

CGuiOneLabelPanel::CGuiOneLabelPanel(CGuiManager* pGuiManager)
    : CGuiPanel(pGuiManager)
    , m_label()
{
    CGuiLabelData labelData;
    {
        CGuiResRef resLayout("onelabel");
        LoadLayout(resLayout);
    }
    {
        CExoStr sLabelName("Label1");
        LoadControlData(&labelData, sLabelName, 1);
    }
    FinishLoadLayout();
    m_label.SetupFromData(
        &labelData.m_field15C,
        &labelData.m_field98,
        &labelData.m_border,
        1,
        1,
        0
    );
    m_label.m_bFlag0 = 0;
    m_label.m_bFlag1 = 1;
    ApplyControlData(&labelData);
    AddControl(&m_label);
    Resize(m_nWidth, m_nHeight);
}
