// Function: je_ui_00527400
// Address:  0x00527400 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:43:46.558Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527400
/*
 * Notes:
 * CGuiImage::SetExtent (0x00527400, 298 bytes, UI_GUI_Menus.cpp) updates a GUI image control's bounding extent and recomputes its texture render extent according to the image's scaling mode and horizontal/vertical alignment flags.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiImage*, ecx -> esi): GUI image control instance.
 *   - +0x0004 m_extent (SGuiExtent: int32_t x, y, w, h; inline helpers GetRight() = x + w and GetBottom() = y + h).
 *   - +0x0058 m_renderExtent (SGuiExtent: computed destination rectangle for rendering).
 *   - +0x0068 m_pTexture (CGuiImageTexture*: vtable +0x08 GetHeight, +0x0C GetWidth).
 *   - +0x0090 m_nFlags (uint32_t: bit 1 = scale mode [0 stretch, 1 native/clamped], bits 6..8 = horizontal alignment [1 left, 2 center, 4 right], bits 9..11 = vertical alignment [0x8 top, 0x10 middle, 0x20 bottom after >> 6]).
 * - rExtent (const SGuiExtent&): new control bounding rectangle.
 * 
 * Algorithm & Side Effects:
 * 1. Copies rExtent into m_extent and returns early if m_pTexture is null.
 * 2. Switches on (m_nFlags >> 1) & 1:
 *    - Case 0 (stretch): copies rExtent directly into m_renderExtent.
 *    - Case 1 (native size with clamp and alignment): queries m_pTexture->GetHeight() into m_renderExtent.h and GetWidth() into m_renderExtent.w.
 *    - Horizontally: if m_renderExtent.w >= m_extent.w, clamps width to m_extent.w and aligns x = m_extent.x; otherwise switches on (m_nFlags >> 6) & 7 for left (m_extent.x), center ((m_extent.w - m_renderExtent.w) / 2 + m_extent.x), or right (m_extent.GetRight() - m_renderExtent.w).
 *    - Vertically: if m_renderExtent.h >= m_extent.h, clamps height to m_extent.h and aligns y = m_extent.y; otherwise switches on (m_nFlags >> 6) & 0x38 for top (m_extent.y), middle ((m_extent.h - m_renderExtent.h) / 2 + m_extent.y), or bottom (m_extent.GetBottom() - m_renderExtent.h).
 * 
 * Codegen Details:
 * - Using inline SGuiExtent::GetRight() and GetBottom() helpers matches MSVC 7.1's exact [edi+0x8]/[edi+0xC] member reloads, register coloring (edx/ecx), and out-of-line horizontal switch layout after the vertical early return.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

struct SGuiExtent {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    int32_t GetRight() const { return x + w; }
    int32_t GetBottom() const { return y + h; }
};

class CGuiImageTexture {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int32_t GetHeight();
    virtual int32_t GetWidth();
};

class CGuiImage {
public:
    unsigned char m_pad00[0x04];
    SGuiExtent m_extent;
    unsigned char m_pad14[0x44];
    SGuiExtent m_renderExtent;
    CGuiImageTexture* m_pTexture;
    unsigned char m_pad6C[0x24];
    uint32_t m_nFlags;

    void SetExtent(const SGuiExtent& rExtent);
};

void CGuiImage::SetExtent(const SGuiExtent& rExtent) {
    m_extent = rExtent;
    if (!m_pTexture) {
        return;
    }

    switch ((m_nFlags >> 1) & 1) {
        case 0:
            m_renderExtent = rExtent;
            break;
        case 1:
            m_renderExtent.h = m_pTexture->GetHeight();
            m_renderExtent.w = m_pTexture->GetWidth();

            if (m_renderExtent.w >= m_extent.w) {
                m_renderExtent.w = m_extent.w;
                m_renderExtent.x = m_extent.x;
            } else {
                switch ((m_nFlags >> 6) & 7) {
                    case 1:
                        m_renderExtent.x = m_extent.x;
                        break;
                    case 2:
                        m_renderExtent.x = (m_extent.w - m_renderExtent.w) / 2 + m_extent.x;
                        break;
                    case 4:
                        m_renderExtent.x = m_extent.GetRight() - m_renderExtent.w;
                        break;
                }
            }

            if (m_renderExtent.h >= m_extent.h) {
                m_renderExtent.h = m_extent.h;
                m_renderExtent.y = m_extent.y;
            } else {
                switch ((m_nFlags >> 6) & 0x38) {
                    case 8:
                        m_renderExtent.y = m_extent.y;
                        break;
                    case 0x10:
                        m_renderExtent.y = (m_extent.h - m_renderExtent.h) / 2 + m_extent.y;
                        break;
                    case 0x20:
                        m_renderExtent.y = m_extent.GetBottom() - m_renderExtent.h;
                        break;
                }
            }
            break;
    }
}
