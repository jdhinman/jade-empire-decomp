// Function: je_game_006831f0
// Address:  0x006831f0 (652 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-29T22:29:06.259Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006831f0
/*
 * Notes:
 * Primary constructor for the core game engine singleton (CGameEngine, total layout exceeding 0x2AC28 bytes), registering its global instance pointer g_pEngine = this during initialization. It constructs a 64-element array of 12-byte entries at +0x0004 via the vector constructor iterator, initializes embedded subsystems across +0x0334, +0x03DA, +0x03EA, +0x040C, the large fixed-capacity CPoolMgr at +0x0448 (size 0x20980), and additional runtime managers at +0x20DE4, +0x20E88, +0x2AAD4, +0x2AAE4, +0x2AAF0, +0x2AB4C, +0x2AC00, and +0x2AC18, along with two pairs of zero-initialized CVector3 fields at +0x041C/+0x0428 and +0x20E54/+0x20E60. In the constructor body it sets default tuning floats (0.1f at +0x0400, 100.0f at +0x0404, 1.0f at +0x0320, 5.0f at +0x0310), resets sentinel indices (-1 at +0x03D4, +0x20E80, +0x20E84, +0x2ABB0), initializes the sub-object at +0x2AAD4, and calls the global startup hook g_globalSub.OnInit(). Valuable for modders locating engine singleton offsets and default camera/timing float parameters.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CElem0C {
    uint8_t m_pad[0x0c];
    CElem0C();
    ~CElem0C();
};

struct CMem334 {
    uint8_t m_pad[0xa0];
    CMem334();
    ~CMem334();
};

struct CMem3DA {
    uint8_t m_pad[0x10];
    CMem3DA();
};

struct CMem3EA {
    uint8_t m_pad[0x12];
    CMem3EA();
};

struct CMem40C {
    uint8_t m_pad[0x10];
    CMem40C();
};

struct CPoolMgr {
    uint8_t m_pad[0x20998];
    CPoolMgr();
    ~CPoolMgr();
};

struct CMem20DE4 {
    uint8_t m_pad[0x5c];
    CMem20DE4();
    ~CMem20DE4();
};

struct CMem20E88 {
    uint8_t m_pad[0x9c4c];
    CMem20E88();
};

struct CMem2AAD4 {
    uint8_t m_pad[0x0c];
    CMem2AAD4();
    ~CMem2AAD4();
    void Init(const char* szName);
};

struct CMem2AAE4 {
    uint8_t m_pad[0x0c];
    CMem2AAE4();
    ~CMem2AAE4();
};

struct CMem2AAF0 {
    uint8_t m_pad[0x5c];
    CMem2AAF0();
    ~CMem2AAF0();
};

struct CMem2AB4C {
    uint8_t m_pad[0x64];
    CMem2AB4C();
    ~CMem2AB4C();
};

struct CMem2AC00 {
    uint8_t m_pad[0x10];
    CMem2AC00();
};

struct CMem2AC18 {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    CMem2AC18() {
        m_b = 0;
        m_c = 0;
        m_a = 0;
        Init(0);
    }
    ~CMem2AC18();
    void Init(int32_t nVal);
};

struct CGlobalSub {
    void OnInit();
};

extern CGlobalSub g_globalSub;

struct CGameEngineBase {
    CGameEngineBase() {}
    virtual ~CGameEngineBase();
};

struct CVector3 {
    uint32_t x, y, z;
    CVector3() : x(0), y(0), z(0) {}
};

struct CGameEngine;
extern CGameEngine* g_pEngine;

struct CGameEngine : public CGameEngineBase {
    CElem0C m_arr04[0x40];          // 0x0004..0x0303
    uint32_t m_n304;                // 0x0304
    uint32_t m_n308;                // 0x0308
    uint8_t m_b30c;                 // 0x030c
    uint8_t m_pad30d[3];
    float m_f310;                   // 0x0310
    uint8_t m_b314;                 // 0x0314
    uint8_t m_pad315[3];
    uint32_t m_n318;                // 0x0318
    uint32_t m_n31c;                // 0x031c
    float m_f320;                   // 0x0320
    uint32_t m_pad324;              // 0x0324
    uint8_t m_b328;                 // 0x0328
    uint8_t m_pad329[3];
    uint32_t m_n32c;                // 0x032c
    uint32_t m_n330;                // 0x0330
    CMem334 m_m334;                 // 0x0334..0x03d3
    int32_t m_n3d4;                 // 0x03d4
    uint8_t m_b3d8;                 // 0x03d8
    uint8_t m_b3d9;                 // 0x03d9
    CMem3DA m_m3da;                 // 0x03da..0x03e9
    CMem3EA m_m3ea;                 // 0x03ea..0x03fb
    uint32_t m_n3fc;                // 0x03fc
    float m_f400;                   // 0x0400
    float m_f404;                   // 0x0404
    uint32_t m_n408;                // 0x0408
    CMem40C m_m40c;                 // 0x040c..0x041b
    CVector3 m_v41c;                // 0x041c..0x0427
    CVector3 m_v428;                // 0x0428..0x0433
    uint32_t m_pad434[3];           // 0x0434..0x043f
    uint32_t m_n440;                // 0x0440
    uint32_t m_n444;                // 0x0444
    CPoolMgr m_pools;               // 0x0448..0x20ddf
    uint32_t m_n20de0;              // 0x20de0
    CMem20DE4 m_m20de4;             // 0x20de4..0x20e3f
    uint32_t m_n20e40;              // 0x20e40
    uint32_t m_n20e44;              // 0x20e44
    uint32_t m_pad20e48;            // 0x20e48
    uint32_t m_n20e4c;              // 0x20e4c
    uint32_t m_n20e50;              // 0x20e50
    CVector3 m_v20e54;              // 0x20e54..0x20e5f
    CVector3 m_v20e60;              // 0x20e60..0x20e6b
    uint32_t m_n20e6c;              // 0x20e6c
    uint32_t m_n20e70;              // 0x20e70
    uint32_t m_n20e74;              // 0x20e74
    uint32_t m_n20e78;              // 0x20e78
    uint32_t m_n20e7c;              // 0x20e7c
    int32_t m_n20e80;               // 0x20e80
    int32_t m_n20e84;               // 0x20e84
    CMem20E88 m_m20e88;             // 0x20e88..0x2aad3
    CMem2AAD4 m_m2aad4;             // 0x2aad4..0x2aadf
    uint8_t m_b2aae0;               // 0x2aae0
    uint8_t m_b2aae1;               // 0x2aae1
    uint8_t m_pad2aae2[2];
    CMem2AAE4 m_m2aae4;             // 0x2aae4..0x2aaef
    CMem2AAF0 m_m2aaf0;             // 0x2aaf0..0x2ab4b
    CMem2AB4C m_m2ab4c;             // 0x2ab4c..0x2abaf
    int32_t m_n2abb0;               // 0x2abb0
    uint32_t m_n2abb4;              // 0x2abb4
    uint32_t m_n2abb8;              // 0x2abb8
    uint32_t m_n2abbc;              // 0x2abbc
    uint8_t m_b2abc0;               // 0x2abc0
    uint8_t m_pad2abc1[0x3f];
    CMem2AC00 m_m2ac00;             // 0x2ac00..0x2ac0f
    uint32_t m_n2ac10;              // 0x2ac10
    uint32_t m_pad2ac14;            // 0x2ac14
    CMem2AC18 m_m2ac18;             // 0x2ac18..0x2ac23
    uint32_t m_n2ac24;              // 0x2ac24

    CGameEngine();
};

CGameEngine::CGameEngine()
    : m_n3d4(-1),
      m_n2abb0(-1), m_n2abb4(0), m_n2abb8(0), m_n2abbc(0), m_b2abc0(0)
{
    m_b3d9 = 0;
    m_n444 = 0;
    m_n440 = 0;
    m_n3fc = 0;
    m_f400 = 0.1f;
    m_f404 = 100.0f;
    m_n408 = 0;
    m_n20de0 = 0;
    m_n32c = 0;
    m_n330 = 0;
    m_n20e44 = 0;
    m_n20e4c = 0;
    m_n20e50 = 0;
    m_m2aad4.Init("init");
    m_b2aae0 = 0;
    m_b3d8 = 0;
    g_pEngine = this;
    m_n20e40 = 0;
    m_n20e78 = 0;
    m_n20e7c = 0;
    m_n20e80 = -1;
    m_n20e84 = -1;
    m_b2aae1 = 0;
    m_n20e6c = 0;
    m_n20e70 = 0;
    m_n20e74 = 0;
    m_b328 = 0;
    m_n304 = 0;
    m_n308 = 0;
    m_b30c = 0;
    m_n2ac10 = 0;
    m_b314 = 0;
    m_n31c = 0;
    m_n318 = 0;
    m_f320 = 1.0f;
    m_n2ac24 = 0;
    m_f310 = 5.0f;
    g_globalSub.OnInit();
}
