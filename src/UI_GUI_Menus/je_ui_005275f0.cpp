// Function: je_ui_005275f0
// Address:  0x005275f0 (174 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:56:49.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005275f0
/*
 * Notes:
 * Default constructor for a 0x38-byte GUI text style / font descriptor inheriting from CGuiBase. After constructing CGuiBase (SEH state 0), it default-constructs the 16-byte CResRef font/resource identifier at +0x10 and zeroes the RGB CColor3 at +0x20..+0x28. In the body, it assigns an empty string to m_resRef10 via BioWare by-value CResRef::operator= (16-byte sret), then assigns CColor3(1.0f, 1.0f, 1.0f) (white) to m_color20, reusing the sret stack slots. It next updates seven 1-bit style flags packed at +0x30 (clearing bits 1, 2, 4, 5, 6 and setting bits 0 and 3 via mask 0xffffff89 | 0x09), zeroes +0x34, sets +0x0c to -1, and sets alpha at +0x2c to 1.0f before returning this.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CResRef {
public:
    CResRef();
    CResRef operator=(const char* szName);
    uint32_t m_a[4];
};

struct CColor3 {
    float r, g, b;
    CColor3() : r(0.0f), g(0.0f), b(0.0f) {}
    CColor3(float cr, float cg, float cb) : r(cr), g(cg), b(cb) {}
};

class CGuiBase {
public:
    CGuiBase();
    ~CGuiBase();
    uint32_t m_pad00[3];
    int32_t m_nField0C;
};

class CGuiTextStyle : public CGuiBase {
public:
    CResRef m_resRef10;
    CColor3 m_color20;
    float m_fAlpha2C;
    uint32_t m_b0 : 1;
    uint32_t m_b1 : 1;
    uint32_t m_b2 : 1;
    uint32_t m_b3 : 1;
    uint32_t m_b4 : 1;
    uint32_t m_b5 : 1;
    uint32_t m_b6 : 1;
    uint32_t m_nField34;

    CGuiTextStyle();
};

CGuiTextStyle::CGuiTextStyle() {
    m_resRef10 = "";
    m_color20 = CColor3(1.0f, 1.0f, 1.0f);
    m_b0 = 1;
    m_b1 = 0;
    m_b2 = 0;
    m_b3 = 1;
    m_b4 = 0;
    m_b5 = 0;
    m_nField34 = 0;
    m_b6 = 0;
    m_nField0C = -1;
    m_fAlpha2C = 1.0f;
}
