// Function: je_crt_005267b0
// Address:  0x005267b0 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:31:30.512Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005267b0
/*
 * Notes:
 * CGuiPanelA38::~CGuiPanelA38 is the non-virtual destructor for a 0xa38-byte GUI panel derived from the 0xd4-byte base CGuiBase. It installs an EH guard starting at state 5 and unwinds six embedded member subobjects in reverse construction order while stepping the EH state byte from 4 down to 0: two CExoArrayList<CExoString> string arrays at +0xa2c and +0xa20 (each invoking eh_vector_destructor_iterator with 12-byte stride and freeing the cookie-prefixed allocation via operator delete), a 12-byte CExoString at +0xa08, an embedded 0x54c-byte CGuiDialogPanel at +0x4b4, and two 0x1f0-byte GUI sub-widgets at +0x2c4 and +0xd4. Finally, it resets the EH state to -1 and invokes CGuiBase::~CGuiBase. Modders inspecting this panel can access both dynamic string lists at +0xa20 and +0xa2c.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CGuiBase {
public:
    uint8_t m_pad00[0xd4];
    ~CGuiBase();
};

class CGuiSub1F0 {
public:
    uint8_t m_pad00[0x1f0];
    ~CGuiSub1F0();
};

class CGuiDialogPanel {
public:
    uint8_t m_pad00[0x54c];
    ~CGuiDialogPanel();
};

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    ~CExoString();
};

template <class T>
class CExoArrayList {
public:
    T* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;
    ~CExoArrayList() {
        if (m_pData) {
            delete[] m_pData;
        }
    }
};

class CGuiPanelA38 : public CGuiBase {
public:
    CGuiSub1F0 m_subD4;
    CGuiSub1F0 m_sub2C4;
    CGuiDialogPanel m_sub4B4;
    uint32_t m_padA00[2];
    CExoString m_sA08;
    uint32_t m_padA14[3];
    CExoArrayList<CExoString> m_arrA20;
    CExoArrayList<CExoString> m_arrA2C;

    ~CGuiPanelA38();
};

CGuiPanelA38::~CGuiPanelA38() {
}
