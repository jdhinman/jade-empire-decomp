// Function: je_render_00648aa0
// Address:  0x00648aa0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:38:10.448Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648aa0
/*
 * Notes:
 * CAuroraD3D9Renderer::GetViewportRect (0x00648aa0) reads four consecutive 32-bit fields from the active viewport/rectangle record pointed to by m_pViewportRect (+0x2D4) and writes them into four caller-supplied output pointers.
 * 
 * Subsystem & Layout:
 * Part of the Aurora D3D9 renderer subsystem (Aurora_Renderer_D3D9.cpp).
 * - +0x2D4 m_pViewportRect (CAuroraViewportRect*): non-NULL pointer to a 16-byte record:
 *   - +0x00 m_nX (int32_t / 32-bit scalar)
 *   - +0x04 m_nY (int32_t / 32-bit scalar)
 *   - +0x08 m_nWidth (int32_t / 32-bit scalar)
 *   - +0x0C m_nHeight (int32_t / 32-bit scalar)
 * 
 * Parameters & Return:
 * - this (ECX): const CAuroraD3D9Renderer* instance
 * - pX, pY, pWidth, pHeight ([esp+0x4..0x10], __thiscall, ret 0x10): four non-NULL output pointers receiving the four 32-bit values.
 * - Returns void.
 * 
 * Algorithm & Edge Cases:
 * Performs four direct dereference-and-store copies without NULL checks on m_pViewportRect or any of the four output pointers. Callers must guarantee all five pointers are valid.
 * 
 * Codegen Notes:
 * Because MSVC 7.1 (/O2) assumes arbitrary int32_t* writes may alias this->m_pViewportRect, it reloads [ecx+0x2d4] before each of the four reads, alternating scratch registers EAX/EDX and finally clobbering ECX on the fourth load, matching all 17 instructions with zero stack frame.
 */

#include "je_common.h"

struct CAuroraViewportRect {
    int32_t m_nX;
    int32_t m_nY;
    int32_t m_nWidth;
    int32_t m_nHeight;
};

class CAuroraD3D9Renderer {
public:
    uint8_t m_pad000[0x2d4];
    CAuroraViewportRect* m_pViewportRect;

    void GetViewportRect(int32_t* pX, int32_t* pY, int32_t* pWidth, int32_t* pHeight) const;
};

void CAuroraD3D9Renderer::GetViewportRect(int32_t* pX, int32_t* pY, int32_t* pWidth, int32_t* pHeight) const {
    *pX = m_pViewportRect->m_nX;
    *pY = m_pViewportRect->m_nY;
    *pWidth = m_pViewportRect->m_nWidth;
    *pHeight = m_pViewportRect->m_nHeight;
}
