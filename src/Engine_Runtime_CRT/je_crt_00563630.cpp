// Function: je_crt_00563630
// Address:  0x00563630 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:26:11.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563630
/*
 * Notes:
 * CUIPanel563630::CUIPanel563630 (0x00563630, 242 bytes) constructs a derived UI panel inheriting from CUIPanelBase (size 0xd4, ctor 0x0051d150, EH state 0) and embedding a single 0x1f0-byte CWidget at +0xd4 (ctor 0x00513d20, EH state 1). After installing the derived vtable, it loads its GUI layout via a 16-byte CResRef (0x00656c00 -> LoadLayout 0x0051b970), binds m_widget1 via BindWidget(pWidget, sName, 1) (0x0051d3d0) using a block-scoped 12-byte CExoString under EH state 2, registers two panel input/event callbacks (IDs 5 and 9) via RegisterCallback (0x0051d270), and calls Finalize() (0x0051d390). It then snapshots g_pGlobalSub->m_nField3C into m_nField2C4 (+0x2c4), sets global UI/input mode via g_pGlobalMgr->SetMode(1, 0) (0x0040be70), and calls Refresh() (0x0055bd00). Modders altering this dialog can hook callbacks 5/9 or adjust the bound GUI layout.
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

struct CGlobalSub {
    char m_pad0[0x3c];
    int32_t m_nField3C;
};

struct CGlobalMgr {
    void SetMode(int32_t a, int32_t b);
};

extern CGlobalSub* g_pGlobalSub;
extern CGlobalMgr* g_pGlobalMgr;

void CallbackA();
void CallbackB();

struct CUIPanelBase {
    char m_pad[0xd4 - 4];

    CUIPanelBase(int32_t nArg);
    virtual ~CUIPanelBase();

    void LoadLayout(const CResRef& resRef);
    void BindWidget(void* pWidget, const CExoString& sName, int32_t nFlag);
    void RegisterCallback(int32_t nEvent, void* pTarget, void (*pfn)());
    void Finalize();
};

struct CUIPanel563630 : public CUIPanelBase {
    CWidget m_widget1;
    int32_t m_nField2C4;

    CUIPanel563630(int32_t nArg);
    void Refresh();
};

CUIPanel563630::CUIPanel563630(int32_t nArg)
    : CUIPanelBase(nArg) {
    {
        CResRef r("panel");
        LoadLayout(r);
    }
    {
        CExoString s("w1");
        BindWidget(&m_widget1, s, 1);
    }
    RegisterCallback(5, this, CallbackA);
    RegisterCallback(9, this, CallbackB);
    Finalize();
    m_nField2C4 = g_pGlobalSub->m_nField3C;
    g_pGlobalMgr->SetMode(1, 0);
    Refresh();
}
