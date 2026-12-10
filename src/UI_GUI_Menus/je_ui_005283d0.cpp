// Function: je_ui_005283d0
// Address:  0x005283d0 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:12:18.821Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005283d0
/*
 * Notes:
 * CGuiTextStyle::CGuiTextStyle (0x005283D0, 295 bytes, UI_GUI_Menus.cpp) is the copy constructor for the GUI text style descriptor, copying resource references, color vector, layout bitfields, and resolved font handle while detaching the owner pointer.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiTextStyle*, ecx -> esi): newly constructed text style object (returned in eax).
 * - rhs (const CGuiTextStyle&, [esp+4] -> edi): source text style to copy.
 * - Key fields: +0x00 m_pFont (void*), +0x04 m_nField04, +0x08 m_nField08, +0x0C m_nField0C, +0x10 m_vColor (12-byte SColorVec zero-initialized before copy), +0x1C bitfield word (bits 0..1 m_nAlign, bit 2 m_bWordWrap, bit 3 m_bDropShadow, bit 4 m_bFlag4, bit 5 m_bFlag5, bit 6 m_bFlag6), +0x20/+0x30/+0x40 three CResRef members (ctor 0x00654D20, operator= 0x00655020), +0x50 m_pOwner (CGuiTextOwner* with +0xB4 font provider vtable +0x08 and +0xB8 enable flag), +0x54 m_nField54.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs m_vColor (zeroing +0x10..+0x18) and the three CResRef members (+0x20, +0x30, +0x40).
 * 2. Copies all three CResRef fields via CResRef::operator=, then copies alignment bits and m_nField08.
 * 3. Resolves m_pFont from rhs.m_pFont or, if null and rhs.m_pOwner has both provider (+0xB4) and flag (+0xB8) non-zero, queries provider->GetFontResource() via vtable +0x08.
 * 4. Copies remaining scalar fields, 12-byte color vector, and individual flag bitfields, resets m_pOwner to null, copies m_nField54, and returns this.
 * 
 * Codegen Details:
 * - CResRef::operator= returning CResRef by value creates the 0x10-byte stack frame for the shared hidden sret temporary across all three assignments, and bitfield member assignments emit the exact xor/and/xor bit-insertion sequences on [esi+0x1C].
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CResRef {
public:
    uint32_t m_aData[4];

    CResRef();
    CResRef operator=(const CResRef& rhs);
};

struct SColorVec {
    int32_t m_nR;
    int32_t m_nG;
    int32_t m_nB;

    SColorVec() : m_nR(0), m_nG(0), m_nB(0) {}
};

class CGuiFontProvider {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void* GetFontResource();
};

class CGuiTextOwner {
public:
    unsigned char m_pad00[0xB4];
    CGuiFontProvider* m_pFontProvider;
    int32_t m_bHasFont;
};

class CGuiTextStyle {
public:
    void* m_pFont;
    int32_t m_nField04;
    int32_t m_nField08;
    int32_t m_nField0C;
    SColorVec m_vColor;
    uint32_t m_nAlign : 2;
    uint32_t m_bWordWrap : 1;
    uint32_t m_bDropShadow : 1;
    uint32_t m_bFlag4 : 1;
    uint32_t m_bFlag5 : 1;
    uint32_t m_bFlag6 : 1;
    CResRef m_resFont;
    CResRef m_resMaterial;
    CResRef m_resEffect;
    CGuiTextOwner* m_pOwner;
    int32_t m_nField54;

    void* ResolveFont() const {
        void* pFont = 0;
        if (m_pFont) {
            pFont = m_pFont;
        } else if (m_pOwner && m_pOwner->m_pFontProvider && m_pOwner->m_bHasFont) {
            pFont = m_pOwner->m_pFontProvider->GetFontResource();
        }
        return pFont;
    }

    CGuiTextStyle(const CGuiTextStyle& rhs);
};

CGuiTextStyle::CGuiTextStyle(const CGuiTextStyle& rhs) {
    m_resFont = rhs.m_resFont;
    m_resMaterial = rhs.m_resMaterial;
    m_resEffect = rhs.m_resEffect;
    m_nAlign = rhs.m_nAlign;
    m_nField08 = rhs.m_nField08;
    m_pFont = rhs.ResolveFont();
    m_nField0C = rhs.m_nField0C;
    m_bWordWrap = rhs.m_bWordWrap;
    m_vColor = rhs.m_vColor;
    m_bDropShadow = rhs.m_bDropShadow;
    m_bFlag4 = rhs.m_bFlag4;
    m_nField04 = rhs.m_nField04;
    m_pOwner = 0;
    m_bFlag5 = rhs.m_bFlag5;
    m_bFlag6 = rhs.m_bFlag6;
    m_nField54 = rhs.m_nField54;
}
