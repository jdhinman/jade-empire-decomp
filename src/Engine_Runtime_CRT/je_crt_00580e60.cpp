// Function: je_crt_00580e60
// Address:  0x00580e60 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:21:44.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580e60
/*
 * Notes:
 * Constructor for a derived GUI dialog/panel inheriting from the 0xd4-byte base GUI panel (CBase), storing an initial state/flag integer m_nD4 (+0xd4, initialized to 1) followed by two 0x1f0-byte embedded display/text widgets at +0xd8 and +0x2c8. After base construction, vtable setup, and child widget construction (EH states 0..2), it loads its GUI layout resource via CResRef, binds both child widgets by control name with flag 1 (EH states 3 and 4), and calls UpdateLayout() to finalize widget geometry.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString(const char* sz);
    ~CExoString();
};

struct CResRef {
    uint32_t m_a[4];
    CResRef(const char* sz);
};

struct CWidget1F0 {
    char m_pad[0x1f0];

    CWidget1F0();
    ~CWidget1F0();
};

struct CBase {
    char m_pad4[0xd4 - 4];

    CBase(void* pParent);
    virtual ~CBase();
    void LoadLayout(const CResRef& res);
    void RegisterChild(void* pChild, const CExoString& sName, int32_t nFlag);
    void UpdateLayout();
};

struct CDerived : public CBase {
    int32_t m_nD4;
    CWidget1F0 m_wD8;
    CWidget1F0 m_w2C8;

    CDerived(void* pParent);
};

CDerived::CDerived(void* pParent) : CBase(pParent), m_nD4(1) {
    {
        CResRef res("gui_res");
        LoadLayout(res);
    }
    {
        CExoString s1("child1");
        RegisterChild(&m_wD8, s1, 1);
    }
    {
        CExoString s2("child2");
        RegisterChild(&m_w2C8, s2, 1);
    }
    UpdateLayout();
}
