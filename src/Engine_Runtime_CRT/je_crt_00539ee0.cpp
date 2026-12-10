// Function: je_crt_00539ee0
// Address:  0x00539ee0 (966 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:00:09.472Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00539ee0
/*
 * Notes:
 * Role & Subsystem:
 * CPanelJournal::~CPanelJournal (0x00539ee0, 966 bytes, UI / GUI Panel subsystem) is the virtual destructor of a large derived Aurora GUI panel (~23.6 KB, inheriting from CGuiPanelBase) responsible for unregistering a tracked control from its UI listener and cleanly tearing down all 50 embedded sub-controls, strings, and dynamic arrays.
 * 
 * Parameters & Key Structs:
 * - this (CPanelJournal*, __thiscall): restores vtable 0x006f9f80 at +0x00 before running body and reverse-order member destruction.
 * - Base class CGuiPanelBase (0xdc bytes, dtor 0x51e490).
 * - Embedded UI controls: 1 CGuiSubPanel (+0xdc, 0x9c bytes, dtor 0x5388b0), 35 CGuiLabel controls (0x1f0 bytes each, dtor 0x513df0, split across offsets +0x178..+0x14d8, +0x16d0..+0x35d0, +0x3e44..+0x4034, +0x4770..+0x4f30), 8 CGuiButton controls (0x22c bytes each, dtor 0x522120, at +0x37c0..+0x3c18 and +0x5120..+0x59d0), and 1 CGuiListBox (+0x4224, 0x54c bytes, dtor 0x523870).
 * - m_pTrackedControl (+0x16c8) and m_pListener (+0x5bfc, vtable +0x68 RemoveControl).
 * - Trailing data members: two CExoStringLocal fields at +0x5c18 and +0x5c28 (dtor 0x5a1a50), CAuroraArray<CEntry14> at +0x5c3c (elem size 0x14, dtor 0x44d2a0), CAuroraArray<CEntry24> at +0x5c48 (elem size 0x24, dtor 0x538800), and CAuroraArray<int> at +0x5c54.
 * 
 * Algorithm & Side Effects:
 * 1. Installs the class vtable and checks whether both m_pListener (+0x5bfc) and m_pTrackedControl (+0x16c8) are non-null; if so, invokes m_pListener->RemoveControl(m_pTrackedControl) via vtable slot +0x68.
 * 2. Automatically unwinds all 50 embedded members in exact reverse declaration order under SEH states 0x32 down to 0x0: scalar array delete[] at +0x5c54, __ehvec_dtor + delete[] for the 0x24-byte and 0x14-byte element arrays at +0x5c48 and +0x5c3c, both CExoStringLocal destructors, all 45 embedded GUI control destructors, and finally base ~CGuiPanelBase().
 * 
 * Compiler Codegen Details:
 * Compiled under MSVC 7.1 (/O2 /EHsc /GS) with a minimal 4-byte stack spill for this and 51 SEH unwind states (0x32..0x0, -1). Defining non-trivial ~CEntry14() and ~CEntry24() triggers MSVC's exact __ehvec_dtor (0x6b2816) with element count prefix at [p - 4] followed by operator delete(p - 4) (0x6b2306), matching all 206/206 instructions on Turn 1.
 */

#include "je_common.h"

class CExoStringLocal {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    ~CExoStringLocal();
};

class CEntry14 {
public:
    int m_nData[5];
    ~CEntry14();
};

class CEntry24 {
public:
    int m_nData[9];
    ~CEntry24();
};

template <class T>
class CAuroraArray {
public:
    T* m_pData;
    int m_nCount;
    int m_nAllocated;

    ~CAuroraArray() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

class CGuiListener {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void RemoveControl(void* pControl);
};

class CGuiSubPanel {
public:
    int m_nData[39];
    ~CGuiSubPanel();
};

class CGuiLabel {
public:
    int m_nData[124];
    ~CGuiLabel();
};

class CGuiButton {
public:
    int m_nData[139];
    ~CGuiButton();
};

class CGuiListBox {
public:
    int m_nData[339];
    ~CGuiListBox();
};

class CGuiPanelBase {
public:
    int m_nBaseData[54];
    virtual ~CGuiPanelBase();
};

class CPanelJournal : public CGuiPanelBase {
public:
    CGuiSubPanel m_SubPanel;
    CGuiLabel m_Label01;
    CGuiLabel m_Label02;
    CGuiLabel m_Label03;
    CGuiLabel m_Label04;
    CGuiLabel m_Label05;
    CGuiLabel m_Label06;
    CGuiLabel m_Label07;
    CGuiLabel m_Label08;
    CGuiLabel m_Label09;
    CGuiLabel m_Label10;
    CGuiLabel m_Label11;
    void* m_pTrackedControl;
    int m_nPad16CC;
    CGuiLabel m_Label12;
    CGuiLabel m_Label13;
    CGuiLabel m_Label14;
    CGuiLabel m_Label15;
    CGuiLabel m_Label16;
    CGuiLabel m_Label17;
    CGuiLabel m_Label18;
    CGuiLabel m_Label19;
    CGuiLabel m_Label20;
    CGuiLabel m_Label21;
    CGuiLabel m_Label22;
    CGuiLabel m_Label23;
    CGuiLabel m_Label24;
    CGuiLabel m_Label25;
    CGuiLabel m_Label26;
    CGuiLabel m_Label27;
    CGuiLabel m_Label28;
    CGuiButton m_Button01;
    CGuiButton m_Button02;
    CGuiButton m_Button03;
    CGuiLabel m_Label29;
    CGuiLabel m_Label30;
    CGuiListBox m_ListBox;
    CGuiLabel m_Label31;
    CGuiLabel m_Label32;
    CGuiLabel m_Label33;
    CGuiLabel m_Label34;
    CGuiLabel m_Label35;
    CGuiButton m_Button04;
    CGuiButton m_Button05;
    CGuiButton m_Button06;
    CGuiButton m_Button07;
    CGuiButton m_Button08;
    CGuiListener* m_pListener;
    int m_nPad5C00[6];
    CExoStringLocal m_sTitle;
    int m_nPad5C24;
    CExoStringLocal m_sSubtitle;
    int m_nPad5C34[2];
    CAuroraArray<CEntry14> m_arrEntries14;
    CAuroraArray<CEntry24> m_arrEntries24;
    CAuroraArray<int> m_arrIndices;

    virtual ~CPanelJournal();
};

CPanelJournal::~CPanelJournal() {
    if (m_pListener != 0 && m_pTrackedControl != 0) {
        m_pListener->RemoveControl(m_pTrackedControl);
    }
}
