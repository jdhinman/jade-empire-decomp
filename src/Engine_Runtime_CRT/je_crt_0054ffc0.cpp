// Function: je_crt_0054ffc0
// Address:  0x0054ffc0 (364 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:25:29.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054ffc0
/*
 * Notes:
 * CGuiSubPanel::~CGuiSubPanel (Engine_Runtime_CRT.cpp) is the virtual destructor of a GUI panel subclass derived from CGuiDialog, releasing three dynamically allocated helper objects and tearing down all embedded GUI widget members in reverse construction order.
 * 
 * Parameters and struct layout:
 * - __thiscall with no stack arguments (this in ECX); sets vtable pointer at +0x0000 before body execution.
 * - Base class CGuiDialog occupies +0x0000..+0x00D3 (size 0xD4).
 * - Three embedded CGuiListWidget members (size 0x2C4 each) at +0x00D4, +0x0398, and +0x065C.
 * - Seven embedded CGuiControlWidget members (size 0x1F0 each) at +0x0920, +0x0B10, +0x0D00, +0x0EF0, +0x10E0, +0x12D0, and +0x14C0.
 * - Three owned CGuiHelperObject* pointers at +0x16B0, +0x16B4, and +0x16B8.
 * - A 3-element CGuiControlWidget array (m_aExtraControls[3], 3 x 0x1F0) at +0x16EC.
 * 
 * Algorithm and side effects:
 * 1. Deletes m_pHelper0, m_pHelper1, and m_pHelper2 if non-null and zeroes each pointer field.
 * 2. Runs __ehvec_dtor on m_aExtraControls[3] at +0x16EC.
 * 3. Invokes ~CGuiControlWidget on the seven individual control widgets from +0x14C0 down to +0x0920.
 * 4. Invokes ~CGuiListWidget on the three list widgets from +0x065C down to +0x00D4.
 * 5. Calls base destructor ~CGuiDialog on this.
 * 
 * Edge cases and codegen notes:
 * Safely guards each heap pointer against null before calling its destructor and operator delete, clearing each slot to null afterward. Under MSVC 7.1 /O2 /EHsc /G7, the 12 destructible subobjects (array + 7 controls + 3 lists + base) install an SEH frame (fs:[0]) stepping EH state cleanly from 0x0B down to -1.
 */

class CGuiHelperObject {
public:
    ~CGuiHelperObject();
};

class CGuiDialog {
public:
    virtual ~CGuiDialog();
    unsigned char m_pad04[0xD0];
};

class CGuiListWidget {
public:
    ~CGuiListWidget();
    unsigned char m_pad00[0x2C4];
};

class CGuiControlWidget {
public:
    ~CGuiControlWidget();
    unsigned char m_pad00[0x1F0];
};

class CGuiSubPanel : public CGuiDialog {
public:
    CGuiListWidget m_cList0;
    CGuiListWidget m_cList1;
    CGuiListWidget m_cList2;
    CGuiControlWidget m_cControl0;
    CGuiControlWidget m_cControl1;
    CGuiControlWidget m_cControl2;
    CGuiControlWidget m_cControl3;
    CGuiControlWidget m_cControl4;
    CGuiControlWidget m_cControl5;
    CGuiControlWidget m_cControl6;
    CGuiHelperObject* m_pHelper0;
    CGuiHelperObject* m_pHelper1;
    CGuiHelperObject* m_pHelper2;
    unsigned char m_pad16BC[0x30];
    CGuiControlWidget m_aExtraControls[3];

    virtual ~CGuiSubPanel();
};

CGuiSubPanel::~CGuiSubPanel() {
    if (m_pHelper0) {
        delete m_pHelper0;
    }
    m_pHelper0 = 0;

    if (m_pHelper1) {
        delete m_pHelper1;
    }
    m_pHelper1 = 0;

    if (m_pHelper2) {
        delete m_pHelper2;
    }
    m_pHelper2 = 0;
}
