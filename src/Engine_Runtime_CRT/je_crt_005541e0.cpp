// Function: je_crt_005541e0
// Address:  0x005541e0 (267 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:48:12.698Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005541e0
/*
 * Notes:
 * Constructor for a derived GUI dialog/panel widget inheriting from the 0xd4-byte base GUI panel (CBase) and embedding three sub-objects: a 0x22c-byte primary child control at +0xd4 (with a flags bitfield at +0x1dc, corresponding to +0x2b0 on the panel), a 0x1f0-byte secondary child control at +0x300, and a helper object at +0x4f0. After base construction, vtable setup, and sub-object construction (EH states 0..3), it loads its GUI layout resource via CResRef, registers both child widgets by control name with flag 1 (EH states 4 and 5), refreshes layout geometry, and clears flag bit 0x20 on the primary child widget. Modders editing this GUI screen can adjust the layout resource name, bound child control names, or initial visibility/state flag at +0x2b0.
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

struct CSubD4 {
    char m_pad0[0x1dc];
    uint32_t m_nFlags;
    char m_pad1E0[0x22c - 0x1e0];

    CSubD4();
    ~CSubD4();
};

struct CSub300 {
    char m_pad0[0x1f0];

    CSub300();
    ~CSub300();
};

struct CSub4F0 {
    char m_pad0[0x10];

    CSub4F0();
    ~CSub4F0();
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
    CSubD4 m_subD4;
    CSub300 m_sub300;
    CSub4F0 m_sub4F0;

    CDerived(void* pParent);
};

CDerived::CDerived(void* pParent) : CBase(pParent) {
    {
        CResRef res("gui_res");
        LoadLayout(res);
    }
    {
        CExoString sChild1("child1");
        RegisterChild(&m_subD4, sChild1, 1);
    }
    {
        CExoString sChild2("child2");
        RegisterChild(&m_sub300, sChild2, 1);
    }
    UpdateLayout();
    m_subD4.m_nFlags &= ~0x20u;
}
