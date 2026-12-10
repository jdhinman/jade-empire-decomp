// Function: je_crt_0058ce80
// Address:  0x0058ce80 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:39:12.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0058ce80
/*
 * Notes:
 * CGuiWorldMapPanel::RenderAreaPreview (0x0058CE80, 298 bytes, Engine_Runtime_CRT.cpp) constructs a temporary map preview viewport bounded to the panel's preview widget, configures its rotation and selected location texture, and submits it to the preview renderer.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiWorldMapPanel*, ecx -> esi): world map UI panel instance.
 *   - +0x0740 m_previewWidget (CGuiPreviewWidget, GetExtent at 0x00526D20 returning 16-byte SGuiExtent).
 *   - +0x0898 m_aLocations (CMapLocationList, GetAt at 0x0040A8E0 returning CMapLocationItem** -> +0x310 m_nPreviewTexId).
 *   - +0x247C m_bFlipOrientation (int32_t: selects 180.0f vs 0.0f rotation angle).
 *   - +0x2480 m_bPreviewEnabled (int32_t), +0x24A4 m_nSelectedIndex (int32_t), +0x24BC m_pPreviewRenderer (CMapPreviewRenderer*, vtable +0x1C RenderViewport).
 * - g_pAppManager (0x0076C924): +0xA0 CServerExoApp* (GetActiveArea at 0x004246D0 -> CNWSArea* with +0x178 m_fMapWidth and +0x17C m_fMapHeight).
 * - CMapViewport (0x34 bytes on stack): ctor 0x005DBD60, SetBounds 0x005DBDB0, SetRotation 0x005DBE70, SetOverlay 0x005DBE90.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves the active area and returns early if the area, preview renderer, or preview-enabled flag is null/zero, or if either area map dimension (m_fMapWidth or m_fMapHeight) is <= 0.0f.
 * 2. Zero-initializes local SVector3 vPos, queries m_previewWidget.GetExtent(), constructs CMapViewport vp, and sets its bounds to the widget extent.
 * 3. Applies 180.0f or 0.0f rotation on axis 4 based on m_bFlipOrientation, attaches the selected location's preview texture ID (+0x310) with &vPos, and invokes m_pPreviewRenderer->RenderViewport(&vp).
 * 
 * Codegen Details:
 * - MSVC 7.1 allocates a 0x58-byte stack frame for fAngle, vPos, the SGuiExtent sret buffer, and CMapViewport, and shrink-wraps ebx/ebp/edi across GetExtent() and SetBounds().
 */

typedef signed int int32_t;

struct SGuiExtent {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class CMapViewport {
public:
    int32_t m_aData[14];

    CMapViewport();
    void SetBounds(int32_t x, int32_t y, int32_t w, int32_t h);
    void SetRotation(int32_t nAxis, float fAngle, int32_t nFlags);
    void SetOverlay(SVector3* pPos, int32_t nTextureId);
};

class CMapPreviewRenderer {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void RenderViewport(CMapViewport* pViewport);
};

class CGuiPreviewWidget {
public:
    SGuiExtent GetExtent();
};

class CMapLocationItem {
public:
    unsigned char m_pad00[0x310];
    int32_t m_nPreviewTexId;
};

class CMapLocationList {
public:
    CMapLocationItem** GetAt(int32_t nIndex);
};

class CNWSArea {
public:
    unsigned char m_pad00[0x178];
    float m_fMapWidth;
    float m_fMapHeight;
};

class CServerExoApp {
public:
    CNWSArea* GetActiveArea();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CGuiWorldMapPanel {
public:
    unsigned char m_pad00[0x740];
    CGuiPreviewWidget m_previewWidget;
    unsigned char m_pad741[0x157];
    CMapLocationList m_aLocations;
    unsigned char m_pad899[0x1BE3];
    int32_t m_bFlipOrientation;
    int32_t m_bPreviewEnabled;
    unsigned char m_pad2484[0x20];
    int32_t m_nSelectedIndex;
    unsigned char m_pad24A8[0x14];
    CMapPreviewRenderer* m_pPreviewRenderer;

    void RenderAreaPreview();
};

void CGuiWorldMapPanel::RenderAreaPreview() {
    CNWSArea* pArea = g_pAppManager->m_pServerExoApp->GetActiveArea();
    if (!pArea || !m_pPreviewRenderer || !m_bPreviewEnabled) {
        return;
    }

    if (pArea->m_fMapWidth <= 0.0f || pArea->m_fMapHeight <= 0.0f) {
        return;
    }

    SVector3 vPos;
    SGuiExtent rc;
    rc = m_previewWidget.GetExtent();
    CMapViewport vp;
    vp.SetBounds(rc.x, rc.y, rc.w, rc.h);

    float fAngle = m_bFlipOrientation ? 180.0f : 0.0f;
    vp.SetRotation(4, fAngle, 0);
    vp.SetOverlay(&vPos, (*m_aLocations.GetAt(m_nSelectedIndex))->m_nPreviewTexId);
    m_pPreviewRenderer->RenderViewport(&vp);
}
