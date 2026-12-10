// Function: je_res_00661d90
// Address:  0x00661d90 (627 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:37:39.017Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00661d90
/*
 * Notes:
 * CExoKeyTable::AddDirectoryContents(int32_t bFlag) (.\exoresfile.cpp, Resource_Scripting.cpp, 627 B, 183 instructions) enumerates all files in a loose override/data directory and populates the key table's hash bucket array with resource keys.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CExoKeyTable*`): `m_nTableSize` (`uint32_t`) at +0x18, `m_pKeyTable` (`void*`) at +0x1c, `m_sDirectory` (`CExoString`, 12 B) at +0x2c, and `m_nTableId` (`uint32_t`) at +0x44.
 * - `bFlag` (`int32_t`): flag forwarded to `CExoKeyTable::AddKey` when inserting each discovered resource entry.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs local `CExoString sFilename`, `CExoArrayList<CExoString> aFileList`, and `CResRef rResRef`, then queries `g_pExoBase->GetDirectoryList(&aFileList, &m_sDirectory, 0xffff, 0, 0)` for all files in `m_sDirectory`.
 * 2. Asserts via `g_pExoBase->m_pDebug->Assert(0xf2, ".\\exoresfile.cpp", "CExoKeyTable::AddDirectoryContents: Table already allocated!!")` if `m_pKeyTable != NULL`.
 * 3. Computes hash table capacity `m_nTableSize`: `(int32_t)(nCount * 1.1f)` when `nCount > 256`, otherwise `(int32_t)(nCount * 1.5f)`. If `m_nTableSize` is non-zero and even (`m_nTableSize == (m_nTableSize / 2) * 2`), increments it by 1 to make it odd.
 * 4. Calls `AllocateKeys(m_nTableSize)` and returns `0` (destroying `aFileList` and `sFilename`) if allocation fails.
 * 5. Iterates `i = 0..nCount-1`, bounds-checked via `CExoArrayList::operator[]` (line `0x72b` in `..\commoninclude\exobase.h`), resolves resource type via `g_pExoResMan->GetTypeFromFileName(&sFilename)`, skips invalid type `0xffff`, extracts `rResRef` via `GetResRefFromFileName`, skips empty resrefs (`rResRef != ""`), computes packed resource ID `nResId = (m_nTableId | 0xfffffc00) << 20`, and inserts via `AddKey(&rResRef, nResType, nResId, bFlag)`. Returns `1`.
 * 
 * Compiler Codegen Notes:
 * - 2-state MSVC 7.1 C++ EH frame with `/GS` security cookie (triggered by `char m_resRef[16]` inside `CResRef`) and `/G7` P4 tuning (`add reg, 1`, `lea ebx, [ebx+0]`).
 * - `~CExoArrayList<CExoString>()` emits inline `delete[] m_pData` (`__ehvec_dtor` + `operator delete(p-4)`) on both return paths.
 * - Storing `nResId` in a local `uint32_t` before calling `AddKey` matches the exact scratch register phase (`eax`/`ecx`) across `L142..L169`.
 */

struct CExoDebug {
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CExoString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

struct CResRef {
    char m_resRef[16];

    CResRef();
    int32_t operator!=(const char* szStr) const;
};

struct CExoBase;
extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int32_t m_nCount;     // +0x00
    int32_t m_nAllocated; // +0x04
    T* m_pData;           // +0x08

    inline CExoArrayList() : m_nCount(0), m_nAllocated(0), m_pData(0) {}
    inline ~CExoArrayList() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }

    inline T& operator[](int32_t nIndex);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoDebug* m_pDebug; // +0x08

    void GetDirectoryList(CExoArrayList<CExoString>* pList, CExoString* pDir, uint16_t nResType, int32_t bFlag1, int32_t bFlag2);
};

template <typename T>
inline T& CExoArrayList<T>::operator[](int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pDebug->Assert(0x72b, "..\\commoninclude\\exobase.h", 0);
    }
    return m_pData[nIndex];
}

struct CExoResMan {
    uint16_t GetTypeFromFileName(CExoString* pFilename);
    void GetResRefFromFileName(CResRef* pResRef, CExoString* pFilename);
};

extern CExoResMan* g_pExoResMan;

struct CExoKeyTable {
    uint32_t m_pad00[6];
    uint32_t m_nTableSize;    // +0x18
    void* m_pKeyTable;        // +0x1c
    uint32_t m_pad20[3];
    CExoString m_sDirectory;  // +0x2c
    uint32_t m_pad38[3];
    uint32_t m_nTableId;      // +0x44

    void* AllocateKeys(uint32_t nSize);
    void AddKey(const CResRef* pResRef, uint16_t nType, uint32_t nResId, int32_t bFlag);

    int32_t AddDirectoryContents(int32_t bFlag);
};

int32_t CExoKeyTable::AddDirectoryContents(int32_t bFlag) {
    CExoString sFilename;
    CExoArrayList<CExoString> aFileList;
    CResRef rResRef;

    g_pExoBase->GetDirectoryList(&aFileList, &m_sDirectory, 0xffff, 0, 0);
    int32_t nCount = aFileList.m_nCount;

    if (m_pKeyTable != 0) {
        g_pExoBase->m_pDebug->Assert(0xf2, ".\\exoresfile.cpp", "CExoKeyTable::AddDirectoryContents: Table already allocated!!");
    }

    if (nCount > 0x100) {
        m_nTableSize = (int32_t)(nCount * 1.1f);
    } else {
        m_nTableSize = (int32_t)(nCount * 1.5f);
    }

    if (m_nTableSize != 0 && m_nTableSize == (m_nTableSize / 2) * 2) {
        m_nTableSize++;
    }

    m_pKeyTable = AllocateKeys(m_nTableSize);
    if (m_pKeyTable == 0) {
        return 0;
    }

    for (int32_t i = 0; i < nCount; i++) {
        sFilename = aFileList[i];
        uint16_t nResType = g_pExoResMan->GetTypeFromFileName(&sFilename);
        if (nResType != 0xffff) {
            g_pExoResMan->GetResRefFromFileName(&rResRef, &sFilename);
            if (rResRef != "") {
                uint32_t nResId = (m_nTableId | 0xfffffc00) << 20;
                AddKey(&rResRef, nResType, nResId, bFlag);
            }
        }
    }

    return 1;
}
