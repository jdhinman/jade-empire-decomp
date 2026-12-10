// Function: je_ui_00528500
// Address:  0x00528500 (297 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:30:49.732Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00528500
/*
 * Notes:
 * CGuiTextStyle::operator= (UI_GUI_Menus.cpp, 0x00528500, 297 bytes) copies all text-rendering style properties (three RGBA colors, bitfield flags, font handle with owner fallback, alignment, 3D offset, and auxiliary metadata) from rhs into this style object and propagates color updates to m_pOwner if attached.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx) / rhs (const CGuiTextStyle&):
 *   - +0x00: m_nFontHandle (uint32_t) direct font handle; when 0 on rhs, resolved via rhs.m_pOwner->m_pFontObj->GetFontHandle() (vtable +0x08) if rhs.m_pOwner (+0x50), m_pFontObj (+0xB4), and m_bHasFont (+0xB8) are all non-zero.
 *   - +0x04/+0x08/+0x0C: m_nField04, m_nAlignment, m_nField0C (uint32_t).
 *   - +0x10: m_vOffset (CFloatVec3, 12 bytes).
 *   - +0x1C: packed uint32_t bitfields: m_nBitAlign (bits 0..1, mask 0x03), m_bBit2 (0x04), m_bBit3 (0x08), m_bBit4 (0x10), m_bBit5 (0x20), m_bBit6 (0x40).
 *   - +0x20/+0x30/+0x40: m_ColorPrimary, m_ColorSecondary, m_ColorHighlight (16-byte CGuiColor structs assigned via CGuiColor::operator= returning by value).
 *   - +0x50: m_pOwner (CGuiTextOwner*) — preserved on destination; if non-null, ApplyPrimaryColor, ApplySecondaryColor, and ApplyHighlightColor are invoked with bUpdate = 1.
 *   - +0x54: m_nField54 (uint32_t).
 * 
 * Compiler Codegen Notes:
 * Modeling CGuiColor::operator= as returning CGuiColor by value accounts for the 0x10-byte sret stack frame (sub esp, 0x10), and declaring the six C++ bitfields at +0x1C reproduces every xor/and/xor bitfield copy sequence across all 111 instructions on the first compile.
 */

#include "je_common.h"

struct CGuiColor {
    float r;
    float g;
    float b;
    float a;

    CGuiColor operator=(const CGuiColor& rhs);
};

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

class CGuiFontObject {
public:
    virtual void V00() {}
    virtual void V01() {}
    virtual uint32_t GetFontHandle() { return 0; }
};

class CGuiTextOwner {
public:
    uint8_t m_pad00[0xB4];
    CGuiFontObject* m_pFontObj;
    uint32_t m_bHasFont;
};

class CGuiTextStyle {
public:
    uint32_t m_nFontHandle;
    uint32_t m_nField04;
    uint32_t m_nAlignment;
    uint32_t m_nField0C;
    CFloatVec3 m_vOffset;
    uint32_t m_nBitAlign : 2;
    uint32_t m_bBit2 : 1;
    uint32_t m_bBit3 : 1;
    uint32_t m_bBit4 : 1;
    uint32_t m_bBit5 : 1;
    uint32_t m_bBit6 : 1;
    CGuiColor m_ColorPrimary;
    CGuiColor m_ColorSecondary;
    CGuiColor m_ColorHighlight;
    CGuiTextOwner* m_pOwner;
    uint32_t m_nField54;

    void ApplyPrimaryColor(const CGuiColor* pColor, int32_t bUpdate);
    void ApplySecondaryColor(const CGuiColor* pColor, int32_t bUpdate);
    void ApplyHighlightColor(const CGuiColor* pColor, int32_t bUpdate);
    CGuiTextStyle& operator=(const CGuiTextStyle& rhs);
};

CGuiTextStyle& CGuiTextStyle::operator=(const CGuiTextStyle& rhs) {
    m_ColorPrimary = rhs.m_ColorPrimary;
    m_ColorSecondary = rhs.m_ColorSecondary;
    m_ColorHighlight = rhs.m_ColorHighlight;
    m_nBitAlign = rhs.m_nBitAlign;
    m_nAlignment = rhs.m_nAlignment;

    uint32_t nFont = 0;
    if (rhs.m_nFontHandle) {
        nFont = rhs.m_nFontHandle;
    } else if (rhs.m_pOwner && rhs.m_pOwner->m_pFontObj && rhs.m_pOwner->m_bHasFont) {
        nFont = rhs.m_pOwner->m_pFontObj->GetFontHandle();
    }
    m_nFontHandle = nFont;

    m_nField0C = rhs.m_nField0C;
    m_bBit2 = rhs.m_bBit2;
    m_vOffset = rhs.m_vOffset;
    m_bBit3 = rhs.m_bBit3;
    m_bBit4 = rhs.m_bBit4;
    m_nField04 = rhs.m_nField04;

    if (m_pOwner) {
        ApplyPrimaryColor(&m_ColorPrimary, 1);
        ApplySecondaryColor(&m_ColorSecondary, 1);
        ApplyHighlightColor(&m_ColorHighlight, 1);
    }

    m_bBit5 = rhs.m_bBit5;
    m_bBit6 = rhs.m_bBit6;
    m_nField54 = rhs.m_nField54;
    return *this;
}
