// Function: je_crt_00583070
// Address:  0x00583070 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:02:41.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583070
/*
 * Notes:
 * CGuiPanel174::CGuiPanel174 constructs a 0x174-byte GUI panel derived from the 0xd4-byte CGuiBase. After invoking CGuiBase::CGuiBase(arg) (EH state 0) and installing its derived vtable, it constructs an embedded 0x9c-byte sub-control m_subD4 at +0xd4 (EH state 1) and zeroes the trailing field at +0x170. It then loads its GUI layout via LoadGui(CResRef), registers m_subD4 by name via RegisterControl(&m_subD4, sName, 1) (EH state 2 -> 1), configures m_subD4's bounding rectangle to full 640x480 (0, 0, 0x280, 0x1e0) through virtual slot +0x04 (SetRect), and finishes initialization with InitLayout() and InitPanel(). Modders adapting full-screen GUI panels for widescreen resolutions can adjust the hardcoded 640x480 (0x280 x 0x1e0) rectangle set here.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

struct CRect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
};

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const char* sz);
};

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(const char* sz);
    ~CExoString();
};

class CGuiBase {
public:
    CGuiBase(uint32_t arg);
    virtual ~CGuiBase();
    uint8_t m_pad04[0xd0];
};

class CGuiSub9C {
public:
    CGuiSub9C();
    virtual ~CGuiSub9C();
    virtual void SetRect(const CRect* pRect);
    uint8_t m_pad04[0x98];
};

class CGuiPanel174 : public CGuiBase {
public:
    CGuiSub9C m_subD4;
    uint32_t m_f170;

    void LoadGui(const CResRef& res);
    void RegisterControl(CGuiSub9C* pCtrl, const CExoString& sName, int32_t flag);
    void InitLayout();
    void InitPanel();
    CGuiPanel174(uint32_t arg);
};

CGuiPanel174::CGuiPanel174(uint32_t arg) : CGuiBase(arg) {
    m_f170 = 0;
    {
        CResRef res("gui");
        LoadGui(res);
    }
    {
        CExoString sName("ctrl");
        RegisterControl(&m_subD4, sName, 1);
    }
    {
        CRect rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = 640;
        rect.bottom = 480;
        m_subD4.SetRect(&rect);
    }
    InitLayout();
    InitPanel();
}
