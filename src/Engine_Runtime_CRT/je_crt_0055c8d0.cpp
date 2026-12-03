// Function: je_crt_0055c8d0
// Address:  0x0055c8d0 (268 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:39:43.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c8d0
/*
 * Notes:
 * Constructor for a derived GUI dialog/panel widget inheriting from a 0xd4-byte base panel (CBase) and embedding a 0x1f0-byte child widget (m_subD4 at +0xd4) plus a 4-byte state field (m_n2C4 at +0x2c4, zero-initialized). After base construction and vtable installation, it loads its GUI layout resource via CResRef, binds the embedded child widget by control name with flag 1, refreshes layout geometry, queries virtual slot +0x40 on the child widget to obtain its sub-element and assign initial text at +0x1b8, and initializes an animation or scroll helper at +0x80 with default scale 1.0f. Modders customizing this UI screen can adjust the layout resource name, child control name, default label string, or initial +0x80 parameters.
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

struct CSub80 {
    void SetParams(int32_t a, int32_t b, float f, int32_t c, int32_t d, int32_t e);
};

struct CText {
    void SetText(const CExoString& s);
};

struct CSub1B8 {
    char m_pad0[0x1b8];
    CText m_text1B8;
};

struct CSubD4 {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual CSub1B8* V40();

    char m_pad4[0x1f0 - 4];

    CSubD4();
    ~CSubD4();
};

struct CBase {
    char m_pad4[0x80 - 4];
    CSub80 m_sub80;
    char m_pad81[0xd4 - 0x81];

    CBase(void* pParent);
    virtual ~CBase();
    void LoadLayout(const CResRef& res);
    void RegisterChild(CSubD4* pChild, const CExoString& sName, int32_t nFlag);
    void UpdateLayout();
};

struct CDerived : public CBase {
    CSubD4 m_subD4;
    int32_t m_n2C4;

    CDerived(void* pParent);
};

CDerived::CDerived(void* pParent) : CBase(pParent) {
    {
        CResRef res("gui_res");
        LoadLayout(res);
    }
    {
        CExoString sChild("child");
        RegisterChild(&m_subD4, sChild, 1);
    }
    UpdateLayout();
    {
        CExoString sLabel("label");
        CSub1B8* pSub = m_subD4.V40();
        pSub->m_text1B8.SetText(sLabel);
    }
    m_sub80.SetParams(0, 0, 1.0f, 0, 0, 0);
    m_n2C4 = 0;
}
