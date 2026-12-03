// Function: je_crt_004d8fa0
// Address:  0x004d8fa0 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:21:05.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8fa0
/*
 * Notes:
 * Default constructor for an AI/creature/audio state controller (size >= 0x11c) embedding a 12-byte container at +0x14 (EH state 0), a 3D CVector at +0x40, a 0x14-byte resource helper at +0x60, and an audio sub-object at +0xac (EH state 1). It initializes default object IDs (+0x04, +0x5c, +0x98) to -1, global default references (+0x54, +0x78) to g_nDefault, limit/timer field +0x08 to 0x32 (50), active flags (+0x94, +0xa8) to 1, queries initial timestamp/coordinate pair (+0x2c, +0x30) from g_pEngine->m_pSubD0, sets double field +0x110 to 1.0, and clears remaining scalar fields.
 */

typedef int int32_t;

extern int32_t g_nDefault;

struct CSub14 {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CSub14() {
        m_b = 0;
        m_a = 0;
        m_c = 0;
    }
    ~CSub14();
};

struct CVector {
    float x, y, z;
    CVector() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

struct CSub60 {
    char m_pad[0x14];
    CSub60();
};

struct CSubAC {
    char m_pad[0x60];
    CSubAC();
    ~CSubAC();
};

struct CSubD0 {
    void GetPair(int32_t* pA, int32_t* pB);
};

struct CEngine {
    char m_pad0[0xd0];
    CSubD0* m_pSubD0;
};

extern CEngine* g_pEngine;

struct CObj {
    int32_t m_n00;
    int32_t m_n04;
    int32_t m_n08;
    int32_t m_n0C;
    int32_t m_n10;
    CSub14 m_sub14;
    int32_t m_n20;
    int32_t m_n24;
    int32_t m_n28;
    int32_t m_n2C;
    int32_t m_n30;
    char m_pad34[0x40 - 0x34];
    CVector m_v40;
    char m_pad4C[0x54 - 0x4c];
    int32_t m_n54;
    int32_t m_n58;
    int32_t m_n5C;
    CSub60 m_sub60;
    int32_t m_n74;
    int32_t m_n78;
    char m_pad7C[0x90 - 0x7c];
    int32_t m_n90;
    int32_t m_n94;
    int32_t m_n98;
    int32_t m_n9C;
    int32_t m_nA0;
    int32_t m_nA4;
    int32_t m_nA8;
    CSubAC m_subAC;
    int32_t m_n10C;
    double m_d110;
    int32_t m_n118;

    CObj();
};

CObj::CObj() : m_n54(g_nDefault) {
    m_n04 = -1;
    m_n5C = -1;
    m_n00 = 0;
    m_n08 = 0x32;
    m_n0C = 0;
    m_n10 = 0;
    m_n24 = 0;
    m_n28 = 0;
    m_n58 = 0;
    m_n54 = g_nDefault;
    m_n74 = 0;
    m_n78 = g_nDefault;
    m_n98 = -1;
    m_n94 = 1;
    m_nA8 = 1;
    m_n90 = 0;
    m_n9C = 0;
    m_nA0 = 0;
    m_nA4 = 0;
    m_n10C = 0;
    g_pEngine->m_pSubD0->GetPair(&m_n2C, &m_n30);
    m_d110 = 1.0;
    m_n118 = 0;
}
