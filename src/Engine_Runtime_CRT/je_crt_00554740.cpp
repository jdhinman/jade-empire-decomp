// Function: je_crt_00554740
// Address:  0x00554740 (284 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:38:35.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554740
/*
 * Notes:
 * Constructor for a GUI panel derived from CBasePanel (0xd4 bytes, 0x0051D150) containing two embedded widgets: a 0x1F0-byte widget at +0x0D4 (0x00513D20) and a 0x54C-byte list/text widget at +0x2C4 (0x00522080). It loads the panel .gui layout via 0x0051B970, binds both widgets to their GFF TAG entries via 0x0051D3D0, clears bit 0x20 on the widget flag word at +0x4A0, calls layout finalization (0x0051D390), and if the owner object (+0x28 -> V00) has a non-null +0x6C helper invokes its virtual method at vtable+0x90 with argument 1. UI modders inspecting panel flag bits can note bit 0x20 at +0x4A0 (+0x1DC inside the 0x54C-byte widget).
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CResRef {
    uint32_t m_a[4];
    CResRef(const char* sz);
};

struct CExoString {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CExoString(const char* sz);
    ~CExoString();
};

struct CHelper6C {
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
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90(int32_t nFlag);
};

struct COwner {
    char m_pad0[0x6c];
    CHelper6C* m_p6C;

    void SetFlag(int32_t nVal) {
        m_p6C->V90(nVal);
    }
};

struct CSub28 {
    virtual COwner* GetOwner();
};

struct CBasePanel {
    char m_pad04[0x24];
    CSub28* m_pSub28;
    char m_pad2C[0xa8];

    CBasePanel(int32_t nArg);
    virtual ~CBasePanel();
    void LoadLayout(const CResRef& rRef);
    void BindWidget(void* pWidget, const CExoString& sTag, int32_t nFlag);
    void FinalizeLayout();
};

struct CWidgetB {
    char m_pad[0x1f0];
    CWidgetB();
    ~CWidgetB();
};

struct CWidgetC {
    char m_pad0[0x1dc];
    uint32_t m_nFlags;
    char m_pad1E0[0x36c];
    CWidgetC();
    ~CWidgetC();
};

struct CDerivedPanel : public CBasePanel {
    CWidgetB m_wD4;
    CWidgetC m_w2C4;

    CDerivedPanel(int32_t nArg);
    virtual ~CDerivedPanel();
};

CDerivedPanel::CDerivedPanel(int32_t nArg)
    : CBasePanel(nArg)
{
    {
        CResRef rLayout("panel");
        LoadLayout(rLayout);
    }
    {
        CExoString sTag1("tag1");
        BindWidget(&m_wD4, sTag1, 1);
    }
    {
        CExoString sTag2("tag2");
        BindWidget(&m_w2C4, sTag2, 1);
    }
    m_w2C4.m_nFlags &= ~0x20u;
    FinalizeLayout();
    if (m_pSub28->GetOwner()->m_p6C != 0) {
        m_pSub28->GetOwner()->SetFlag(1);
    }
}
