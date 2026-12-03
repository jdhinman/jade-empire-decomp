// Function: je_crt_00552130
// Address:  0x00552130 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:13:39.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552130
/*
 * Notes:
 * CUIPanel552130::CUIPanel552130 (0x00552130, 244 bytes) constructs a derived UI panel class inheriting from CUIPanelBase (size 0xd4, ctor 0x0051d150, EH state 0) and embedding a 0x22c-byte control at +0xd4 (ctor 0x00522080, EH state 1) and a 0x1f0-byte control at +0x300 (ctor 0x00513d20, EH state 2). After installing the derived vtable, it constructs a 16-byte CResRef on the stack (0x00656c00), calls LoadLayout (0x0051b970), binds both embedded widgets via BindWidget(pWidget, sName, 1) (0x0051d3d0) using block-scoped 12-byte CExoString locals (reusing the same stack slot under EH states 3 and 4), calls Finalize() (0x0051d390), and returns this. Modders customizing this UI panel can update the referenced GUI layout resource to match the two bound control names.
 */

typedef int int32_t;

struct CResRef {
    int32_t m_nData[4];
    CResRef(const char* szName);
};

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szVal);
    ~CExoString();
};

struct CWidgetA {
    char m_pad[0x22c];
    CWidgetA();
    ~CWidgetA();
};

struct CWidgetB {
    char m_pad[0x1f0];
    CWidgetB();
    ~CWidgetB();
};

struct CUIPanelBase {
    char m_pad[0xd4 - 4];

    CUIPanelBase(int32_t nArg);
    virtual ~CUIPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindWidget(void* pWidget, const CExoString& sName, int32_t nFlag);
    void Finalize();
};

struct CUIPanel552130 : public CUIPanelBase {
    CWidgetA m_widget1;
    CWidgetB m_widget2;

    CUIPanel552130(int32_t nArg);
};

CUIPanel552130::CUIPanel552130(int32_t nArg)
    : CUIPanelBase(nArg) {
    {
        CResRef r("panel");
        LoadLayout(r);
    }
    {
        CExoString s("w1");
        BindWidget(&m_widget1, s, 1);
    }
    {
        CExoString s("w2");
        BindWidget(&m_widget2, s, 1);
    }
    Finalize();
}
