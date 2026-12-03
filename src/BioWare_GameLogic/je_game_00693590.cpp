// Function: je_game_00693590
// Address:  0x00693590 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:17:53.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693590
/*
 * Notes:
 * This loader method fetches and parses a type-10 (0xa, TXT/INI/text-like) resource by name from the global Aurora resource manager g_pResMan. It allocates a 0x28-byte CRes object, registers it with g_pResMan->SetResObject(CResRef(szResName), 10, pRes), and synchronously demands its payload via virtual slot +0x04. If the demand fails, it logs an assertion at line 0xc2, calls virtual slot +0x18 (Release/CancelRequest), releases it from g_pResMan, and deletes the CRes if g_pResMan->Release returns 0. On success, it retrieves the payload size and buffer pointer via GetSize() and GetData(), forwards them to ParseData(nSize, pData), and performs the same release-and-delete cleanup.
 */

typedef int int32_t;

struct CAssertLog {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertMgr {
    char m_pad0[8];
    CAssertLog* m_pLog08;
};

extern CAssertMgr* g_pAssert;

struct CResRef {
    int32_t m_nData[4];

    CResRef(const char* szName);
};

struct CRes {
    char m_pad4[0x24];

    CRes();
    virtual ~CRes();
    virtual int32_t V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();

    int32_t GetSize();
    void* GetData();
};

struct CResMan {
    void SetResObject(const CResRef& resRef, int32_t nType, CRes* pRes);
    int32_t Release(CRes* pRes);
};

extern CResMan* g_pResMan;

struct CLoader {
    void ParseData(int32_t nSize, void* pData);
    void LoadResource(const char* szResName);
};

void CLoader::LoadResource(const char* szResName) {
    CRes* pRes = new CRes();
    g_pResMan->SetResObject(CResRef(szResName), 10, pRes);
    if (!pRes->V04()) {
        g_pAssert->m_pLog08->AssertFail(0xc2, "loader.cpp", "Demand failed");
        pRes->V18();
        if (!g_pResMan->Release(pRes)) {
            delete pRes;
        }
        return;
    }
    int32_t nSize = pRes->GetSize();
    void* pData = pRes->GetData();
    ParseData(nSize, pData);
    pRes->V18();
    if (!g_pResMan->Release(pRes)) {
        delete pRes;
    }
}
