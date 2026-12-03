// Function: je_crt_0054f360
// Address:  0x0054f360 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:12:46.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054f360
/*
 * Notes:
 * CUIPanel54F360::CUIPanel54F360 (0x0054f360, 244 bytes) constructs a derived UI dialog/panel class inheriting from CUIPanelBase (size 0xd4, ctor 0x0051d150, EH state 0) and embedding two 0x1f0-byte CWidget controls at offsets +0xd4 and +0x2c4 (ctor 0x00513d20, EH states 1 and 2). After installing the derived vtable, it constructs a 16-byte CResRef on the stack (0x00656c00) and calls LoadLayout (0x0051b970) to parse the GUI template, then binds m_widget1 (+0xd4) and m_widget2 (+0x2c4) to their named GUI controls via BindWidget(pWidget, sName, 1) (0x0051d3d0) using block-scoped 12-byte CExoString locals (reusing the same stack slot under EH states 3 and 4). Finally it calls Finalize() (0x0051d390) and returns this. Modders customizing this UI panel can rename or add controls in the referenced GUI layout file matching the two bound widget names.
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

struct CWidget {
    char m_pad[0x1f0];
    CWidget();
    ~CWidget();
};

struct CUIPanelBase {
    char m_pad[0xd4 - 4];

    CUIPanelBase(int32_t nArg);
    virtual ~CUIPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindWidget(CWidget* pWidget, const CExoString& sName, int32_t nFlag);
    void Finalize();
};

struct CUIPanel54F360 : public CUIPanelBase {
    CWidget m_widget1;
    CWidget m_widget2;

    CUIPanel54F360(int32_t nArg);
};

CUIPanel54F360::CUIPanel54F360(int32_t nArg)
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
