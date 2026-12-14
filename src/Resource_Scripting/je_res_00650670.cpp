// Function: je_res_00650670
// Address:  0x00650670 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:26:07.862Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650670
/*
 * Notes:
 * Role & Subsystem:
 * CResGFF::GetDataFromField (0x00650670, 52 bytes, Resource_Scripting.cpp) resolves a complex (out-of-line) GFF field descriptor into a direct pointer inside the GFF resource's field-data block while reporting how many bytes remain from that offset to the end of the block. It is called by typed GFF field readers (such as 0x00651030, 0x00651090, 0x00651140, and 0x006518b0) to safely read variable-length or multi-word field payloads (strings, ResRefs, VOID blobs, vectors, etc.).
 * 
 * Parameters & Struct Layout:
 * - this (CResGFF*, ECX):
 *   - +0x40: CResGFFFileHeader* m_pFileHeader, where +0x34 holds uint32_t m_nFieldDataSize (total byte length of the GFF field-data section).
 *   - +0x70: unsigned char* m_pFieldData (base pointer to the raw GFF field-data buffer).
 * - pField (CResGFFField*, [esp+0x8]): GFF field entry whose +0x8 member (uint32_t m_nDataOrDataOffset) stores the byte offset into m_pFieldData.
 * - pRemainingSize (uint32_t*, [esp+0xc]): output pointer receiving the number of bytes remaining from the field's offset to the end of the field-data buffer.
 * - Return value (unsigned char*): pointer to m_pFieldData + pField->m_nDataOrDataOffset on success, or NULL (0) if validation fails.
 * 
 * Algorithm & Edge Cases:
 * 1. Returns NULL immediately if pField is NULL or if m_pFieldData is NULL.
 * 2. Loads m_nFieldDataSize from m_pFileHeader->m_nFieldDataSize and m_nDataOrDataOffset from pField->m_nDataOrDataOffset.
 * 3. Performs an unsigned bounds check (`m_nDataOrDataOffset >= m_nFieldDataSize`, emitting `jae`); if out of range, returns NULL without modifying *pRemainingSize.
 * 4. Stores `m_nFieldDataSize - m_nDataOrDataOffset` into `*pRemainingSize` and returns `m_pFieldData + m_nDataOrDataOffset`.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2) caches pField in ESI, performs the three guard branches targeting a shared `xor eax, eax; pop esi; ret 0x8` failure epilogue, reuses EDX to load pRemainingSize after the subtraction, and reloads `pField->m_nDataOrDataOffset` from `[esi+0x8]` for the final pointer addition before returning with `ret 0x8`.
 */

#include "je_common.h"

struct CResGFFFileHeader {
    unsigned char m_pad00[0x34];
    uint32_t m_nFieldDataSize;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    unsigned char m_pad00[0x40];
    CResGFFFileHeader* m_pFileHeader;
    unsigned char m_pad44[0x2C];
    unsigned char* m_pFieldData;

    unsigned char* GetDataFromField(CResGFFField* pField, uint32_t* pRemainingSize);
};

unsigned char* CResGFF::GetDataFromField(CResGFFField* pField, uint32_t* pRemainingSize) {
    if (pField == 0 || m_pFieldData == 0) {
        return 0;
    }
    if (pField->m_nDataOrDataOffset >= m_pFileHeader->m_nFieldDataSize) {
        return 0;
    }
    *pRemainingSize = m_pFileHeader->m_nFieldDataSize - pField->m_nDataOrDataOffset;
    return m_pFieldData + pField->m_nDataOrDataOffset;
}
