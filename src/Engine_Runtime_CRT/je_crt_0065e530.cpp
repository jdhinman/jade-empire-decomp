// Function: je_crt_0065e530
// Address:  0x0065e530 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:55:50.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e530
/*
 * Notes:
 * Unloads and deletes every secondary resource sub-table in `CResTableManager`'s `CExoArrayList<CResSubTable*>`, frees the array backing buffer, and then unloads and deletes the primary resource table. Called during resource manager teardown (0x00469fa0).
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CResTableManager`.
 *   - `+0x00`: `CResSubTable* m_pPrimaryTable` (virtual deleting destructor at vtable `+0x00`, `Unload()` at 0x00659990).
 *   - `+0x04`: `CExoArrayList<CResSubTable*> m_aExtraTables` (`m_nNum` at `+0x04`, `m_nArraySize` at `+0x08`, `m_pElements` at `+0x0c`).
 * 
 * Algorithm and side effects:
 * - Captures `nCount = m_aExtraTables.m_nNum` and iterates `i = 0..nCount - 1`, indexing with bounds-checked `CExoArrayList::operator[]` (asserting at `..\commoninclude\exobase.h` line 1835 / `0x72b` via 0x006531f0 if out of range). For each non-null `pTable`, calls `pTable->Unload()` and `delete pTable`.
 * - Resets `m_aExtraTables.m_nNum = 0` and invokes `m_aExtraTables.Free()`, which calls `free(m_pElements)` (0x006b423a) if non-null and zeroes `m_pElements`, `m_nArraySize`, and `m_nNum`.
 * - Calls `m_pPrimaryTable->Unload()`, deletes `m_pPrimaryTable` if non-null, sets `m_pPrimaryTable = 0`, and returns `1`.
 * 
 * Compiler codegen notes:
 * - Separating `m_aExtraTables.m_nNum = 0;` before `m_aExtraTables.Free()` places `xor edi, edi; mov [esi+0x4], edi` immediately before `mov eax, [esi+0xc]` and preserves the redundant zero store after `free`, matching all 58 instructions with zero local stack frame.
 */

extern "C" void free(void* p);

struct CExoAssertLogger {
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBaseApp {
    unsigned char m_pad00[0x8];
    CExoAssertLogger* m_pLogger;
};

extern CExoBaseApp* g_pExoBaseApp;

struct CResSubTable {
    virtual ~CResSubTable();
    void Unload();
};

template <typename T>
struct CExoArrayList {
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBaseApp->m_pLogger->AssertFail(1835, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Free() {
        if (m_pElements) {
            free(m_pElements);
            m_pElements = 0;
            m_nArraySize = 0;
        }
        m_nNum = 0;
    }
};

class CResTableManager {
public:
    CResSubTable* m_pPrimaryTable;
    CExoArrayList<CResSubTable*> m_aExtraTables;

    int UnloadAllTables();
};

int CResTableManager::UnloadAllTables() {
    int nCount = m_aExtraTables.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        CResSubTable* pTable = m_aExtraTables[i];
        if (pTable) {
            pTable->Unload();
            delete pTable;
        }
    }

    m_aExtraTables.m_nNum = 0;
    m_aExtraTables.Free();
    m_pPrimaryTable->Unload();
    if (m_pPrimaryTable) {
        delete m_pPrimaryTable;
    }
    m_pPrimaryTable = 0;
    return 1;
}
