// Function: je_ui_00528f90
// Address:  0x00528f90 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:13:21.620Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00528f90
/*
 * Notes:
 * Subsystem & Role:
 * UI border / frame assignment operator CUIBorder::operator= in UI_GUI_Menus.cpp. Deep-copies all border properties (texture CResRef, dimension, inner offset, RGB color vector, and packed bitfield flags) from the source CUIBorder and, if a live CUIGeometry render object is attached, rebuilds the border geometry and reapplies its corner and edge styles.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CUIBorder* containing:
 *   - +0x00..+0x0F: CResRefEx m_resTexture (16-byte resource reference copied via CResRef::operator= at 0x00655020, which returns CResRef by value into a 16-byte stack temporary).
 *   - +0x10: int m_nDimension.
 *   - +0x14: int m_nInnerOffset.
 *   - +0x18..+0x23: Vector3 m_vColor (12-byte RGB tint).
 *   - +0x24: unsigned int bitfields: m_bEnabled (bit 0, mask 0x1), m_bPulsing (bit 1, mask 0x2), m_nCornerStyle (bits 2..5, mask 0x3C), m_nEdgeStyle (bits 6..11, mask 0xFC0).
 *   - +0x28: CUIGeometry* m_pGeometry (virtual SetBounds at vtable +0x04 taking &m_bounds at +0x04).
 * - rhs ([esp+0x1C]): const CUIBorder& source border to copy.
 * 
 * Algorithm & Side Effects:
 * 1. Copies m_resTexture, m_bPulsing, m_nCornerStyle, m_nDimension, m_nEdgeStyle, m_nInnerOffset, m_bEnabled, and m_vColor in exact order.
 * 2. If m_pGeometry is non-null, calls RebuildGeometry(this, 1) (0x005271C0), then invokes SetCornerStyle(m_nCornerStyle) and SetEdgeStyle(m_nEdgeStyle), each triggering m_pGeometry->SetBounds(&m_pGeometry->m_bounds).
 * 3. Returns *this (EAX = this).
 * 
 * Compiler Codegen Notes:
 * Passing unsigned multi-bit bitfields into inline setters taking int causes MSVC 7.1 /O2 to emit the exact redundant mov eax, [esi+0x24]; mov [esi+0x24], eax read-modify-write pairs after RebuildGeometry, matching all 68 instructions identically.
 */

#include "je_common.h"

class CResRefEx {
public:
    char m_resRef[16];
    CResRefEx operator=(const CResRefEx& rhs);
};

class CUIGeometry {
public:
    virtual void VFunc0();
    virtual void SetBounds(void* pBounds);
    int m_bounds[4];
};

class CUIBorder {
public:
    CResRefEx m_resTexture;
    int m_nDimension;
    int m_nInnerOffset;
    Vector3 m_vColor;
    unsigned int m_bEnabled : 1;
    unsigned int m_bPulsing : 1;
    unsigned int m_nCornerStyle : 4;
    unsigned int m_nEdgeStyle : 6;
    CUIGeometry* m_pGeometry;

    void RebuildGeometry(CUIBorder* pSource, int bForce);

    void SetCornerStyle(int nCornerStyle) {
        m_nCornerStyle = nCornerStyle;
        if (m_pGeometry) {
            m_pGeometry->SetBounds(&m_pGeometry->m_bounds);
        }
    }

    void SetEdgeStyle(int nEdgeStyle) {
        m_nEdgeStyle = nEdgeStyle;
        if (m_pGeometry) {
            m_pGeometry->SetBounds(&m_pGeometry->m_bounds);
        }
    }

    CUIBorder& operator=(const CUIBorder& rhs);
};

CUIBorder& CUIBorder::operator=(const CUIBorder& rhs) {
    m_resTexture = rhs.m_resTexture;
    m_bPulsing = rhs.m_bPulsing;
    m_nCornerStyle = rhs.m_nCornerStyle;
    m_nDimension = rhs.m_nDimension;
    m_nEdgeStyle = rhs.m_nEdgeStyle;
    m_nInnerOffset = rhs.m_nInnerOffset;
    m_bEnabled = rhs.m_bEnabled;
    m_vColor = rhs.m_vColor;

    if (m_pGeometry) {
        RebuildGeometry(this, 1);
        SetCornerStyle(m_nCornerStyle);
        SetEdgeStyle(m_nEdgeStyle);
    }

    return *this;
}
