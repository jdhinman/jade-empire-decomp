// Function: je_crt_004e0280
// Address:  0x004e0280 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:21:06.525Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0280
/*
 * Notes:
 * CParamLoader::LoadParam resolves a typed parameter entry (type 6) from the global resource manager singleton and applies the resolved value to this object. It zero-initializes a local 32-bit output variable nVal on the stack, then enters a scoped block (EH state 0) that constructs a CExoString key from a string literal, fetches the manager pointer via g_pSingleton->GetMgr(), and calls FindEntry(6, a1, sKey, &nVal)->Demand() to ensure the entry is loaded and populate nVal. After resetting the EH state to -1 and destroying sKey, it passes (nVal, a2) to this->Apply(nVal, a2). Modders tracing data-driven parameter lookups of type 6 can hook FindEntry or Apply to inspect or override the resolved integer parameter.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString(const char* sz);
    ~CExoString();
};

class CResNode {
public:
    void Demand();
};

class CResMgr {
public:
    CResNode* FindEntry(int32_t type, uint32_t id, const CExoString& sKey, int32_t* pOut);
};

class CSingleton {
public:
    CResMgr* m_pMgr;
    CResMgr* GetMgr() { return m_pMgr; }
};

extern CSingleton* g_pSingleton;

class CParamLoader {
public:
    void Apply(int32_t nVal, uint32_t a2);
    void LoadParam(uint32_t a1, uint32_t a2);
};

void CParamLoader::LoadParam(uint32_t a1, uint32_t a2) {
    int32_t nVal = 0;
    {
        CExoString sKey("a");
        CResMgr* pMgr = g_pSingleton->GetMgr();
        pMgr->FindEntry(6, a1, sKey, &nVal)->Demand();
    }
    Apply(nVal, a2);
}
