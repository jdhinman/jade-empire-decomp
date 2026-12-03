// Function: je_crt_004581c0
// Address:  0x004581c0 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:27:45.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004581c0
/*
 * Notes:
 * CRecord88::CRecord88 initializes a 0x88-byte game data/state record. It default-constructs a 12-byte CExoString at +0x00 (advancing EH state to 0), a trivially destructible 0x28-byte subobject at +0x0c, and a 0x14-byte subobject with a non-trivial destructor at +0x34 (advancing EH state to 1). In the constructor body, it assigns a default string literal into m_str00 via CExoString::operator=(const char*), zeroes scalar fields at +0x50, +0x54, +0x60, +0x48, +0x70, +0x74, +0x78, and +0x7c, sets the sentinel byte at +0x64 to 0xff, initializes the float field at +0x80 to 9.0f (0x41100000), and sets the integer flag at +0x84 to 1. Modders inspecting or patching defaults for this record can tune the 9.0f float parameter at +0x80 or flag at +0x84 directly.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    CExoString& operator=(const char* sz);
};

class CSub28 {
public:
    uint8_t m_pad[0x28];
    CSub28();
};

class CSub14 {
public:
    uint8_t m_pad[0x14];
    CSub14();
    ~CSub14();
};

class CRecord88 {
public:
    CExoString m_str00;
    CSub28 m_sub0C;
    CSub14 m_sub34;
    uint32_t m_f48;
    uint32_t m_f4C;
    uint32_t m_f50;
    uint32_t m_f54;
    uint32_t m_f58;
    uint32_t m_f5C;
    uint32_t m_f60;
    uint8_t m_b64;
    uint8_t m_pad65[0x0b];
    uint32_t m_f70;
    uint32_t m_f74;
    uint32_t m_f78;
    uint32_t m_f7C;
    float m_f80;
    int32_t m_f84;

    CRecord88();
};

CRecord88::CRecord88() {
    m_str00 = "default";
    m_f50 = 0;
    m_f54 = 0;
    m_f60 = 0;
    m_f48 = 0;
    m_f70 = 0;
    m_f74 = 0;
    m_f78 = 0;
    m_f7C = 0;
    m_b64 = 0xff;
    m_f80 = 9.0f;
    m_f84 = 1;
}
