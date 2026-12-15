// Function: je_crt_005495c0
// Address:  0x005495c0 (415 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:18:55.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005495c0
/*
 * Notes:
 * CSWGuiConvStats::~CSWGuiConvStats() is the destructor for the Conversation Stats GUI panel (loaded from the "lti_convstats" UI layout) in Jade Empire: Special Edition. It is invoked via __thiscall (this in ECX, no stack arguments) by the class's scalar deleting destructor at vtable 0x6fad68.
 * 
 * Layout and member offsets (total size >= 0x2988 bytes):
 * - 0x0000 (0x00d4 bytes): CGuiPanel base class.
 * - 0x00d4 (0x0004 bytes): CGuiEventFilter helper subobject.
 * - 0x00d8..0x25a8 (20 x 0x01f0 bytes): Twenty individual CGuiLabel controls bound in the constructor to lTitle, lBackground, lIntimidate, lNumIntim, lIntimi1, lIntimi1Score, lIntimi2, lIntimi2Score, lIntuition, lNumIntui, lIntui1, lIntui1Score, lIntui2, lIntui2Score, lCharm, lNumCharm, lCharm1, lCharm1Score, lCharm2, and lCharm2Score.
 * - 0x2798 (0x01f0 bytes): CGuiButton m_btnClose ("ButtonClose").
 * 
 * Algorithm and codegen:
 * Under MSVC 7.1 (/O2 /EHsc), the function installs an x86 SEH frame (fs:[0]), preserves this in ESI and [esp+0x4], and tears down each subobject in reverse declaration order while decrementing the EH unwind state byte at [esp+0x10] from 0x15 down to 0x0, then sets state -1 before invoking CGuiPanel::~CGuiPanel() and restoring fs:[0]. Because the labels are distinct named members rather than an array, each destructor is called individually rather than via __ehvec_dtor.
 */

class CGuiPanel {
public:
    ~CGuiPanel();
    unsigned char m_pad[0xd4];
};

class CGuiEventFilter {
public:
    ~CGuiEventFilter();
    unsigned char m_pad[0x4];
};

class CGuiLabel {
public:
    ~CGuiLabel();
    unsigned char m_pad[0x1f0];
};

class CGuiButton {
public:
    ~CGuiButton();
    unsigned char m_pad[0x1f0];
};

class CSWGuiConvStats : public CGuiPanel {
public:
    ~CSWGuiConvStats();

    CGuiEventFilter m_eventFilter;
    CGuiLabel m_lblTitle;
    CGuiLabel m_lblBackground;
    CGuiLabel m_lblIntimidate;
    CGuiLabel m_lblNumIntim;
    CGuiLabel m_lblIntim1;
    CGuiLabel m_lblIntim1Score;
    CGuiLabel m_lblIntim2;
    CGuiLabel m_lblIntim2Score;
    CGuiLabel m_lblIntuition;
    CGuiLabel m_lblNumIntui;
    CGuiLabel m_lblIntui1;
    CGuiLabel m_lblIntui1Score;
    CGuiLabel m_lblIntui2;
    CGuiLabel m_lblIntui2Score;
    CGuiLabel m_lblCharm;
    CGuiLabel m_lblNumCharm;
    CGuiLabel m_lblCharm1;
    CGuiLabel m_lblCharm1Score;
    CGuiLabel m_lblCharm2;
    CGuiLabel m_lblCharm2Score;
    CGuiButton m_btnClose;
};

CSWGuiConvStats::~CSWGuiConvStats() {
}
