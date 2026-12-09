// Function: je_crt_004b4c80
// Address:  0x004b4c80 (526 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:10:25.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b4c80
/*
 * Notes:
 * Subsystem & Role:
 * CStateController::ApplyPendingState (VA 0x004b4c80, 526 bytes, __thiscall, 0 stack args) commits staged state-array updates from a deferred pending record onto the selected entry's runtime sub-object and releases the pending record.
 * 
 * Struct Layouts & Key Offsets:
 * - CStateController (this in ECX):
 *   - +0x38 (int): m_nActiveEntryIndex, updated from m_pPendingData->m_nEntryIndex.
 *   - +0x1ac (CPendingStateData*): m_pPendingData, transient staged record; nulled and freed upon completion or validation failure.
 *   - +0x1c4 (CStateEntry*): m_pEntries, contiguous array of 0x1b4-byte (436-byte) entries indexed by m_nActiveEntryIndex.
 *   - +0x20c (int): m_nEntryCount, upper bound for entry index validation.
 * - CPendingStateData (0x1c bytes, destructor at 0x004af510):
 *   - +0x00 (CExoArrayList<uint32_t>, 12 bytes: m_nCount, m_nAllocated, m_pData): staged primary ID list.
 *   - +0x0c (CExoArrayList<uint32_t>, 12 bytes): staged secondary ID list.
 *   - +0x18 (int): m_nEntryIndex, target entry slot.
 * - CStateEntry (0x1b4 bytes): +0x30 (CEntrySubObject*) runtime target sub-object.
 * - CEntrySubObject: +0x64 (CSimpleArray, 8 bytes: uint32_t* m_pData, int m_nCount) primary list; +0x6c (CSimpleArray) secondary list.
 * 
 * Algorithm & Side Effects:
 * 1. Returns 0 immediately if m_pPendingData is null.
 * 2. Stores m_pPendingData->m_nEntryIndex into m_nActiveEntryIndex (+0x38) and looks up the entry via bounds-checked GetEntry (0 <= index < m_nEntryCount).
 * 3. If the entry or its +0x30 sub-object pointer is null, destroys and deletes m_pPendingData, clears +0x1ac to null, and returns 0.
 * 4. Resizes m_aPrimaryIds (+0x64) to 0, freeing any existing buffer, then appends every element from m_pPendingData->m_aPrimaryIds using bounds-asserted operator[] (exobase.h line 0x72b via g_pExoBase->m_pDebug) and CSimpleArray::Add (which calls SetSize at 0x005a1c70).
 * 5. Repeats the clear-and-copy for m_aSecondaryIds (+0x6c) from m_pPendingData->m_aSecondaryIds.
 * 6. Destroys and deletes m_pPendingData (checking non-null after reloading from +0x1ac), clears +0x1ac, and returns 1.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (/O2 /Ob2 /G7). The 436-byte entry stride compiles to a shift-add-sub sequence (109 * 4).
 * - Passing a const reference into CSimpleArray::Add causes the element address (lea ebp, [edx+edi*4]) to be computed before SetSize(m_nCount+1) and dereferenced after it returns.
 * - Resizing to 0 inlines the ternary copy-count calculation into branchless setg/sub/and instructions and emits the dead copy loop guard followed by conditional operator delete[].
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pData;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

struct CSimpleArray {
    uint32_t* m_pData;
    int m_nCount;

    void SetSize(int nNewSize);

    __forceinline void ResizeInline(int nNewSize) {
        uint32_t* pOldData = m_pData;
        int nCopyCount = (nNewSize < m_nCount) ? nNewSize : m_nCount;
        m_nCount = nNewSize;
        if (nNewSize != 0) {
            m_pData = new uint32_t[nNewSize];
        } else {
            m_pData = 0;
        }
        for (int i = 0; i < nCopyCount; i++) {
            m_pData[i] = pOldData[i];
        }
        if (pOldData != 0) {
            delete[] pOldData;
        }
    }

    void Add(const uint32_t& val) {
        SetSize(m_nCount + 1);
        m_pData[m_nCount - 1] = val;
    }
};

struct CPendingStateData {
    CExoArrayList<uint32_t> m_aPrimaryIds;
    CExoArrayList<uint32_t> m_aSecondaryIds;
    int m_nEntryIndex;

    ~CPendingStateData();
};

struct CEntrySubObject {
    unsigned char m_pad00[0x64];
    CSimpleArray m_aPrimaryIds;
    CSimpleArray m_aSecondaryIds;
};

struct CStateEntry {
    unsigned char m_pad00[0x30];
    CEntrySubObject* m_pSubObj;
    unsigned char m_pad34[0x180];
};

struct CStateController {
    unsigned char m_pad00[0x38];
    int m_nActiveEntryIndex;
    unsigned char m_pad3C[0x170];
    CPendingStateData* m_pPendingData;
    unsigned char m_pad1B0[0x14];
    CStateEntry* m_pEntries;
    unsigned char m_pad1C8[0x44];
    int m_nEntryCount;

    CStateEntry* GetEntry(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nEntryCount) {
            return 0;
        }
        return &m_pEntries[nIndex];
    }

    int ApplyPendingState();
};

int CStateController::ApplyPendingState() {
    if (m_pPendingData == 0) {
        return 0;
    }

    m_nActiveEntryIndex = m_pPendingData->m_nEntryIndex;
    CStateEntry* pEntry = GetEntry(m_nActiveEntryIndex);
    if (pEntry == 0 || pEntry->m_pSubObj == 0) {
        delete m_pPendingData;
        m_pPendingData = 0;
        return 0;
    }

    pEntry->m_pSubObj->m_aPrimaryIds.ResizeInline(0);
    for (int i = 0; i < m_pPendingData->m_aPrimaryIds.m_nCount; i++) {
        pEntry->m_pSubObj->m_aPrimaryIds.Add(m_pPendingData->m_aPrimaryIds[i]);
    }

    pEntry->m_pSubObj->m_aSecondaryIds.ResizeInline(0);
    for (int i = 0; i < m_pPendingData->m_aSecondaryIds.m_nCount; i++) {
        pEntry->m_pSubObj->m_aSecondaryIds.Add(m_pPendingData->m_aSecondaryIds[i]);
    }

    delete m_pPendingData;
    m_pPendingData = 0;
    return 1;
}
