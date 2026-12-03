// Function: je_crt_00518fc0
// Address:  0x00518fc0 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:24:35.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518fc0
/*
 * Notes:
 * Constructor for a derived GUI control class inheriting from CGuiControlBase. It first executes the inlined base constructor, setting the base vtable, zeroing +0x08, initializing +0x10 and +0x14 to -1, constructing the 12-byte CExoString member at +0x18 (entering SEH state 0), and storing the control ID read from pInit+0x18 into +0x24. It then installs the derived vtable, zeroes derived state fields at +0x30, +0x34, +0x38, and +0x2c, and heap-allocates a 0x4b8-byte CGuiWidget (guarded by SEH state 1) passing g_pGameApp->GetGuiManager() (+0xb4). After storing the widget pointer at +0x28 and returning to SEH state 0, it registers the widget with CGuiManager via RegisterWidget(m_pWidget28, 0, 1) and calls Init(pInit) to complete layout initialization.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    CExoString();
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CGuiManager;

class CGuiWidget {
public:
    CGuiWidget(CGuiManager* pMgr);
    uint8_t m_pad00[0x4b8];
};

class CGuiManager {
public:
    void RegisterWidget(CGuiWidget* pWidget, int32_t bParam2, int32_t bParam3);
};

struct CGameApp {
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CGameApp* g_pGameApp;

struct CPanelInit {
    uint8_t m_pad00[0x18];
    int32_t m_nId18;
};

class CGuiControlBase {
public:
    virtual ~CGuiControlBase();
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    int32_t m_nField10;
    int32_t m_nField14;
    CExoString m_sName18;
    int32_t m_nId24;

    CGuiControlBase(int32_t nId)
        : m_nField08(0), m_nField10(-1), m_nField14(-1), m_nId24(nId) {
    }
};

class CGuiCustomControl : public CGuiControlBase {
public:
    CGuiWidget* m_pWidget28;
    uint32_t m_nField2C;
    uint32_t m_nField30;
    uint32_t m_nField34;
    uint32_t m_nField38;

    CGuiCustomControl(CPanelInit* pInit);
    void Init(CPanelInit* pInit);
};

CGuiCustomControl::CGuiCustomControl(CPanelInit* pInit) : CGuiControlBase(pInit->m_nId18) {
    m_nField30 = 0;
    m_nField34 = 0;
    m_nField38 = 0;
    m_nField2C = 0;
    m_pWidget28 = new CGuiWidget(g_pGameApp->GetGuiManager());
    g_pGameApp->GetGuiManager()->RegisterWidget(m_pWidget28, 0, 1);
    Init(pInit);
}
