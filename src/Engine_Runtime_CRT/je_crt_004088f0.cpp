// Function: je_crt_004088f0
// Address:  0x004088f0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:35:42.534Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004088f0
/*
 * Notes:
 * CConfigObj::CConfigObj initializes a 0x9c-byte game configuration/descriptor object containing three 12-byte CExoString members (+0x00, +0x2c, +0x64, tracked across EH states 0..2) and a 16-byte CResRef member at +0x54. In the constructor body, it assigns a default string literal to m_s00, sets the leading float parameter at +0x0c to 1.0f (0x3f800000), zeroes fields at +0x10..+0x28, +0x3c, +0x48, and +0x4c, and initializes sentinel index fields at +0x38, +0x40, +0x44, and +0x50 to -1. It then assigns an empty string to m_res54 via CResRef::operator=(const char*) (returning a 16-byte CResRef by value into a hidden stack slot), zeroes trailing fields at +0x78, +0x88, +0x8c, +0x94, and +0x98, sets sentinels at +0x70, +0x7c, and +0x84 to -1, and sets the float at +0x90 to -1.0f (0xbf800000).
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* sz);
};

class CResRef {
public:
    uint32_t m_data[4];
    CResRef();
    CResRef operator=(const char* sz);
};

class CConfigObj {
public:
    CExoString m_s00;
    float m_f0C;
    uint32_t m_f10;
    uint32_t m_f14;
    uint32_t m_f18;
    uint32_t m_f1C;
    uint32_t m_f20;
    uint32_t m_f24;
    uint32_t m_f28;
    CExoString m_s2C;
    int32_t m_f38;
    uint32_t m_f3C;
    int32_t m_f40;
    int32_t m_f44;
    uint32_t m_f48;
    uint32_t m_f4C;
    int32_t m_f50;
    CResRef m_res54;
    CExoString m_s64;
    int32_t m_f70;
    uint32_t m_f74;
    uint32_t m_f78;
    int32_t m_f7C;
    uint32_t m_f80;
    int32_t m_f84;
    uint32_t m_f88;
    uint32_t m_f8C;
    float m_f90;
    uint32_t m_f94;
    uint32_t m_f98;

    CConfigObj();
};

CConfigObj::CConfigObj() {
    m_s00 = "default";
    m_f0C = 1.0f;
    m_f10 = 0;
    m_f14 = 0;
    m_f18 = 0;
    m_f1C = 0;
    m_f20 = 0;
    m_f24 = 0;
    m_f28 = 0;
    m_f38 = -1;
    m_f3C = 0;
    m_f40 = -1;
    m_f44 = -1;
    m_f48 = 0;
    m_f4C = 0;
    m_f50 = -1;
    m_res54 = "";
    m_f78 = 0;
    m_f88 = 0;
    m_f8C = 0;
    m_f94 = 0;
    m_f98 = 0;
    m_f70 = -1;
    m_f7C = -1;
    m_f84 = -1;
    m_f90 = -1.0f;
}
