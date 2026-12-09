// Function: je_res_00651140
// Address:  0x00651140 (222 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:57:32.716Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651140
/*
 * Notes:
 * Appends a newly allocated GFF structure of type `nStructType` to an existing GFF list field (`CResGFF::AddStructToList`), expanding the list-indices buffer and returning `1` on success or `0` on failure.
 * 
 * Subsystem & Key Offsets:
 * - Part of the BioWare Aurora GFF writer (`Resource_Scripting.cpp`), `__thiscall int CResGFF::AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nStructType)` (`ret 0xc`).
 * - `CResGFF` holds `uint8_t* m_pListIndices` at `+0x70` and `int m_bLoadedFromFile` at `+0x98`.
 * - `CResList` extends `CResStruct` (`m_nId` at `+0x0`) with `uint32_t m_nFieldIndex` at `+0x4`; `CResGFFField` holds `m_nType` at `+0x0` (`15` / `0xf` = `GFF_LIST`) and `m_nDataOrDataOffset` at `+0x8`.
 * - Calls `InitializeForWriting` (`0x006506b0`), `GetField` (`0x006505a0`), `GetListIndicesData` (`0x00650670`), `ReallocListIndices` (`0x00650d20`), and `AddStruct` (`0x00650960`).
 * 
 * Algorithm & Invariants:
 * 1. Returns `0` if `pStruct` is null; initializes `pStruct->m_nId = 0xffffffff` and returns `0` if `pList` is null.
 * 2. Switches the GFF resource into writable mode via `InitializeForWriting()` if `m_bLoadedFromFile != 0`.
 * 3. Resolves the list's `CResGFFField`, confirms `m_nType == 15`, fetches the current list buffer (`[count, idx_0, ...]`) and available capacity `nMaxSize`, and validates `nMaxSize >= 4` and `nMaxSize >= nCount * 4 + 4`.
 * 4. Reallocates the list-indices block from `nCount * 4 + 4` to `nCount * 4 + 8` bytes, updates `pField->m_nDataOrDataOffset = (uint8_t*)pNewListData - m_pListIndices`, creates the new struct via `AddStruct(nStructType)`, and stores `pNewListData[0] = nCount + 1` and `pNewListData[nCount + 1] = pStruct->m_nId`.
 * 
 * Compiler Codegen Notes:
 * - Writing `pNewListData[0] = nCount + 1` through a `uint32_t*` before reading `pStruct->m_nId` forces MSVC 7.1 to reload `pStruct->m_nId` due to potential pointer aliasing, matching all 88 instructions and dead parameter slot reuse (`nMaxSize` at `[esp+0x14]`) exactly.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nId;
};

struct CResList : public CResStruct {
    uint32_t m_nFieldIndex;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct CResGFF {
    uint8_t m_pad00[0x70];
    uint8_t* m_pListIndices;
    uint8_t m_pad74[0x24];
    int m_bLoadedFromFile;

    void InitializeForWriting();
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);
    void* GetListIndicesData(CResGFFField* pField, uint32_t& nMaxSize);
    void* ReallocListIndices(uint32_t nOldOffset, uint32_t nOldSize, uint32_t nNewSize);
    uint32_t AddStruct(uint32_t nStructType);

    int AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nStructType);
};

int CResGFF::AddStructToList(CResStruct* pStruct, CResList* pList, uint32_t nStructType) {
    if (!pStruct) {
        return 0;
    }
    pStruct->m_nId = 0xffffffff;
    if (!pList) {
        return 0;
    }

    if (m_bLoadedFromFile) {
        InitializeForWriting();
    }

    CResGFFField* pField = GetField(pList, pList->m_nFieldIndex);
    if (!pField || pField->m_nType != 15) {
        return 0;
    }

    uint32_t nMaxSize;
    uint32_t* pListData = (uint32_t*)GetListIndicesData(pField, nMaxSize);
    if (!pListData || nMaxSize < 4) {
        return 0;
    }

    uint32_t nCount = pListData[0];
    uint32_t nOldSize = nCount * 4 + 4;
    if (nMaxSize < nOldSize) {
        return 0;
    }

    uint32_t* pNewListData = (uint32_t*)ReallocListIndices(pField->m_nDataOrDataOffset, nOldSize, nCount * 4 + 8);
    if (!pNewListData) {
        return 0;
    }

    pField->m_nDataOrDataOffset = (uint32_t)((uint8_t*)pNewListData - m_pListIndices);
    pStruct->m_nId = AddStruct(nStructType);
    if (pStruct->m_nId == 0xffffffff) {
        return 0;
    }

    pNewListData[0] = nCount + 1;
    pNewListData[nCount + 1] = pStruct->m_nId;
    return 1;
}
