// Function: je_crt_0065e070
// Address:  0x0065e070 (217 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T07:34:55.394Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e070
/*
 * Notes:
 * C2DATableMgr::~C2DATableMgr (0x0065e070, 217 bytes) tears down a 2DA table manager object containing an owning polymorphic pointer at offset +0x00 (m_pOwner) and an embedded pointer-array container at offset +0x04 (m_nNum at +0x04, m_nAlloc at +0x08, m_ppData at +0x0c). The destructor snapshots m_nNum into a loop bound and iterates from 0 to nCount - 1, deleting each non-null polymorphic entry through its virtual scalar deleting destructor and writing nullptr back through the bounds-checked operator[] (which asserts idx >= 0 && idx < m_nNum at line 0x72b via the global debug assertion handler). It then calls Clear() to free m_ppData and zero m_ppData, m_nAlloc, and m_nNum, deletes and nulls m_pOwner, and finally runs the embedded array destructor which re-checks m_ppData before calling extern C free without resetting the EH state because C free is non-throwing. Modders extending or replacing cached 2DA table managers must ensure every pointer stored in m_arrTables has a compatible virtual destructor and is heap-allocated with the matching C++ operator new.
 */

typedef int int32_t;

extern "C" void free(void* p);

struct CAssertHandler {
    void AssertFail(int32_t nLine, const char* szFile, int32_t nFlag);
};

struct CDebugRoot {
    int32_t m_nPad00;
    int32_t m_nPad04;
    CAssertHandler* m_pAssert;
};

extern CDebugRoot* g_pDebugRoot;

struct C2DAEntry {
    virtual ~C2DAEntry();
};

struct C2DAArray {
    int32_t m_nNum;
    int32_t m_nAlloc;
    C2DAEntry** m_ppData;

    ~C2DAArray() {
        if (m_ppData != 0) {
            free(m_ppData);
        }
    }

    C2DAEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pDebugRoot->m_pAssert->AssertFail(0x72b, "ExoArrayList.h", 0);
        }
        return m_ppData[nIndex];
    }

    void Clear() {
        if (m_ppData != 0) {
            free(m_ppData);
        }
        m_ppData = 0;
        m_nAlloc = 0;
        m_nNum = 0;
    }
};

struct C2DAOwner {
    virtual ~C2DAOwner();
};

struct C2DATableMgr {
    C2DAOwner* m_pOwner;
    C2DAArray m_arrTables;

    ~C2DATableMgr();
};

C2DATableMgr::~C2DATableMgr() {
    int32_t nCount = m_arrTables.m_nNum;
    for (int32_t i = 0; i < nCount; ++i) {
        delete m_arrTables[i];
        m_arrTables[i] = 0;
    }
    m_arrTables.Clear();
    delete m_pOwner;
    m_pOwner = 0;
}
