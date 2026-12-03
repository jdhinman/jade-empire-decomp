// Function: je_crt_0055cd50
// Address:  0x0055cd50 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:30:42.255Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055cd50
/*
 * Notes:
 * CGuiPanel2DC::CGuiPanel2DC constructs a 0x2dc-byte GUI panel derived from the 0xd4-byte CGuiBase. After calling CGuiBase::CGuiBase(arg) (EH state 0) and installing its vtable pointer, it constructs a 0x1f0-byte embedded sub-widget at +0xd4 (EH state 1) and a 12-byte CExoString at +0x2d0 (EH state 2). In the constructor body, it loads its GUI layout via LoadGui(CResRef), registers m_subD4 by name via RegisterControl(&m_subD4, sName, 1) (overlapping CResRef and CExoString at [esp+0xc] under EH state 3 -> 2), calls InitLayout(), zeroes +0x2c4 and the flag byte at +0x2c8, and initializes the float timer at +0x2cc to 3.0f (0x40400000). Modders tuning this panel's display timeout can patch the 3.0f float default at +0x2cc.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const char* sz);
};

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    CExoString(const char* sz);
    ~CExoString();
};

class CGuiBase {
public:
    CGuiBase(uint32_t arg);
    virtual ~CGuiBase();
    uint8_t m_pad04[0xd0];
};

class CGuiSub1F0 {
public:
    CGuiSub1F0();
    ~CGuiSub1F0();
    uint8_t m_pad00[0x1f0];
};

class CGuiPanel2DC : public CGuiBase {
public:
    CGuiSub1F0 m_subD4;
    uint32_t m_f2C4;
    uint8_t m_b2C8;
    uint8_t m_pad2C9[3];
    float m_f2CC;
    CExoString m_s2D0;

    void LoadGui(const CResRef& res);
    void RegisterControl(CGuiSub1F0* pCtrl, const CExoString& sName, int32_t flag);
    void InitLayout();
    CGuiPanel2DC(uint32_t arg);
};

CGuiPanel2DC::CGuiPanel2DC(uint32_t arg) : CGuiBase(arg) {
    {
        CResRef res("gui");
        LoadGui(res);
    }
    {
        CExoString sName("ctrl");
        RegisterControl(&m_subD4, sName, 1);
    }
    InitLayout();
    m_f2C4 = 0;
    m_b2C8 = 0;
    m_f2CC = 3.0f;
}
