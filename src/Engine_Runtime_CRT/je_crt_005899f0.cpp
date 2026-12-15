// Function: je_crt_005899f0
// Address:  0x005899f0 (456 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:55:51.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005899f0
/*
 * Notes:
 * CGuiStyleLevelUp::~CGuiStyleLevelUp is the non-deleting destructor for the combat style level-up GUI panel (loaded from "lti_stylelevel" and invoked by its scalar deleting destructor in vtable 0x00700f60). It takes `this` in ECX with no stack parameters and tears down 23 embedded UI subobjects in reverse order before calling base CGuiPanel::~CGuiPanel.
 * 
 * Member layout (verified from constructor/destructor offsets):
 * - 0x0000 (0xd8 B): CGuiPanel base.
 * - 0x00d8..0x1247 (9 x 0x1f0 B): CGuiLabel widgets (lDescription, lCost, lCostNum, lOption1-3, lStyleName, lPoints, lPointsNum).
 * - 0x1248 (0x54c B): CGuiListBox (lbDesc); 0x1794 (0x2c4 B): CGuiButton (bIcon).
 * - 0x1a58..0x2217 (4 x 0x1f0 B): CGuiLabel stat headers (Power, Speed, Range, Special).
 * - 0x2218 (0x0c B): CExoArrayList<CGuiControlBase> with polymorphic array pointer at +0x2220.
 * - 0x2224..0x2ad3 (4 x 0x22c B): CGuiProgressBar meters (PBPower, PBSpeed, PBRange, PBSpecial).
 * - 0x2ad4..0x305b (2 x 0x2c4 B): CGuiButton controls (bUp, bDown); 0x305c: int selection; 0x3060: CGuiStyleData.
 * 
 * MSVC 7.1 emits a 23-state C++ EH frame (0x16 down to -1) and inlines ~CExoArrayList at state 0x0f: if [esi+0x2220] is non-null, it checks the array cookie at [ptr-4] and calls the virtual vector deleting destructor with flag 3, or operator delete directly when the count is zero. With an empty destructor body, no vtable rewrite is emitted.
 */

class CGuiControlBase {
public:
    virtual ~CGuiControlBase();
};

class CGuiPanel {
public:
    unsigned char m_pad[0xd8];
    ~CGuiPanel();
};

class CGuiLabel {
public:
    unsigned char m_pad[0x1f0];
    ~CGuiLabel();
};

class CGuiListBox {
public:
    unsigned char m_pad[0x54c];
    ~CGuiListBox();
};

class CGuiButton {
public:
    unsigned char m_pad[0x2c4];
    ~CGuiButton();
};

class CGuiProgressBar {
public:
    unsigned char m_pad[0x22c];
    ~CGuiProgressBar();
};

class CGuiStyleData {
public:
    unsigned char m_pad[0xa8];
    ~CGuiStyleData();
};

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nAllocatedSize;
    T*  m_pElements;

    ~CExoArrayList() {
        delete[] m_pElements;
    }
};

class CGuiStyleLevelUp : public CGuiPanel {
public:
    CGuiLabel m_lDescription;       // 0x00d8
    CGuiLabel m_lCost;              // 0x02c8
    CGuiLabel m_lCostNum;           // 0x04b8
    CGuiLabel m_lOption1;           // 0x06a8
    CGuiLabel m_lOption2;           // 0x0898
    CGuiLabel m_lOption3;           // 0x0a88
    CGuiLabel m_lStyleName;         // 0x0c78
    CGuiLabel m_lPoints;            // 0x0e68
    CGuiLabel m_lPointsNum;         // 0x1058
    CGuiListBox m_lbDesc;           // 0x1248
    CGuiButton m_bIcon;             // 0x1794
    CGuiLabel m_lPower;             // 0x1a58
    CGuiLabel m_lSpeed;             // 0x1c48
    CGuiLabel m_lRange;             // 0x1e38
    CGuiLabel m_lSpecial;           // 0x2028
    CExoArrayList<CGuiControlBase> m_aUpgradeControls; // 0x2218
    CGuiProgressBar m_pbPower;      // 0x2224
    CGuiProgressBar m_pbSpeed;      // 0x2450
    CGuiProgressBar m_pbRange;      // 0x267c
    CGuiProgressBar m_pbSpecial;    // 0x28a8
    CGuiButton m_bUp;               // 0x2ad4
    CGuiButton m_bDown;             // 0x2d98
    int m_nSelectedStyle;           // 0x305c
    CGuiStyleData m_styleData;      // 0x3060

    ~CGuiStyleLevelUp();
};

CGuiStyleLevelUp::~CGuiStyleLevelUp() {
}
