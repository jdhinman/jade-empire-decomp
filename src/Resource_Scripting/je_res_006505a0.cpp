// Function: je_res_006505a0
// Address:  0x006505a0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:39:14.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006505a0
/*
 * Notes:
 * Implements CResGFF::GetField(CResStruct* pStruct, uint32_t nFieldIndex), returning a pointer to the 12-byte CResGFFField entry for field nFieldIndex within a GFF struct, or NULL on any invalid pointer or bounds violation. Uses __thiscall with ecx=this and two 32-bit stack arguments (ret 0x8). Key CResGFF member offsets: +0x40 m_pFileHeader (CResGFFFileHeader*), +0x44 m_pStructArray (CResGFFStruct*, 12 B/entry: +0x0 m_nType, +0x4 m_nDataOrDataOffset, +0x8 m_nFieldCount), +0x4C m_pFieldArray (CResGFFField*, 12 B/entry: +0x0 m_nType, +0x4 m_nLabelIndex, +0x8 m_nDataOrDataOffset), and +0x64 m_pFieldIndices (uint8_t* byte buffer). CResGFFFileHeader offsets validated: +0x0C m_nStructCount, +0x14 m_nFieldCount, and +0x2C m_nFieldIndicesCount (byte length). CResStruct +0x0 holds m_nID. Single-field structs (m_nFieldCount == 1) store the direct field index in m_nDataOrDataOffset; multi-field structs store a byte offset into m_pFieldIndices where uint32_t field indices are stored consecutively. Codegen rationale: using a nested if-chain converging to a single return 0 at the bottom prevents MSVC 2003 from shrink-wrapping push ebx or duplicating early epilogues, keeps the explicit pStructInternal null check after computing &m_pStructArray[nIndex], and indexing via ((uint32_t*)(m_pFieldIndices + nOffset))[nFieldIndex] after checking nOffset + (nFieldIndex + 1) * sizeof(uint32_t) <= m_nFieldIndicesCount avoids an ebp spill while matching all 59 instructions byte-for-byte. Edge cases: returns NULL if any table pointer is NULL, if m_nID >= m_nStructCount, if nFieldIndex >= m_nFieldCount, if the indexed 4-byte field-index entry exceeds m_nFieldIndicesCount, or if the resolved field index >= m_nFieldCount. Modders editing GFF resources must keep m_nFieldCount, m_nFieldIndicesCount, and struct field counts consistent or field lookups silently return NULL.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nID;
};

struct CResGFFFileHeader {
    char m_pFileType[4];
    char m_pFileVersion[4];
    uint32_t m_nStructOffset;
    uint32_t m_nStructCount;
    uint32_t m_nFieldOffset;
    uint32_t m_nFieldCount;
    uint32_t m_nLabelOffset;
    uint32_t m_nLabelCount;
    uint32_t m_nFieldDataOffset;
    uint32_t m_nFieldDataCount;
    uint32_t m_nFieldIndicesOffset;
    uint32_t m_nFieldIndicesCount;
    uint32_t m_nListIndicesOffset;
    uint32_t m_nListIndicesCount;
};

struct CResGFFStruct {
    uint32_t m_nType;
    uint32_t m_nDataOrDataOffset;
    uint32_t m_nFieldCount;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct CResGFF {
    uint8_t m_pad00[0x40];
    CResGFFFileHeader* m_pFileHeader;
    CResGFFStruct* m_pStructArray;
    uint8_t m_pad48[0x04];
    CResGFFField* m_pFieldArray;
    uint8_t m_pad50[0x14];
    uint8_t* m_pFieldIndices;

    CResGFFField* sub_006505a0(CResStruct* pStruct, uint32_t nFieldIndex);
};

CResGFFField* CResGFF::sub_006505a0(CResStruct* pStruct, uint32_t nFieldIndex) {
    if (pStruct && m_pFileHeader && m_pStructArray) {
        uint32_t nIndex = pStruct->m_nID;
        if (nIndex < m_pFileHeader->m_nStructCount) {
            CResGFFStruct* pStructInternal = &m_pStructArray[nIndex];
            if (pStructInternal && m_pFieldArray) {
                uint32_t nFieldCount = pStructInternal->m_nFieldCount;
                if (nFieldIndex < nFieldCount) {
                    if (nFieldCount == 1) {
                        uint32_t nFieldIdx = pStructInternal->m_nDataOrDataOffset;
                        if (nFieldIdx < m_pFileHeader->m_nFieldCount) {
                            return &m_pFieldArray[nFieldIdx];
                        }
                    } else if (m_pFieldIndices) {
                        uint32_t nOffset = pStructInternal->m_nDataOrDataOffset;
                        if (nOffset + (nFieldIndex + 1) * sizeof(uint32_t) <= m_pFileHeader->m_nFieldIndicesCount) {
                            uint32_t* pIndices = (uint32_t*)(m_pFieldIndices + nOffset);
                            uint32_t nFieldIdx = pIndices[nFieldIndex];
                            if (nFieldIdx < m_pFileHeader->m_nFieldCount) {
                                return &m_pFieldArray[nFieldIdx];
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
