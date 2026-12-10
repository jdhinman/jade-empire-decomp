// Function: je_res_00655a10
// Address:  0x00655a10 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:14:25.351Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655a10
/*
 * Notes:
 * Subsystem: Aurora Resource Manager (`CExoResMan::SetResObject`, Resource_Scripting.cpp / `exoresman.cpp`).
 * Role: Binds a caller-provided `CRes*` instance to its resource-table entry (`CResEntry*`) looked up by `(pResRef, nResType)`, linking the bidirectional pointers, marking the `CRes` as owned (`+0x1c = 1`), and propagating the table entry's `m_nResId`, or asserting if a `CRes` is already attached.
 * 
 * Parameters & Key Struct Offsets (`CExoResMan*` in `ecx`, `ret 0xc`):
 * - `pResRef` (`const void*`, `[esp+0x4]`): resource reference key forwarded to `FindEntry` (`0x655910`).
 * - `nResType` (`unsigned short`, `[esp+0x8]`): numeric Aurora resource type ID.
 * - `pRes` (`CRes*`, `[esp+0xc]`): newly allocated resource wrapper to attach (`+0x08` = `m_nResId`, `+0x14` = `m_pEntry`, `+0x1c` = `m_bOwned`).
 * - `CResEntry`: `+0x10` = `CRes* m_pRes`, `+0x14` = `int m_nResId`.
 * 
 * Algorithm & Edge Cases:
 * Returns immediately if `pRes == 0`. Looks up `pEntry` via `FindEntry(pResRef, nResType, &pRes, &pEntry)` (`0x655910`). When found, verifies `pEntry->m_pRes == 0`; if empty, attaches `pEntry->m_pRes = pRes`, `pRes->m_pEntry = pEntry`, sets `pEntry->m_pRes->m_bOwned = 1`, and copies `pEntry->m_nResId` into `pEntry->m_pRes->m_nResId`. If `pEntry->m_pRes` is already non-null, fires the `exoresman.cpp` line `0xd37` (`3383`) double-allocation assertion via `0x5a3290`. Modders injecting custom resource wrappers must call `ReleaseResObject` before re-binding an existing resource key.
 */

struct CAssertHandler {
    void AssertFail(int nLine, const char* sFile, const char* sMsg);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;

    CAssertHandler* GetAssert() { return m_pAssert; }
};

extern CExoApp* g_pApp;

struct CExoKeyTable;
struct CKeyTableEntry;

struct CRes {
    unsigned char m_pad00[0x8];
    int m_nResId;                     // +0x08
    unsigned char m_pad0c[0x8];
    CKeyTableEntry* m_pKeyEntry;      // +0x14
    unsigned char m_pad18[0x4];
    int m_bOwned;                     // +0x1c
};

struct CKeyTableEntry {
    unsigned char m_pad00[0x10];
    CRes* m_pRes;                     // +0x10
    int m_nResId;                     // +0x14

    void BindRes(CRes* pRes) {
        m_pRes = pRes;
        pRes->m_pKeyEntry = this;
        m_pRes->m_bOwned = 1;
        m_pRes->m_nResId = m_nResId;
    }
};

class CExoResMan {
public:
    int GetKeyEntry(const void* pResRef, unsigned short nResType, CExoKeyTable** ppKeyTable, CKeyTableEntry** ppOutEntry);
    void SetResObject(const void* pResRef, unsigned short nResType, CRes* pRes);
};

void CExoResMan::SetResObject(const void* pResRef, unsigned short nResType, CRes* pRes) {
    CExoKeyTable* pKeyTable;
    CKeyTableEntry* pEntry = 0;
    if (pRes == 0) {
        return;
    }
    if (GetKeyEntry(pResRef, nResType, &pKeyTable, &pEntry)) {
        if (pEntry->m_pRes == 0) {
            pEntry->BindRes(pRes);
        } else {
            g_pApp->GetAssert()->AssertFail(
                0xd37,
                ".\\exoresman.cpp",
                "CRes Object already allocated! CExoResMan::SetResObject called twice without a call to CExoResMan::ReleaseResObject.");
        }
    }
}
