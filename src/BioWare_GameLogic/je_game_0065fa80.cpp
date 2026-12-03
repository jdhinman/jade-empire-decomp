// Function: je_game_0065fa80
// Address:  0x0065fa80 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:00:08.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065fa80
/*
 * Notes:
 * CResStreamLoader::Load opens and parses a binary Aurora resource by name (passed as a by-value CExoString under EH state 0). It constructs a 16-byte CResRef from sName, binds it via SetResRef(resRef, 0), and demands the raw resource buffer through virtual slot +0x04 on m_pRes (+0x08). If Demand() returns null, it destroys sName and returns 0. Otherwise, it calls m_pRes->Release(), parses a 24-byte header structure (CHeaderInfo) from the buffer, computes m_f28 (+0x28) as a linear float transform of info.m_f00, stores the range (info.m_n0C - info.m_n08) at +0x24, copies info.m_n10 and info.m_n14 to +0x2c and +0x30, sets m_bLoaded (+0x20) = 1, destroys sName, and returns 1. Modders inspecting binary resource header parsing can hook Parse or Load to inspect the extracted metadata.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    ~CExoString();
};

class CResRef {
public:
    uint32_t m_data[4];
    CResRef(const CExoString& sName);
};

class CRes {
public:
    virtual void V0();
    virtual void* Demand();
    void Release();
};

struct CHeaderInfo {
    float m_f00;
    uint32_t m_f04;
    int32_t m_n08;
    int32_t m_n0C;
    uint32_t m_n10;
    uint32_t m_n14;

    void Parse(void* pData);
};

class CResStreamLoader {
public:
    uint32_t m_pad00[2];
    CRes* m_pRes;
    uint8_t m_pad0C[0x14];
    int32_t m_bLoaded;
    int32_t m_n24;
    float m_f28;
    uint32_t m_n2C;
    uint32_t m_n30;

    void SetResRef(const CResRef& resRef, int32_t flag);
    int32_t Load(CExoString sName);
};

int32_t CResStreamLoader::Load(CExoString sName) {
    CResRef resRef(sName);
    SetResRef(resRef, 0);
    void* pData = m_pRes->Demand();
    if (!pData) {
        return 0;
    }
    m_pRes->Release();
    CHeaderInfo info;
    info.Parse(pData);
    m_f28 = info.m_f00 * 1000.0f + 0.5f;
    m_n24 = info.m_n0C - info.m_n08;
    m_n2C = info.m_n10;
    m_n30 = info.m_n14;
    m_bLoaded = 1;
    return 1;
}
