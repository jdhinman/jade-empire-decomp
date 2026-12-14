// Function: je_ui_00527530
// Address:  0x00527530 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:08:06.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00527530
/*
 * Notes:
 * CGuiVisualElement::Render (0x00527530, UI_GUI_Menus.cpp) updates a UI visual element's animation state and submits its textured/tinted 2D quad descriptor to the Aurora GUI quad renderer.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CGuiVisualElement* (ECX); takes a single float parameter fDeltaTime (ret 0x4) and returns void.
 * 
 * Struct Offsets and Algorithm:
 * 1. Updates the embedded CGuiPanelAnimator at +0x14 via 0x0052b2a0(this, fDeltaTime).
 * 2. Exits early if m_pRenderer (+0x68), m_nWidth (+0x0c), or m_nHeight (+0x10) is zero.
 * 3. Selects fAlpha from m_fAlpha (+0x80), overriding it with global g_fGuiGlobalAlpha (0x0075b640, default 1.0f) when bit 0 of m_nFlags (+0x90) is set.
 * 4. Constructs a 0x38-byte CAuroraQuadParams on the stack (0x005dbd60), populates screen bounds from +0x58..+0x64 (0x005dbdb0), sets the 4-bit blend mode ((m_nFlags >> 2) & 0xf) and m_pTexture (+0x7c) with filter 0 (0x005dbe70), and sets RGB color (&m_vColor at +0x84) and alpha (0x005dbe90).
 * 5. Submits the quad via virtual m_pRenderer->DrawQuad(&cQuad) (vtable +0x1c).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) allocates a 0x38-byte frameless stack area for cQuad, reuses the dead fDeltaTime parameter slot [esp+0x40] to spill fAlpha via integer movs (avoiding x87 traffic), and masks the shifted blend mode into DL with and dl, 0xf.
 */

#include "je_common.h"

class CGuiQuadRenderer {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void DrawQuad(void* pQuadParams);
};

class CAuroraQuadParams {
public:
    CAuroraQuadParams();
    void SetRect(float fLeft, float fTop, float fWidth, float fHeight);
    void SetTextureAndBlend(uint8_t nBlendMode, void* pTexture, int nFilter);
    void SetColorAndAlpha(const Vector3* pColor, float fAlpha);

    uint32_t m_aData[14];
};

class CGuiPanelAnimator {
public:
    void Update(void* pOwner, float fDeltaTime);
};

extern float g_fGuiGlobalAlpha;

class CGuiVisualElement {
public:
    unsigned char m_pad000[0x0c];
    int32_t m_nWidth;
    int32_t m_nHeight;
    CGuiPanelAnimator m_cAnimator;
    unsigned char m_pad015[0x43];
    float m_fLeft;
    float m_fTop;
    float m_fRight;
    float m_fBottom;
    CGuiQuadRenderer* m_pRenderer;
    unsigned char m_pad06c[0x10];
    void* m_pTexture;
    float m_fAlpha;
    Vector3 m_vColor;
    uint32_t m_nFlags;

    void Render(float fDeltaTime);
};

void CGuiVisualElement::Render(float fDeltaTime) {
    m_cAnimator.Update(this, fDeltaTime);
    if (m_pRenderer && m_nWidth && m_nHeight) {
        float fAlpha = m_fAlpha;
        if (m_nFlags & 0x1) {
            fAlpha = g_fGuiGlobalAlpha;
        }

        CAuroraQuadParams cQuad;
        cQuad.SetRect(m_fLeft, m_fTop, m_fRight, m_fBottom);
        cQuad.SetTextureAndBlend((uint8_t)((m_nFlags >> 2) & 0xf), m_pTexture, 0);
        cQuad.SetColorAndAlpha(&m_vColor, fAlpha);
        m_pRenderer->DrawQuad(&cQuad);
    }
}
