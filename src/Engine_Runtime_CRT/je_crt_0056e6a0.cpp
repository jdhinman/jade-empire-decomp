// Function: je_crt_0056e6a0
// Address:  0x0056e6a0 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:59:41.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056e6a0
/*
 * Notes:
 * Destructor CGuiModelViewPanel::~CGuiModelViewPanel() for the Jade Empire 3D model-viewer GUI panel ("lti_modelview", derived from CGuiPanel).
 * 
 * Signature: __thiscall virtual CGuiModelViewPanel::~CGuiModelViewPanel() (vftable 0x006fece8, invoked by scalar deleting destructor 0x0056e8d0).
 * 
 * Member Layout & Destruction Order (SEH states 0xb down to 0, then -1):
 * - +0x000..+0x0d3: CGuiPanel base class (~CGuiPanel 0x0051e490, state -1).
 * - +0x0d4: CGui3DViewControl m_label3D ("Label3D", size 0x9c, dtor 0x005388b0, state 0).
 * - +0x170, +0x360, +0x550: CGuiLabel m_labelBorder, m_labelLevelUp, m_labelAlignment (0x1f0 each, dtor 0x00513df0, states 1..3).
 * - +0x740: CGuiSlider m_sliderAlignment ("slAlignment", size 0x2dc, dtor 0x00523130, state 4).
 * - +0xa1c, +0xc0c, +0xdfc: CGuiLabel m_labelDisable, m_labelDisableText, m_labelDelayCover (0x1f0 each, dtor 0x00513df0, states 5..7).
 * - +0xfec: CGamePauseLock m_pauseLock (dtor 0x00457d60, state 8).
 * - +0xff8: CModelViewData* m_pModelData (owning pointer; body calls delete m_pModelData—inlining ~CExoString at +0x8 + operator delete 0x006b2306—then clears m_pModelData = 0).
 * - +0x100c: CExoArrayList<uint32_t> m_aModelIds (inlined dtor deletes element buffer if non-null, state 9).
 * - +0x1018: CExoString m_sModelName (dtor 0x005a1a50, state 0xa).
 * 
 * Body & Side Effects:
 * Notifies the global client manager at g_pClientApp->m_pModelViewManager (+0xb4) via 0x0055da10, deletes and nulls m_pModelData, then unwinds all 11 members and base CGuiPanel in reverse order.
 */

#include "je_common.h"

class CExoStringObj {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoStringObj();
    ~CExoStringObj();
};

class CSimpleArrayList {
public:
    uint32_t* m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    CSimpleArrayList();
    ~CSimpleArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

struct CModelViewData {
    uint32_t m_nField00;
    uint32_t m_nField04;
    CExoStringObj m_sName;
};

class CModelViewManager {
public:
    void OnPanelDestroyed();
};

class CClientApp {
public:
    unsigned char m_pad00[0xb4];
    CModelViewManager* m_pModelViewManager;
};

extern CClientApp* g_pClientApp;

class CGui3DViewControl {
public:
    unsigned char m_data[0x9c];

    CGui3DViewControl();
    ~CGui3DViewControl();
};

class CGuiLabel {
public:
    unsigned char m_data[0x1f0];

    CGuiLabel();
    ~CGuiLabel();
};

class CGuiSlider {
public:
    unsigned char m_data[0x2dc];

    CGuiSlider();
    ~CGuiSlider();
};

class CGamePauseLock {
public:
    void* m_vtable;

    CGamePauseLock();
    ~CGamePauseLock();
};

class CGuiPanel {
public:
    unsigned char m_pad04[0xd0];

    CGuiPanel();
    virtual ~CGuiPanel();
};

class CGuiModelViewPanel : public CGuiPanel {
public:
    CGui3DViewControl m_label3D;
    CGuiLabel m_labelBorder;
    CGuiLabel m_labelLevelUp;
    CGuiLabel m_labelAlignment;
    CGuiSlider m_sliderAlignment;
    CGuiLabel m_labelDisable;
    CGuiLabel m_labelDisableText;
    CGuiLabel m_labelDelayCover;
    CGamePauseLock m_pauseLock;
    unsigned char m_padFF0[0x8];
    CModelViewData* m_pModelData;
    unsigned char m_padFFC[0x10];
    CSimpleArrayList m_aModelIds;
    CExoStringObj m_sModelName;

    CGuiModelViewPanel();
    virtual ~CGuiModelViewPanel();
};

CGuiModelViewPanel::~CGuiModelViewPanel() {
    g_pClientApp->m_pModelViewManager->OnPanelDestroyed();
    if (m_pModelData != 0) {
        delete m_pModelData;
    }
    m_pModelData = 0;
}
