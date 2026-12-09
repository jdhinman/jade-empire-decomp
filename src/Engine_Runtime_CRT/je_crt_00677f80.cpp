// Function: je_crt_00677f80
// Address:  0x00677f80 (716 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:34:30.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00677f80
/*
 * Notes:
 * CResourceManager::AddArchive (0x00677f80) loads and registers a resource archive (RIM/ERF/BIF entry) by filename into the manager's archive table (`m_aArchives` at +0x458), deduplicating already-loaded archives by case-insensitive filename and reusing null slots when available.
 * 
 * Parameters & Key Offsets:
 * - `this` (CResourceManager*): holds `CExoArrayList<CArchiveEntry*> m_aArchives` at +0x458 (`m_nCount` +0x00, `m_nAllocated` +0x04, `m_pElements` +0x08).
 * - `sFileName` (const CExoString&): 12-byte Jade Empire `CExoString` archive path; checked via `GetLength()` (0x006540a0) and normalized via `LowerCase()` (0x00654320).
 * - `ppOutEntry` (CArchiveEntry**): receives the existing or newly created `CArchiveEntry*`, or null on failure.
 * - `CArchiveEntry` (12 bytes): `CArchiveHeader* m_pHeader` (+0x00, dtor 0x0067dc20, holds `CExoString m_sFileName` at +0x10), `CArchiveIndex* m_pIndex` (+0x04, dtor 0x00679410), and `int32_t m_nRefCount` (+0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if `sFileName.GetLength()` is 0.
 * 2. Normalizes `sLower = sFileName.LowerCase()` (SEH state 0, destroyed via `~CExoString` 0x005a1a50 on all exit paths).
 * 3. Scans `m_aArchives[0..GetCount()-1]` (bounds-checked `operator[]` asserting at `exobase.h:0x72b`), storing each element into `*ppOutEntry`. Records the last null slot index in `nFreeSlot`; if an existing entry's `m_pHeader->m_sFileName == sLower` (0x00653860), increments `m_nRefCount` and returns 0.
 * 4. If `nFreeSlot != -1`: allocates `new CArchiveEntry()` (zero-initializing `+0x08`, `+0x04`, `+0x00`), calls `Load(sLower)` (0x00677c00), deletes and nulls `*ppOutEntry` returning 0 on failure; otherwise deletes any old entry at `m_aArchives[nFreeSlot]`, increments `m_nRefCount`, stores `*ppOutEntry` into `m_aArchives[nFreeSlot]`, and returns 1.
 * 5. Otherwise (`nFreeSlot == -1`): allocates and loads a new `CArchiveEntry`, increments `m_nRefCount`, appends it via `m_aArchives.Add(*ppOutEntry)` (0x00679620, taking `const T&`), calls `OnArchiveAdded()` (0x0066e720), and returns 1.
 * 
 * Compiler / Codegen Notes:
 * - Sharing a single `return 1;` after the `if (nFreeSlot != -1) { ... } else { ... }` block (rather than duplicating `return 1;` in each branch) produces the exact `mov eax, [ebx]; add [eax+0x8], 1` register coloring at the duplicate-entry refcount increment and exact shared return epilogue.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    ~CExoString();
    int32_t GetLength() const;
    CExoString LowerCase() const;
    int32_t operator==(const CExoString& sOther) const;
};

template <typename T>
class CExoArrayList {
public:
    int32_t m_nCount;
    int32_t m_nAllocated;
    T* m_pElements;

    int32_t GetCount() const { return m_nCount; }

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(
                0x72B,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0);
        }
        return m_pElements[nIndex];
    }

    void Add(const T& rItem);
};

class CArchiveHeader {
public:
    uint8_t m_pad00[0x10];
    CExoString m_sFileName;

    ~CArchiveHeader();
};

class CArchiveIndex {
public:
    uint8_t m_pad00[0x04];

    ~CArchiveIndex();
};

class CArchiveEntry {
public:
    CArchiveHeader* m_pHeader;
    CArchiveIndex* m_pIndex;
    int32_t m_nRefCount;

    CArchiveEntry() {
        m_nRefCount = 0;
        m_pIndex = 0;
        m_pHeader = 0;
    }

    ~CArchiveEntry() {
        if (m_pHeader) {
            delete m_pHeader;
        }
        if (m_pIndex) {
            delete m_pIndex;
        }
    }

    int32_t Load(const CExoString& sFileName);
};

class CResourceManager {
public:
    uint8_t m_pad00[0x458];
    CExoArrayList<CArchiveEntry*> m_aArchives;

    void OnArchiveAdded();
    int32_t AddArchive(const CExoString& sFileName, CArchiveEntry** ppOutEntry);
};

int32_t CResourceManager::AddArchive(const CExoString& sFileName, CArchiveEntry** ppOutEntry) {
    if (!sFileName.GetLength()) {
        return 0;
    }

    CExoString sLower = sFileName.LowerCase();
    int32_t nFreeSlot = -1;
    for (int32_t i = 0; i < m_aArchives.GetCount(); i++) {
        *ppOutEntry = m_aArchives[i];
        if (*ppOutEntry == 0) {
            nFreeSlot = i;
        } else if ((*ppOutEntry)->m_pHeader->m_sFileName == sLower) {
            (*ppOutEntry)->m_nRefCount++;
            return 0;
        }
    }

    if (nFreeSlot != -1) {
        *ppOutEntry = new CArchiveEntry();
        if (!*ppOutEntry) {
            *ppOutEntry = 0;
            return 0;
        }
        if (!(*ppOutEntry)->Load(sLower)) {
            delete *ppOutEntry;
            *ppOutEntry = 0;
            return 0;
        }
        delete m_aArchives[nFreeSlot];
        (*ppOutEntry)->m_nRefCount++;
        m_aArchives[nFreeSlot] = *ppOutEntry;
    } else {
        *ppOutEntry = new CArchiveEntry();
        if (!*ppOutEntry) {
            *ppOutEntry = 0;
            return 0;
        }
        if (!(*ppOutEntry)->Load(sLower)) {
            delete *ppOutEntry;
            *ppOutEntry = 0;
            return 0;
        }
        (*ppOutEntry)->m_nRefCount++;
        m_aArchives.Add(*ppOutEntry);
        OnArchiveAdded();
    }
    return 1;
}
