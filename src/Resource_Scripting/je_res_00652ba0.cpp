// Function: je_res_00652ba0
// Address:  0x00652ba0 (682 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:30:27.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652ba0
/*
 * Notes:
 * Subsystem & Purpose: CResGFF::Pack(uint8_t nPercentThreshold, uint32_t nByteThreshold) (je_res_00652ba0, VA 0x00652ba0, 682 bytes, resgff.cpp / Resource_Scripting subsystem) compacts fragmented BioWare Aurora GFF V3.2 field-indices and list-indices buffers whenever total wasted bytes exceed both nByteThreshold and nPercentThreshold percent of GetTotalSize().
 * 
 * Calling Convention & Stack Frame: __thiscall member function with `this` (CResGFF*) in ECX (saved in EBX) and two stack arguments (uint8_t nPercentThreshold at [esp+0x1c] and uint32_t nByteThreshold at [esp+0x20] after pushes, cleaned via ret 0x8). Allocates an 0x8-byte local frame and shrink-wraps push edi (m_nFieldIndicesWasted), push ebp (m_pFileHeader), and push esi (total wasted / loop cursor) so early threshold exits avoid unnecessary spills.
 * 
 * Struct Layout, Callees & Callers: On CResGFF: +0x40 CResGFFFileHeader* m_pFileHeader (+0x0c m_nStructCount, +0x14 m_nFieldCount, +0x2c m_nFieldIndicesCount, +0x34 m_nListIndicesCount), +0x44 CResStructInternal* m_pStruct (12B: type, dataOffset, fieldCount), +0x4c CResFieldInternal* m_pField (12B: type, labelIndex, dataOffset; type 15 = GFF List), +0x64 uint8_t* m_pFieldIndices, +0x68 m_nFieldIndicesAllocated, +0x6c m_nFieldIndicesWasted, +0x70 uint8_t* m_pListIndices, +0x74 m_nListIndicesAllocated, +0x78 m_nListIndicesWasted. Calls CResGFF::GetTotalSize() (0x00651520), operator new[] (0x006b27aa), operator delete[] (0x006b2306), and CExoDebug::Assert (resgff.cpp lines 0xe71 and 0xe9c). Called by WriteGFFToPointer (je_res_00652f20) and je_res_00652e70.
 * 
 * Edge Cases & Invariants: Safely early-outs if no bytes are wasted or any table pointer is null. For each struct with >1 field (or type-15 list field), validates that the existing offset and byte length fit within the current section bounds before copying via memcpy; out-of-bounds entries are invalidated with 0xffffffff (and m_nFieldCount = 0 for structs). If all bytes in a section were wasted (count - wasted == 0), resets the header count to 0 without reallocating.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc /G7, defining CResGFF::GetTotalSize() in the same TU as `__declspec(noinline)` lets VC7.1 prove GetTotalSize() does not mutate m_nFieldIndicesWasted or m_pFileHeader (preserving them in edi/ebp without artificial cache locals), and repeating `m_nFieldIndicesWasted + m_nListIndicesWasted` in both threshold checks (without a nTotalWasted local) makes CSE emit `mov eax, [ebx+0x78]; push esi; lea esi, [edi+eax*1]` at L21-L23, matching all 221/221 instructions 100%.
 */

#include "je_common.h"
#include <string.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* szFileName, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResGFFFileHeader {
    uint32_t m_nFileType;
    uint32_t m_nFileVersion;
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

struct CResStructInternal {
    uint32_t m_nType;
    uint32_t m_nDataOrDataOffset;
    uint32_t m_nFieldCount;
};

struct CResFieldInternal {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct CResLabel {
    char m_szLabel[16];
};

class CResGFF {
public:
    unsigned char m_pad00[0x40];
    CResGFFFileHeader* m_pFileHeader;
    CResStructInternal* m_pStruct;
    unsigned char m_pad48[0x04];
    CResFieldInternal* m_pField;
    unsigned char m_pad50[0x14];
    uint8_t* m_pFieldIndices;
    uint32_t m_nFieldIndicesAllocated;
    uint32_t m_nFieldIndicesWasted;
    uint8_t* m_pListIndices;
    uint32_t m_nListIndicesAllocated;
    uint32_t m_nListIndicesWasted;

    __declspec(noinline) uint32_t GetTotalSize();
    void Pack(uint8_t nPercentThreshold, uint32_t nByteThreshold);
};

void CResGFF::Pack(uint8_t nPercentThreshold, uint32_t nByteThreshold) {
    if (m_nFieldIndicesWasted == 0 && m_nListIndicesWasted == 0) {
        return;
    }
    if (m_pFileHeader == 0 || m_pFieldIndices == 0 || m_pListIndices == 0 || m_pStruct == 0 || m_pField == 0) {
        return;
    }
    if (m_nFieldIndicesWasted + m_nListIndicesWasted <= nByteThreshold) {
        return;
    }
    if (((m_nFieldIndicesWasted + m_nListIndicesWasted) * 100) / GetTotalSize() <= nPercentThreshold) {
        return;
    }

    if (m_nFieldIndicesWasted > 0) {
        if (m_pFileHeader->m_nFieldIndicesCount - m_nFieldIndicesWasted > 0) {
            uint8_t* pNewFieldIndices = new uint8_t[m_pFileHeader->m_nFieldIndicesCount - m_nFieldIndicesWasted];
            uint32_t nNewOffset = 0;
            for (uint32_t i = 0; i < m_pFileHeader->m_nStructCount; ++i) {
                if (m_pStruct[i].m_nFieldCount > 1) {
                    uint32_t nOldOffset = m_pStruct[i].m_nDataOrDataOffset;
                    if (nOldOffset < m_pFileHeader->m_nFieldIndicesCount &&
                        m_pFileHeader->m_nFieldIndicesCount - nOldOffset >= m_pStruct[i].m_nFieldCount * 4) {
                        memcpy(pNewFieldIndices + nNewOffset, m_pFieldIndices + nOldOffset, m_pStruct[i].m_nFieldCount * 4);
                        m_pStruct[i].m_nDataOrDataOffset = nNewOffset;
                        nNewOffset += m_pStruct[i].m_nFieldCount * 4;
                    } else {
                        m_pStruct[i].m_nDataOrDataOffset = 0xffffffff;
                        m_pStruct[i].m_nFieldCount = 0;
                    }
                }
            }
            if (nNewOffset != m_pFileHeader->m_nFieldIndicesCount - m_nFieldIndicesWasted) {
                g_pExoBase->m_pDebug->Assert(0xe71, ".\resgff.cpp", 0);
            }
            delete[] m_pFieldIndices;
            m_nFieldIndicesAllocated = m_pFileHeader->m_nFieldIndicesCount - m_nFieldIndicesWasted;
            m_pFieldIndices = pNewFieldIndices;
            m_pFileHeader->m_nFieldIndicesCount = nNewOffset;
        } else {
            m_pFileHeader->m_nFieldIndicesCount = 0;
        }
        m_nFieldIndicesWasted = 0;
    }

    if (m_nListIndicesWasted > 0) {
        if (m_pFileHeader->m_nListIndicesCount - m_nListIndicesWasted > 0) {
            uint8_t* pNewListIndices = new uint8_t[m_pFileHeader->m_nListIndicesCount - m_nListIndicesWasted];
            uint32_t nNewOffset = 0;
            for (uint32_t i = 0; i < m_pFileHeader->m_nFieldCount; ++i) {
                if (m_pField[i].m_nType == 15) {
                    uint32_t nOldOffset = m_pField[i].m_nDataOrDataOffset;
                    if (nOldOffset < m_pFileHeader->m_nListIndicesCount &&
                        m_pFileHeader->m_nListIndicesCount - nOldOffset >= 4) {
                        uint32_t nListBytes = (*(uint32_t*)(m_pListIndices + nOldOffset)) * 4;
                        if (m_pFileHeader->m_nListIndicesCount - nOldOffset >= nListBytes + 4) {
                            memcpy(pNewListIndices + nNewOffset, m_pListIndices + nOldOffset, nListBytes + 4);
                            m_pField[i].m_nDataOrDataOffset = nNewOffset;
                            nNewOffset += nListBytes + 4;
                            continue;
                        }
                    }
                    m_pField[i].m_nDataOrDataOffset = 0xffffffff;
                }
            }
            if (nNewOffset != m_pFileHeader->m_nListIndicesCount - m_nListIndicesWasted) {
                g_pExoBase->m_pDebug->Assert(0xe9c, ".\resgff.cpp", 0);
            }
            delete[] m_pListIndices;
            m_nListIndicesAllocated = m_pFileHeader->m_nListIndicesCount - m_nListIndicesWasted;
            m_pListIndices = pNewListIndices;
            m_pFileHeader->m_nListIndicesCount = nNewOffset;
        } else {
            m_pFileHeader->m_nListIndicesCount = 0;
        }
        m_nListIndicesWasted = 0;
    }
}

uint32_t CResGFF::GetTotalSize() {
    if (!m_pFileHeader) {
        return 0;
    }
    return sizeof(CResGFFFileHeader)
        + m_pFileHeader->m_nStructCount * sizeof(CResStructInternal)
        + m_pFileHeader->m_nFieldCount * sizeof(CResFieldInternal)
        + m_pFileHeader->m_nLabelCount * sizeof(CResLabel)
        + m_pFileHeader->m_nFieldDataCount
        + m_pFileHeader->m_nFieldIndicesCount
        + m_pFileHeader->m_nListIndicesCount;
}
