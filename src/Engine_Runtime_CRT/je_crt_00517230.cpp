// Function: je_crt_00517230
// Address:  0x00517230 (228 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:54:41.615Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00517230
/*
 * Notes:
 * CGuiPanelA98::~CGuiPanelA98 is the virtual destructor for a 0xa98-byte GUI panel derived from the 0xd4-byte CGuiBase. It installs an EH guard at state 6, restores its vtable pointer, deletes the owned polymorphic child at +0xa94 (m_pChildA94) via its virtual scalar deleting destructor, clears +0xa94 to null, and invokes Cleanup(). It then unwinds six embedded member subobjects across EH states 5..0: a polymorphic array container at +0xa8c (whose inline destructor executes delete[] with the standard cookie-count check and vector deleting destructor push 3), followed by five consecutive 0x1f0-byte GUI sub-widgets at +0x894, +0x6a4, +0x4b4, +0x2c4, and +0xd4. Finally, it resets the EH state to -1 and invokes CGuiBase::~CGuiBase. Modders inspecting or extending this panel layout can locate all five sub-widgets and the owned child array directly at these offsets.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CGuiBase {
public:
    virtual ~CGuiBase();
    uint8_t m_pad04[0xd0];
};

class CGuiSub1F0 {
public:
    uint8_t m_pad00[0x1f0];
    ~CGuiSub1F0();
};

class CPolyElem {
public:
    virtual ~CPolyElem();
};

class CPolyArray {
public:
    CPolyElem* m_pData;
    int32_t m_nNum;
    ~CPolyArray() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CPolyChild {
public:
    virtual ~CPolyChild();
};

class CGuiPanelA98 : public CGuiBase {
public:
    CGuiSub1F0 m_subD4;
    CGuiSub1F0 m_sub2C4;
    CGuiSub1F0 m_sub4B4;
    CGuiSub1F0 m_sub6A4;
    CGuiSub1F0 m_sub894;
    uint32_t m_padA84[2];
    CPolyArray m_arrA8C;
    CPolyChild* m_pChildA94;

    void Cleanup();
    virtual ~CGuiPanelA98();
};

CGuiPanelA98::~CGuiPanelA98() {
    delete m_pChildA94;
    m_pChildA94 = 0;
    Cleanup();
}
