// Function: je_res_00650530
// Address:  0x00650530 (112 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:03:59.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00650530
/*
 * Notes:
 * Looks up a GFF field descriptor by index within a GFF struct in the BioWare Aurora CResGFF reader (CResGFF::GetField, __thiscall, 2 stack arguments, ret 0x8).
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CResGFF* resource reader instance.
 *   - m_pFileHeader (offset 0x40): CResGFFHeader* containing m_nFieldCount (offset 0x14) and m_nFieldIndicesSize (offset 0x2c, byte length of the field-index table).
 *   - m_pFieldArray (offset 0x4c): Contiguous array of 12-byte CResGFFField records.
 *   - m_pFieldIndices (offset 0x64): Byte buffer storing 32-bit field indices for multi-field structs.
 * - pStruct (arg1, [esp+0x4]): CResGFFStruct* with m_nDataOrDataOffset (offset 0x4) and m_nFieldCount (offset 0x8).
 * - nFieldIndex (arg2, [esp+0x8]): Zero-based field index within pStruct.
 * 
 * Algorithm & Side Effects:
 * 1. Validates pStruct != nullptr, m_pFieldArray != nullptr, and nFieldIndex < pStruct->m_nFieldCount.
 * 2. If pStruct->m_nFieldCount == 1, GFF stores the field index directly in pStruct->m_nDataOrDataOffset; bounds-checks against m_pFileHeader->m_nFieldCount and returns &m_pFieldArray[m_nDataOrDataOffset].
 * 3. Otherwise (multi-field struct), computes byte offset nOffset = pStruct->m_nDataOrDataOffset + nFieldIndex * 4, validates m_pFieldIndices != nullptr and nOffset + 4 <= m_pFileHeader->m_nFieldIndicesSize, reads the 32-bit field index, bounds-checks it against GetTotalFieldCount(), and returns &m_pFieldArray[nIdx].
 * 4. Returns nullptr on any validation failure. Pure read-only accessor with no side effects.
 * 
 * Compiler Codegen Notes:
 * Using a single fallthrough return 0 at the bottom keeps push esi / push edi before the initial null check (no shrink-wrapping) so all 7 failure paths share one epilogue. Materializing nTotal = GetTotalFieldCount() before reading nIdx reproduces the exact test ecx, ecx / mov ecx, [ecx+0x14] / jmp / xor ecx, ecx sequence.
 */

#include "je_common.h"

struct CResGFFHeader {
    unsigned char m_pad00[0x14];
    unsigned int m_nFieldCount;
    unsigned char m_pad18[0x14];
    unsigned int m_nFieldIndicesSize;
};

struct CResGFFField {
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    unsigned int m_nDataOrDataOffset;
};

struct CResGFFStruct {
    unsigned int m_nType;
    unsigned int m_nDataOrDataOffset;
    unsigned int m_nFieldCount;
};

class CResGFF {
public:
    unsigned char m_pad00[0x40];
    CResGFFHeader* m_pFileHeader;
    unsigned char m_pad44[0x8];
    CResGFFField* m_pFieldArray;
    unsigned char m_pad50[0x14];
    unsigned char* m_pFieldIndices;

    inline unsigned int GetTotalFieldCount() {
        return m_pFileHeader ? m_pFileHeader->m_nFieldCount : 0;
    }

    CResGFFField* GetField(CResGFFStruct* pStruct, unsigned int nFieldIndex);
};

CResGFFField* CResGFF::GetField(CResGFFStruct* pStruct, unsigned int nFieldIndex) {
    if (pStruct != 0 && m_pFieldArray != 0 && nFieldIndex < pStruct->m_nFieldCount) {
        if (pStruct->m_nFieldCount != 1) {
            unsigned int nOffset = pStruct->m_nDataOrDataOffset + nFieldIndex * 4;
            if (m_pFieldIndices != 0 && nOffset + 4 <= m_pFileHeader->m_nFieldIndicesSize) {
                unsigned int nTotal = GetTotalFieldCount();
                unsigned int nIdx = *(unsigned int*)(m_pFieldIndices + nOffset);
                if (nIdx < nTotal) {
                    return &m_pFieldArray[nIdx];
                }
            }
        } else {
            if (pStruct->m_nDataOrDataOffset < m_pFileHeader->m_nFieldCount) {
                return &m_pFieldArray[pStruct->m_nDataOrDataOffset];
            }
        }
    }

    return 0;
}
