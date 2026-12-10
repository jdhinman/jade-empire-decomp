// Function: je_crt_005161a0
// Address:  0x005161a0 (370 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:10:37.512Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005161a0
/*
 * Notes:
 * CControlOptionsPanel::SetCompactMode switches the control-options GUI screen between its full 640x480 layout (opt_control background) and a compact 88x88 overlay positioned at (512, 40). It copies the embedded preview widget's SGuiExtent (+0xd8), stores m_bCompactMode (+0x128c), and toggles pointer visibility via g_pAppManager->SetPointerVisible(bCompact == 0, 0). In compact mode, it sets m_fScale (+0x1288) to 0.5f, configures the 88x88 panel bounds, and clears the background CResRef; in full mode, it restores m_fScale to 1.0f, sets full 640x480 bounds, and loads opt_control. It then rescales the preview widget's width and height from m_nBasePreviewW (+0x1294) and m_nBasePreviewH (+0x1298) using inline x87 truncation, applies both extents via virtual SetExtent (+0x04), updates m_cToggleControl (+0x2c4) bit 1 at +0x38 via inline SetVisible, notifies OnChildChanged (+0x08), and invokes UpdateControlStates.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CResRef {
    unsigned int m_nData[4];

    CResRef(const char* pName);
};

struct CGuiSubControl {
    virtual void VFunc00();
    virtual void SetExtent(SGuiExtent* pExtent);

    SGuiExtent m_cExtent;
};

struct CGuiToggleControl {
    unsigned int m_pad00[14];
    unsigned int m_bBit0 : 1;
    unsigned int m_bVisible : 1;

    void SetVisible(int bVisible) { m_bVisible = bVisible; }
};

struct CAppManager {
    void SetPointerVisible(int bVisible, int bLock);
};

extern CAppManager* g_pAppManager;

struct CControlOptionsPanel {
    virtual void VFunc00();
    virtual void SetExtent(SGuiExtent* pExtent);
    virtual void OnChildChanged(CGuiToggleControl* pCtrl, int nFlags);

    SGuiExtent m_cExtent;
    unsigned int m_pad14[48];
    CGuiSubControl m_cPreviewWidget;
    unsigned int m_padE8[119];
    CGuiToggleControl m_cToggleControl;
    unsigned int m_pad300[994];
    float m_fScale;
    int m_bCompactMode;
    unsigned int m_pad1290;
    int m_nBasePreviewW;
    int m_nBasePreviewH;

    void SetBackgroundResRef(CResRef* pResRef);
    void UpdateControlStates(int bFullMode);
    void SetCompactMode(int bCompact);
};

void CControlOptionsPanel::SetCompactMode(int bCompact) {
    SGuiExtent cSubExtent = m_cPreviewWidget.m_cExtent;
    m_bCompactMode = bCompact;
    g_pAppManager->SetPointerVisible(bCompact == 0, 0);
    if (m_bCompactMode != 0) {
        m_fScale = 0.5f;
        m_cExtent.m_nTop = 40;
        m_cExtent.m_nLeft = 512;
        m_cExtent.m_nWidth = 88;
        m_cExtent.m_nHeight = 88;
        CResRef cRef("");
        SetBackgroundResRef(&cRef);
    } else {
        m_fScale = 1.0f;
        m_cExtent.m_nTop = 0;
        m_cExtent.m_nLeft = 0;
        m_cExtent.m_nWidth = 640;
        m_cExtent.m_nHeight = 480;
        CResRef cRef("opt_control");
        SetBackgroundResRef(&cRef);
    }
    cSubExtent.m_nWidth = (int)((float)m_nBasePreviewW * m_fScale);
    cSubExtent.m_nHeight = (int)((float)m_nBasePreviewH * m_fScale);
    m_cPreviewWidget.SetExtent(&cSubExtent);
    SetExtent(&m_cExtent);
    m_cToggleControl.SetVisible(m_bCompactMode == 0);
    OnChildChanged(&m_cToggleControl, 0);
    UpdateControlStates(m_bCompactMode == 0);
}
