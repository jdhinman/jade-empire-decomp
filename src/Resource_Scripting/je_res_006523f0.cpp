// Function: je_res_006523f0
// Address:  0x006523f0 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:49:00.246Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006523f0
/*
 * Notes:
 * Subsystem: Aurora Engine GFF Resource Writer (`CResGFF::AddList`).
 * 
 * Role:
 * Adds a new empty `GFF_LIST` (field type `15`) field with the given label to an existing `CResStruct` inside a `CResGFF` document, allocates a 4-byte list header initialized to zero elements in the list-indices buffer, records its relative byte offset in the GFF field entry, and populates the caller's `CResList` handle with the parent struct index and new field index.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `ESI`, `CResGFF*`):
 *   - `+0x70`: `unsigned char* m_pListIndicesBase` — base pointer of the GFF list-indices section.
 *   - `+0x98`: `int m_bReadOnly` — if non-zero, triggers `PrepareForWrite()` (`0x6506b0`) before mutation.
 * - `CResList* pOutList` (`[esp+0x8]` saved in `EBP`): output list handle (`+0x00` = `m_nStructIndex`, `+0x04` = `m_nListIndex`), initialized to `(-1, -1)`.
 * - `CResStruct* pParentStruct` (`[esp+0xc]` saved in `EBX`): parent struct (`+0x00` = `m_nStructIndex`).
 * - `const char* szLabel` (`[esp+0x10]`): field label name.
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `pOutList == 0`.
 * 2. Resets `pOutList` to `(-1, -1)` and returns `0` if `pParentStruct == 0` or `szLabel == 0`.
 * 3. Calls `PrepareForWrite()` if `m_bReadOnly != 0`.
 * 4. Adds a type-15 (`GFF_LIST`) field via `AddField(pParentStruct, szLabel, 15)` (`0x651720`); returns `0` on failure.
 * 5. Allocates 4 bytes via `AddListIndices(pField->m_nDataOrOffset, 0, 4)` (`0x650d20`); returns `0` on failure.
 * 6. Stores the relative offset `(pListBlock - m_pListIndicesBase)` in `pField->m_nDataOrOffset`, writes `0` (empty list count) to `*pListBlock`, sets `pOutList->m_nStructIndex = pParentStruct->m_nStructIndex` and `pOutList->m_nListIndex = GetFieldIndex(pParentStruct, szLabel)` (`0x651610`), and returns `1`.
 * 
 * Edge Cases & Codegen:
 * - Guarantees `pOutList` is invalidated to `(-1, -1)` on all failure paths after the initial null check.
 * - MSVC 7.1 `/O2` emits an early inline `return 0` before saving `EBX/EDI` for `pOutList == 0` and shares a single failure epilogue at `0x652486` for all subsequent null checks.
 */

struct CResList {
    unsigned int m_nStructIndex;
    unsigned int m_nListIndex;
};

struct CResStruct {
    unsigned int m_nStructIndex;
};

struct CResGFFField {
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    unsigned int m_nDataOrOffset;
};

class CResGFF {
public:
    unsigned char m_pad00[0x70];
    unsigned char* m_pListIndicesBase;
    unsigned char m_pad74[0x24];
    int m_bReadOnly;

    void PrepareForWrite();
    CResGFFField* AddField(CResStruct* pStruct, const char* szLabel, unsigned int nType);
    unsigned int* AddListIndices(unsigned int nExistingOffset, unsigned int nCount, unsigned int nBytes);
    unsigned int GetFieldIndex(CResStruct* pStruct, const char* szLabel);

    int AddList(CResList* pOutList, CResStruct* pParentStruct, const char* szLabel);
};

int CResGFF::AddList(CResList* pOutList, CResStruct* pParentStruct, const char* szLabel) {
    if (pOutList == 0) {
        return 0;
    }

    pOutList->m_nStructIndex = 0xffffffff;
    pOutList->m_nListIndex = 0xffffffff;

    if (pParentStruct == 0 || szLabel == 0) {
        return 0;
    }

    if (this->m_bReadOnly != 0) {
        this->PrepareForWrite();
    }

    CResGFFField* pField = this->AddField(pParentStruct, szLabel, 15);
    if (pField == 0) {
        return 0;
    }

    unsigned int* pListBlock = this->AddListIndices(pField->m_nDataOrOffset, 0, 4);
    if (pListBlock == 0) {
        return 0;
    }

    pField->m_nDataOrOffset = (unsigned int)((unsigned char*)pListBlock - this->m_pListIndicesBase);
    *pListBlock = 0;

    pOutList->m_nStructIndex = pParentStruct->m_nStructIndex;
    pOutList->m_nListIndex = this->GetFieldIndex(pParentStruct, szLabel);
    return 1;
}
