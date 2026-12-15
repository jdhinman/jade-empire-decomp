// Function: je_ui_0052cba0
// Address:  0x0052cba0 (391 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:52:20.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052cba0
/*
 * Notes:
 * CGuiMenuPanel::CGuiMenuPanel (UI_GUI_Menus.cpp, VA 0x0052cba0) constructs a derived UI menu panel, initializes its sub-controls and slot array, caches the active client menu data pointer, and configures the root control layer and transform.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiMenuPanel*): inherits CGuiMenuBase (size 0xe0, m_pRootControl at +0x28).
 * - Members in exact layout order: m_nState (+0xe0), m_timer (+0xe4, 4 B), m_sTitle (+0xe8, CExoLocString 12 B), m_bActive (+0xf4), m_hList (+0xf8, initialized with 1), m_sSubtitle (+0xfc, 12 B), four CGuiTabButton controls m_tab0..m_tab3 (+0x108, +0x2f8, +0x4e8, +0x6d8; each 0x1f0 B), m_headerSlot (+0x8c8, CGuiHeaderSlot derived from CGuiSlotBase, 0x2c4 B), and m_aSlots[9] (+0xb8c, 9 x 0x2c4 B constructed via _eh_vector_constructor_iterator).
 * - pManager (CGuiManager*): forwarded to CGuiMenuBase(pManager).
 * 
 * Algorithm & Codegen Details:
 * - Installs the derived vtable after base construction, constructs each member sequentially with MSVC 7.1 SEH unwind states 0..10 (dword state 0, byte updates 1..10), and inlines CGuiHeaderSlot's derived vtable store.
 * - Caches g_pAppManager->m_pClientApp->m_pMenuData (+0xa0 -> +0x320) into g_pCurrentMenuData, calls m_pRootControl->SetRenderLayer(11), sets m_nState = 0 and m_bActive = 1, and invokes m_pRootControl->GetTransform()->SetOffset(0, 0, 0.5f, Vector3(0, 0, 0)).
 */

#include "je_common.h"

class CGuiTransform {
public:
    void SetOffset(int nX, int nY, float fScale, Vector3 vOffset);
};

class CGuiSceneNode {
public:
    virtual CGuiTransform* GetTransform() = 0;
    void SetRenderLayer(int nLayer);
};

class CGuiManager;

class CGuiMenuBase {
public:
    unsigned char m_pad04[0x24];
    CGuiSceneNode* m_pRootControl;
    unsigned char m_pad2c[0xb4];

    CGuiMenuBase(CGuiManager* pManager);
    virtual ~CGuiMenuBase();
};

class CGuiTimer {
public:
    int m_nTime;

    CGuiTimer();
    ~CGuiTimer();
};

class CExoLocString {
public:
    unsigned char m_data[0xc];

    CExoLocString();
    ~CExoLocString();
};

class CGuiListHandle {
public:
    int m_nHandle;

    CGuiListHandle(int nInitial);
    ~CGuiListHandle();
};

class CGuiTabButton {
public:
    unsigned char m_data[0x1f0];

    CGuiTabButton();
    ~CGuiTabButton();
};

class CGuiSlotBase {
public:
    unsigned char m_pad04[0x2c0];

    CGuiSlotBase();
    virtual ~CGuiSlotBase();
};

class CGuiHeaderSlot : public CGuiSlotBase {
public:
    CGuiHeaderSlot() {}
    virtual ~CGuiHeaderSlot();
};

struct CClientExoApp {
    unsigned char m_pad00[0x320];
    void* m_pMenuData;
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientApp;
};

extern CAppManager* g_pAppManager;
extern void* g_pCurrentMenuData;

class CGuiMenuPanel : public CGuiMenuBase {
public:
    int m_nState;
    CGuiTimer m_timer;
    CExoLocString m_sTitle;
    int m_bActive;
    CGuiListHandle m_hList;
    CExoLocString m_sSubtitle;
    CGuiTabButton m_tab0;
    CGuiTabButton m_tab1;
    CGuiTabButton m_tab2;
    CGuiTabButton m_tab3;
    CGuiHeaderSlot m_headerSlot;
    CGuiSlotBase m_aSlots[9];

    CGuiMenuPanel(CGuiManager* pManager);
    virtual ~CGuiMenuPanel();
};

CGuiMenuPanel::CGuiMenuPanel(CGuiManager* pManager)
    : CGuiMenuBase(pManager)
    , m_hList(1)
{
    g_pCurrentMenuData = g_pAppManager->m_pClientApp->m_pMenuData;
    m_pRootControl->SetRenderLayer(11);
    m_nState = 0;
    m_bActive = 1;
    Vector3 vZero;
    vZero.x = 0.0f;
    vZero.y = 0.0f;
    vZero.z = 0.0f;
    m_pRootControl->GetTransform()->SetOffset(0, 0, 0.5f, vZero);
}
