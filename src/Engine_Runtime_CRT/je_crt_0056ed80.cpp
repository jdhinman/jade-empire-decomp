// Function: je_crt_0056ed80
// Address:  0x0056ed80 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:14:24.867Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056ed80
/*
 * Notes:
 * CUIPanel56ED80::CUIPanel56ED80 (0x0056ed80, 244 bytes) constructs a derived UI panel class inheriting from a 0xd8-byte CUIPanelBase (ctor 0x0051a260, EH state 0) and embedding two 0x22c-byte CWidget controls at offsets +0xd8 and +0x304 (ctor 0x00522080, EH states 1 and 2). After installing the derived vtable, it constructs a 16-byte CResRef on the stack (0x00656c00), invokes LoadLayout (0x0051b970), binds both embedded widgets via BindWidget(pWidget, sName, 1) (0x0051d3d0) using block-scoped 12-byte CExoString locals (reusing the same stack slot under EH states 3 and 4), calls Finalize() (0x0051d390), and returns this. Modders customizing this UI screen can edit the referenced GUI layout resource to modify the two bound controls.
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
    char m_pad[0x22c];
    CWidget();
    ~CWidget();
};

struct CUIPanelBase {
    char m_pad[0xd8 - 4];

    CUIPanelBase(int32_t nArg);
    virtual ~CUIPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindWidget(void* pWidget, const CExoString& sName, int32_t nFlag);
    void Finalize();
};

struct CUIPanel56ED80 : public CUIPanelBase {
    CWidget m_widget1;
    CWidget m_widget2;

    CUIPanel56ED80(int32_t nArg);
};

CUIPanel56ED80::CUIPanel56ED80(int32_t nArg)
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
