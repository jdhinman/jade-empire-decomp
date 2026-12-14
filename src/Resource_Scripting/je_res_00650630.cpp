// Function: je_res_00650630
// Address:  0x00650630 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:25:43.093Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650630
/*
 * Notes:
 * CResGFF::GetFieldDataPtr (0x00650630, 52 bytes, Resource_Scripting.cpp) is a __thiscall accessor on the BioWare Aurora Engine GFF (Generic File Format) resource reader that resolves a field descriptor's byte offset into the GFF field-data block and reports the remaining valid byte count.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CResGFF*` resource instance:
 *   - `+0x40`: `CResGFFHeader* m_pHeader`, whose `+0x24` field holds `uint32_t m_nFieldDataCount` (total byte length of the field-data section).
 *   - `+0x5c`: `uint8_t* m_pFieldDataBlock` (base pointer to the raw field-data buffer).
 * - `pField` (`[esp+0x4]`): `CResGFFField*` descriptor whose `+0x8` field holds `uint32_t m_nDataOffset`.
 * - `pOutRemainingSize` (`[esp+0x8]`): `uint32_t*` output receiving `m_nFieldDataCount - pField->m_nDataOffset`.
 * 
 * Algorithm & Edge Cases:
 * - Returns `NULL` if `pField == NULL`, `m_pFieldDataBlock == NULL`, or `pField->m_nDataOffset >= m_pHeader->m_nFieldDataCount` (unsigned `jae` bounds check).
 * - Otherwise writes the remaining buffer length to `*pOutRemainingSize` (assumed non-null) and returns `m_pFieldDataBlock + pField->m_nDataOffset`.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), `pField` is kept in `esi`, all three failure checks branch to a shared `xor eax, eax; pop esi; ret 0x8` tail, and the pointer write `*pOutRemainingSize = ...` forces a reload of `pField->m_nDataOffset` (`add eax, DWORD PTR [esi+0x8]`) due to potential `uint32_t` aliasing.
 */

#include "je_common.h"

struct CResGFFHeader {
    unsigned char m_pad00[0x24];
    uint32_t m_nFieldDataCount;
};

struct CResGFFField {
    unsigned char m_pad00[0x8];
    uint32_t m_nDataOffset;
};

class CResGFF {
public:
    unsigned char m_pad00[0x40];
    CResGFFHeader* m_pHeader;
    unsigned char m_pad44[0x18];
    uint8_t* m_pFieldDataBlock;

    void* GetFieldDataPtr(CResGFFField* pField, uint32_t* pOutRemainingSize);
};

void* CResGFF::GetFieldDataPtr(CResGFFField* pField, uint32_t* pOutRemainingSize) {
    if (!pField || !m_pFieldDataBlock) {
        return 0;
    }
    if (pField->m_nDataOffset >= m_pHeader->m_nFieldDataCount) {
        return 0;
    }
    *pOutRemainingSize = m_pHeader->m_nFieldDataCount - pField->m_nDataOffset;
    return m_pFieldDataBlock + pField->m_nDataOffset;
}
