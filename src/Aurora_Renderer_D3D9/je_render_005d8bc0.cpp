// Function: je_render_005d8bc0
// Address:  0x005d8bc0 (272 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:18:46.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8bc0
/*
 * Notes:
 * Deduplicating cache lookup/creation routine for 0x124-byte renderer material/shader state descriptors. If the sorted pointer array at +0x8 (m_pData at +0x8, m_nCount at +0xc) is non-empty, it performs a search via je_render_005d8390(pSrc, &bFound). On a cache hit, it increments the reference count at descriptor+0x5c and returns the existing instance. On a cache miss, it allocates 0x124 bytes via operator new (je_crt_006b27aa), constructs it with je_res_005f5210, shallow-copies all 73 dwords (0x49 dwords via rep movsd) from pSrc, inserts the pointer at the sorted index into m_arr08 via je_render_00617d90, registers it via je_render_005d8b00, appends it to the secondary array at +0x20 (growing with initial capacity 8 or doubling via je_render_0059a2d0), increments the refcount at +0x5c, and calls je_render_005f4d30 to finalize GPU/render state. Modders inspecting renderer material deduplication should note that refcounts live at +0x5c and cached entries are shared across all matching descriptors.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

struct CMaterial {
    char m_pad0[0x5c];
    int32_t m_nRefCount;
    char m_pad60[0x124 - 0x60];

    CMaterial();
    void Init();
};

struct CMatArray {
    CMaterial** m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Insert(void* const& pMat, int32_t nIdx);
    void Allocate(int32_t nSize);

    void Add(CMaterial* pMat) {
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc != 0 ? m_nAlloc * 2 : 8);
        }
        m_pData[m_nCount] = pMat;
        m_nCount++;
    }
};

struct CMaterialMgr {
    char m_pad0[0x8];
    CMatArray m_arr08;
    char m_pad14[0xc];
    CMatArray m_arr20;

    int32_t FindIndex(const CMaterial* pSrc, bool* pbFound);
    void Register(CMaterial* pMat);
    CMaterial* GetOrCreate(const CMaterial* pSrc);
};

CMaterial* CMaterialMgr::GetOrCreate(const CMaterial* pSrc) {
    int32_t nIdx = 0;
    bool bFound = false;
    if (m_arr08.m_nCount > 0) {
        nIdx = FindIndex(pSrc, &bFound);
        if (bFound) {
            m_arr08.m_pData[nIdx]->m_nRefCount++;
            return m_arr08.m_pData[nIdx];
        }
    }
    CMaterial* pNew = new CMaterial();
    *pNew = *pSrc;
    m_arr08.Insert(pNew, nIdx);
    Register(pNew);
    m_arr20.Add(pNew);
    pNew->m_nRefCount++;
    pNew->Init();
    return pNew;
}
