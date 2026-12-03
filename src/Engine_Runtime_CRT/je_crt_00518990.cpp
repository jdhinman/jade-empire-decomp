// Function: je_crt_00518990
// Address:  0x00518990 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:06:45.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00518990
/*
 * Notes:
 * Virtual destructor for a derived GUI control owning two child widgets at offsets +0x28 and +0x2c, inheriting from CGuiControlBase (which holds a 12-byte CExoString name at +0x18). On entry (SEH state 0), it installs the derived vtable and tears down m_pWidget2C (+0x2c) followed by m_pWidget28 (+0x28): for each non-null widget, it unregisters it from CGuiManager (g_pGameApp+0xb4 via inline GetGuiManager()), deletes it via its virtual scalar deleting destructor (vtable slot 0, flag 1), and clears the pointer to null. Finally, it transitions to SEH state -1, restores the CGuiControlBase vtable, and destroys m_sName18 at +0x18 before restoring FS:[0].
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    ~CExoString();
    uint32_t m_a, m_b, m_c;
};

class CGuiWidget {
public:
    virtual ~CGuiWidget();
};

class CGuiManager {
public:
    void UnregisterWidget(CGuiWidget* pWidget);
};

struct CGameApp {
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;
    CGuiManager* GetGuiManager() { return m_pGuiManager; }
};

extern CGameApp* g_pGameApp;

class CGuiControlBase {
public:
    virtual ~CGuiControlBase() {}
    uint8_t m_pad04[0x14];
    CExoString m_sName18;
    uint32_t m_nField24;
};

class CGuiDualWidget : public CGuiControlBase {
public:
    CGuiWidget* m_pWidget28;
    CGuiWidget* m_pWidget2C;

    virtual ~CGuiDualWidget();
};

CGuiDualWidget::~CGuiDualWidget() {
    if (m_pWidget2C != 0) {
        g_pGameApp->GetGuiManager()->UnregisterWidget(m_pWidget2C);
        delete m_pWidget2C;
        m_pWidget2C = 0;
    }
    if (m_pWidget28 != 0) {
        g_pGameApp->GetGuiManager()->UnregisterWidget(m_pWidget28);
        delete m_pWidget28;
        m_pWidget28 = 0;
    }
}
