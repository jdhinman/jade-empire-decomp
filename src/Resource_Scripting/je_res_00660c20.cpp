// Function: je_res_00660c20
// Address:  0x00660c20 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:34:36.134Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660c20
/*
 * Notes:
 * Opens a resource of type 0x7db (2011, Aurora/Jade Empire structured data resource) on a resource wrapper handle. On entry, it checks whether this+0x20 is already non-zero and returns 1 immediately if already open. Otherwise, it heap-allocates a 0x1c-byte CResFile (guarded by SEH state 0) with the embedded 16-byte CResRef at this+0x04, resource type 0x7db, the global resource manager pointer, and two zero flags. It stores the resulting pointer at this+0x18; if allocation returns null, it returns 0. If the file object status field at +0x04 is -1, it invokes the non-virtual CResFile destructor, frees the memory, nulls this+0x18, and returns 0. On success, it sets this+0x20 to 1 and returns 1. Modders debugging custom 0x7db resource overrides can hook this method to trace open results.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CResRef {
    char m_szResRef[16];
};

class CResManager;
extern CResManager* g_pResManager;

class CResFile {
public:
    CResFile(CResRef* pResRef, int32_t nResType, CResManager* pMgr, int32_t nParam4, int32_t nParam5);
    ~CResFile();
    uint32_t m_nField00;
    int32_t m_nStatus04;
    uint32_t m_pad08[5];
};

class CRes2DAHandle {
public:
    uint32_t m_nField00;
    CResRef m_resRef04;
    uint32_t m_nField14;
    CResFile* m_pFile18;
    uint32_t m_nField1C;
    int32_t m_bOpened20;

    int32_t Open();
};

int32_t CRes2DAHandle::Open() {
    if (m_bOpened20 != 0) {
        return 1;
    }
    m_pFile18 = new CResFile(&m_resRef04, 0x7db, g_pResManager, 0, 0);
    if (!m_pFile18) {
        return 0;
    }
    if (m_pFile18->m_nStatus04 == -1) {
        delete m_pFile18;
        m_pFile18 = 0;
        return 0;
    }
    m_bOpened20 = 1;
    return 1;
}
