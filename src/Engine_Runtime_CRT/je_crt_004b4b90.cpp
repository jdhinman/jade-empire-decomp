// Function: je_crt_004b4b90
// Address:  0x004b4b90 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:04:15.297Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b4b90
/*
 * Notes:
 * Ensures a type-0x7dc (2012, Aurora/Jade Empire resource) object is loaded and cached in the global resource manager. It queries g_pResManager->GetResource(&m_resRef0C, 0x7dc) using the 16-byte CResRef at this+0x0c and stores the result at this+0x1c. If not yet cached (null), it heap-allocates a 0x150-byte CResObj150 (guarded by SEH state 0), stores the pointer at this+0x1c, writes a 4-byte format signature into offset +0x8d via cdecl strncpy, and registers the new object in g_pResManager via AddResource(&m_resRef0C, 0x7dc, m_pRes1C). Finally, whether freshly allocated or retrieved from cache, it invokes virtual method +0x04 (AddRef/Demand) on m_pRes1C.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

extern "C" char* __cdecl strncpy(char* dst, const char* src, uint32_t n);

struct CResRef {
    uint32_t m_a[4];
};

class CResObj150 {
public:
    virtual void VFunc00();
    virtual void AddRef();

    CResObj150();
    uint8_t m_pad04[0x89];
    char m_szTag8D[4];
    uint8_t m_pad91[0xbf];
};

class CResManager {
public:
    CResObj150* GetResource(CResRef* pResRef, int32_t nResType);
    void AddResource(CResRef* pResRef, int32_t nResType, CResObj150* pObj);
};

extern CResManager* g_pResManager;

class CResWrapper {
public:
    uint32_t m_pad00[3];
    CResRef m_resRef0C;
    CResObj150* m_pRes1C;

    void EnsureLoaded();
};

void CResWrapper::EnsureLoaded() {
    m_pRes1C = g_pResManager->GetResource(&m_resRef0C, 0x7dc);
    if (m_pRes1C == 0) {
        m_pRes1C = new CResObj150();
        strncpy(m_pRes1C->m_szTag8D, "DLG ", 4);
        g_pResManager->AddResource(&m_resRef0C, 0x7dc, m_pRes1C);
    }
    m_pRes1C->AddRef();
}
