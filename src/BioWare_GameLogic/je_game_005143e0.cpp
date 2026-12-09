// Function: je_game_005143e0
// Address:  0x005143e0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:51:45.609Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005143e0
/*
 * Notes:
 * Role / Subsystem:
 * `CGuiCharacterPreviewPanel::RenderPanel` renders a 3D character/model preview inside a GUI panel's viewport rectangle (when a preview model is attached) and then marks and renders two foreground overlay controls (`m_ctrlForegroundA` and `m_ctrlForegroundB`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CGuiCharacterPreviewPanel`.
 * - `pContext` (`[esp+0x4]`, `ret 0x4`): GUI render context forwarded to both foreground subcontrols.
 * - `this + 0xD8`: `SGuiRect m_rectViewport` (four `int32_t`s: x, y, width, height).
 * - `this + 0x2C4`, `+0x6A4`: two embedded `CGuiSubControl` instances (`0x3E0` bytes each), with visibility flags at `+0x38` (effective offsets `+0x2FC` and `+0x6DC`) and virtual `Render(void*)` at vtable `+0x2C`.
 * - `this + 0xA90`: `uint32_t m_bFlipModel` (selects `180.0f` vs `0.0f` yaw).
 * - `this + 0xA94`: `CModelPreview* m_pModelPreview` (virtual `RenderViewport(CModelViewport*)` at vtable `+0x1C`).
 * - `this + 0xAA8`: `float m_fCameraDistance`.
 * - Local `CModelViewport` (`0x38` bytes): constructed via `0x005DBD60`, configured via `SetViewportRect` (`0x005DBDB0`, 4 ints), `SetRotation` (`0x005DBE70`), and `SetCameraTarget` (`0x005DBE90`).
 * 
 * Algorithm & Compiler Codegen:
 * If `m_pModelPreview != NULL`, calls virtual `UpdateLayout()` (`+0x54`), copies `m_rectViewport`, initializes `vPos = (0, 0, 0)` and `CModelViewport`, applies the viewport rect, rotation `(4, m_bFlipModel ? 180.0f : 0.0f, 1)`, and camera distance, then invokes `m_pModelPreview->RenderViewport(&viewport)`. Afterward, calls inline `Show()` (`m_nFlags |= 2`) and virtual `Render(pContext)` on both subcontrols. Inlining `Show()` keeps `lea ecx, [esi+0x2C4]` and `add esi, 0x6A4` live across the flag ORs and virtual dispatches, yielding an exact 68/68 match.
 */

#include "je_common.h"

struct SGuiRect {
    int32_t m_nX;
    int32_t m_nY;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

struct CModelViewport {
    uint32_t m_aFields[14];

    CModelViewport();
    void SetViewportRect(int32_t nX, int32_t nY, int32_t nWidth, int32_t nHeight);
    void SetRotation(int32_t nAxis, float fAngle, int32_t bEnabled);
    void SetCameraTarget(const Vector3* pvTarget, float fDistance);
};

struct CModelPreview {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void RenderViewport(CModelViewport* pViewport);
};

struct CGuiSubControl {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Render(void* pContext);

    uint8_t m_pad04[0x34];
    uint32_t m_nFlags;
    uint8_t m_pad3C[0x3A4];

    void Show() {
        m_nFlags |= 2;
    }
};

struct CGuiCharacterPreviewPanel {
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2C();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3C();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4C();
    virtual void Pad50();
    virtual void UpdateLayout();

    uint8_t m_pad04[0xD4];
    SGuiRect m_rectViewport;
    uint8_t m_padE8[0x1DC];
    CGuiSubControl m_ctrlForegroundA;
    CGuiSubControl m_ctrlForegroundB;
    uint8_t m_padA84[0xC];
    uint32_t m_bFlipModel;
    CModelPreview* m_pModelPreview;
    uint8_t m_padA98[0x10];
    float m_fCameraDistance;

    void RenderPanel(void* pContext);
};

void CGuiCharacterPreviewPanel::RenderPanel(void* pContext) {
    if (m_pModelPreview) {
        UpdateLayout();
        SGuiRect rect = m_rectViewport;
        Vector3 vPos;
        vPos.x = 0.0f;
        vPos.y = 0.0f;
        vPos.z = 0.0f;
        CModelViewport viewport;
        viewport.SetViewportRect(rect.m_nX, rect.m_nY, rect.m_nWidth, rect.m_nHeight);
        viewport.SetRotation(4, m_bFlipModel ? 180.0f : 0.0f, 1);
        viewport.SetCameraTarget(&vPos, m_fCameraDistance);
        m_pModelPreview->RenderViewport(&viewport);
    }

    m_ctrlForegroundA.Show();
    m_ctrlForegroundB.Show();
    m_ctrlForegroundA.Render(pContext);
    m_ctrlForegroundB.Render(pContext);
}
