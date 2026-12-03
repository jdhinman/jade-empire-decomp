// Function: je_crt_004fa5b0
// Address:  0x004fa5b0 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:05:44.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fa5b0
/*
 * Notes:
 * Ensures a type-0xbc5 (3013, Aurora/Jade Empire resource) object is loaded and cached in the global resource manager (parallel to je_crt_004b4b90 and je_game_004b6890). It queries g_pResManager->GetResource(&m_resRef0C, 0xbc5) using the 16-byte CResRef at this+0x0c and stores the result at this+0x1c. On cache miss, it heap-allocates a 0x118-byte CResObj118 (guarded by SEH state 0), stores it at this+0x1c, writes the 4-byte resource signature into offset +0x8d via cdecl strncpy, and registers the instance via AddResource(&m_resRef0C, 0xbc5, m_pRes1C). Finally, it calls virtual method +0x04 (AddRef/Demand) on m_pRes1C.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" char* __cdecl strncpy(char* dst, const char* src, uint32_t n);

struct CResRef {
    uint32_t m_a[4];
};

class CResObj118 {
public:
    virtual void VFunc00();
    virtual void AddRef();

    CResObj118();
    uint8_t m_pad04[0x89];
    char m_szTag8D[4];
    uint8_t m_pad91[0x87];
};

class CResManager {
public:
    CResObj118* GetResource(CResRef* pResRef, int32_t nResType);
    void AddResource(CResRef* pResRef, int32_t nResType, CResObj118* pObj);
};

extern CResManager* g_pResManager;

class CResBC5Wrapper {
public:
    uint32_t m_pad00[3];
    CResRef m_resRef0C;
    CResObj118* m_pRes1C;

    void EnsureLoaded();
};

void CResBC5Wrapper::EnsureLoaded() {
    m_pRes1C = g_pResManager->GetResource(&m_resRef0C, 0xbc5);
    if (m_pRes1C == 0) {
        m_pRes1C = new CResObj118();
        strncpy(m_pRes1C->m_szTag8D, "BC5 ", 4);
        g_pResManager->AddResource(&m_resRef0C, 0xbc5, m_pRes1C);
    }
    m_pRes1C->AddRef();
}
