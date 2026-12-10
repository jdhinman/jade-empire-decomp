// Function: je_crt_00678620
// Address:  0x00678620 (756 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:40:56.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00678620
/*
 * Notes:
 * Role & Subsystem:
 * CWaveCacheManager::AcquireWaveEntry is an audio/resource cache manager method (Engine_Runtime_CRT.cpp) that looks up a cached wave resource by case-normalized filename, increments its reference count on a cache hit, or allocates, loads, and inserts a new CWaveCacheEntry into either an empty/expired slot or the end of the cache array.
 * 
 * Parameters & Key Struct Layout:
 * - __thiscall with `this` (CWaveCacheManager*) in ECX, `CExoString& sName` (+0x08), and `CWaveCacheEntry** ppOutEntry` (+0x0c).
 * - CWaveCacheManager stores `CExoArrayList<CWaveCacheEntry*> m_aEntries` at +0x44c (`m_nNum` +0x00, `m_nAllocated` +0x04, `m_pElements` +0x08), with bounds-checked `operator[]` asserting line 0x72b in `c:\backup\bioware\jadepc\commoninclude\exobase.h` via `g_pExoBase->m_pAssertHandler` (+0x08).
 * - CWaveCacheEntry (size 0x18): `CWaveFile* m_pWaveFile` (+0x00, containing `CExoString m_sName` at +0x10), `CWaveData* m_pWaveData` (+0x04), `int32_t m_nRefCount` (+0x08), 4-byte alignment pad (+0x0c), and `uint64_t m_nLastUsedTime` (+0x10).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a local CExoString `sUpperName` (SEH state 0). If `sName.GetLength() == 0`, destroys `sUpperName` and returns immediately.
 * 2. Converts `sName` via `sName.AsUpperCase()` into a temporary CExoString (SEH state 1), assigns to `sUpperName`, and destroys the temporary.
 * 3. Scans `m_aEntries[0..m_nNum-1]` tracking `nFreeSlot = -1`. For each non-null entry, assigns `*ppOutEntry = m_aEntries[i]`: if `(*ppOutEntry)->m_pWaveFile->m_sName == sUpperName`, increments `m_nRefCount` and returns. Otherwise caches `pEntry = *ppOutEntry`; if `pEntry->m_nRefCount == 0` and `g_pExoBase->m_pTimer->GetTime() - pEntry->m_nLastUsedTime >= 10000` (10-second expiry), marks `nFreeSlot = i`. Null slots also set `nFreeSlot = i`.
 * 4. If `nFreeSlot != -1`, allocates and loads a new `CWaveCacheEntry`; on failure deletes it, clears `*ppOutEntry = NULL`, and returns. On success deletes any expired entry in `m_aEntries[nFreeSlot]`, increments `m_nRefCount`, and stores `*ppOutEntry` at `m_aEntries[nFreeSlot]`.
 * 5. If `nFreeSlot == -1`, performs the same allocation/load/failure cleanup path and appends `*ppOutEntry` via `m_aEntries.Add(*ppOutEntry)`.
 * 
 * Compiler Codegen:
 * - Caching `CWaveCacheEntry* pEntry = *ppOutEntry` before the refcount/timestamp check pins `pEntry` in EDI across `GetTime()`, forcing `&m_aEntries` into EBP, spilling `nFreeSlot` into the dead `sName` stack slot (`[esp+0x40]`), and allowing MSVC 7.1 to tail-merge the two `Load()` failure cleanup blocks (`jmp 0x6788a0`).
 */

struct CExoTimer {
    uint64_t GetTime();
};

struct CExoAssertHandler {
    void ReportAssertion(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x04];
    CExoTimer* m_pTimer;                 // +0x04
    CExoAssertHandler* m_pAssertHandler; // +0x08
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nStringLength;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
    int32_t operator==(const CExoString& sOther);
    int32_t GetLength();
    CExoString AsUpperCase();
};

struct CWaveFile {
    unsigned char m_pad00[0x10];
    CExoString m_sName; // +0x10

    ~CWaveFile();
};

struct CWaveData {
    unsigned char m_data[0x10];
    ~CWaveData();
};

struct CWaveCacheEntry {
    CWaveFile* m_pWaveFile;   // +0x00
    CWaveData* m_pWaveData;   // +0x04
    int32_t m_nRefCount;      // +0x08
    uint32_t m_nPad0C;        // +0x0c
    uint64_t m_nLastUsedTime; // +0x10 (size = 0x18)

    CWaveCacheEntry() {
        m_nRefCount = 0;
        m_pWaveData = 0;
        m_pWaveFile = 0;
    }

    ~CWaveCacheEntry() {
        if (m_pWaveFile != 0) {
            delete m_pWaveFile;
        }
        if (m_pWaveData != 0) {
            delete m_pWaveData;
        }
    }

    int32_t Load(CExoString& sName);
};

template <typename T>
struct CExoArrayList {
    int32_t m_nNum;       // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pElements;       // +0x08

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pAssertHandler->ReportAssertion(
                0x72b,
                "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h",
                0
            );
        }
        return m_pElements[nIndex];
    }

    void Add(T& elem);
};

struct CWaveCacheManager {
    unsigned char m_pad00[0x44c];
    CExoArrayList<CWaveCacheEntry*> m_aEntries; // +0x44c

    void AcquireWaveEntry(CExoString& sName, CWaveCacheEntry** ppOutEntry);
};

void CWaveCacheManager::AcquireWaveEntry(CExoString& sName, CWaveCacheEntry** ppOutEntry) {
    CExoString sUpperName;
    if (!sName.GetLength()) {
        return;
    }

    sUpperName = sName.AsUpperCase();

    int32_t nFreeSlot = -1;
    for (int32_t i = 0; i < m_aEntries.m_nNum; i++) {
        if (m_aEntries[i] != 0) {
            *ppOutEntry = m_aEntries[i];
            if ((*ppOutEntry)->m_pWaveFile->m_sName == sUpperName) {
                (*ppOutEntry)->m_nRefCount++;
                return;
            }
            CWaveCacheEntry* pEntry = *ppOutEntry;
            if (pEntry->m_nRefCount == 0 &&
                (g_pExoBase->m_pTimer->GetTime() - pEntry->m_nLastUsedTime) >= 10000) {
                nFreeSlot = i;
            }
        } else {
            nFreeSlot = i;
        }
    }

    if (nFreeSlot != -1) {
        *ppOutEntry = new CWaveCacheEntry();
        if (*ppOutEntry == 0) {
            *ppOutEntry = 0;
            return;
        }
        if (!(*ppOutEntry)->Load(sUpperName)) {
            delete *ppOutEntry;
            *ppOutEntry = 0;
            return;
        }
        delete m_aEntries[nFreeSlot];
        (*ppOutEntry)->m_nRefCount++;
        m_aEntries[nFreeSlot] = *ppOutEntry;
    } else {
        *ppOutEntry = new CWaveCacheEntry();
        if (*ppOutEntry == 0) {
            *ppOutEntry = 0;
            return;
        }
        if (!(*ppOutEntry)->Load(sUpperName)) {
            delete *ppOutEntry;
            *ppOutEntry = 0;
            return;
        }
        (*ppOutEntry)->m_nRefCount++;
        m_aEntries.Add(*ppOutEntry);
    }
}
