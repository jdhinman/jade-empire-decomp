// Function: je_crt_00406560
// Address:  0x00406560 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:30:19.690Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406560
/*
 * Notes:
 * CTrackerObj::CTrackerObj constructs a 0x30-byte tracked engine object and registers it with the global manager at offset +0xeba0 of the application object (g_pApp->m_pMgrEBA0). It first runs an inlined InitDefaults() helper that allocates a sequential ID from g_nNextId++, initializes float parameters m_f08 (+0x08) to 1.0f and m_f14/m_f20 (+0x14, +0x20) to -1.0f, zeroes the remaining fields, and sets m_f2C (+0x2c) to 8. It then overrides m_nId (+0x00) with a2, m_f04 (+0x04) with a1, and m_f18 (+0x18) with a3. Before calling pMgr->Register(this), it asserts that pMgr is non-null, routing any failure to g_pDebugRoot->m_pAssert->AssertFail(0x88, file, 0). Modders hooking object lifecycle tracking can intercept Register(this) to observe every newly instantiated tracker object.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CAssertMgr {
public:
    void AssertFail(int32_t line, const char* szFile, int32_t flag);
};

class CDebugRoot {
public:
    uint32_t m_pad00[2];
    CAssertMgr* m_pAssert;
};

class CTrackerObj;

class CTrackerMgr {
public:
    void Register(CTrackerObj* pObj);
};

class CApp {
public:
    uint8_t m_pad00[0xeba0];
    CTrackerMgr* m_pMgrEBA0;
};

extern uint32_t g_nNextId;
extern CApp* g_pApp;
extern CDebugRoot* g_pDebugRoot;

class CTrackerObj {
public:
    uint32_t m_nId;
    uint32_t m_f04;
    float m_f08;
    uint32_t m_f0C;
    uint32_t m_f10;
    float m_f14;
    uint32_t m_f18;
    uint32_t m_f1C;
    float m_f20;
    uint32_t m_f24;
    uint32_t m_f28;
    uint32_t m_f2C;

    void InitDefaults() {
        m_nId = g_nNextId++;
        m_f04 = 0;
        m_f08 = 1.0f;
        m_f0C = 0;
        m_f10 = 0;
        m_f14 = -1.0f;
        m_f18 = 0;
        m_f1C = 0;
        m_f20 = -1.0f;
        m_f24 = 0;
        m_f28 = 0;
        m_f2C = 8;
    }

    CTrackerObj(uint32_t a1, uint32_t a2, uint32_t a3);
};

CTrackerObj::CTrackerObj(uint32_t a1, uint32_t a2, uint32_t a3) {
    InitDefaults();
    m_nId = a2;
    m_f04 = a1;
    m_f18 = a3;
    CTrackerMgr* pMgr = g_pApp->m_pMgrEBA0;
    if (pMgr == 0) {
        g_pDebugRoot->m_pAssert->AssertFail(0x88, "file.cpp", 0);
    }
    pMgr->Register(this);
}
