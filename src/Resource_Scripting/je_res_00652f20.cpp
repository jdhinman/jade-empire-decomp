// Function: je_res_00652f20
// Address:  0x00652f20 (479 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:37:30.284Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652f20
/*
 * Notes:
 * CResGFF::WriteGFFToPointer(void** ppData, unsigned int& nLength) serializes an in-memory BioWare Aurora Generic File Format (GFF) resource into a freshly allocated contiguous byte buffer. It returns 0 immediately if m_pFileHeader (+0x40) is null. Otherwise, it calls Pack(0, 0) to compact the GFF tables, then computes the byte offset of every GFF section in m_pFileHeader (size 0x38): m_nStructOffset (0x38, 12 bytes/struct), m_nFieldOffset (12 bytes/field), m_nLabelOffset (16 bytes/label), m_nDataFieldOffset, m_nFieldIndicesOffset, and m_nListIndicesOffset, accumulating the total byte count into nLength. It allocates nLength bytes via new unsigned char[nLength], returning 0 on allocation failure, stores the pointer into *ppData, and copies the header and all six table buffers (+0x44, +0x4c, +0x54, +0x5c, +0x64, +0x70) sequentially using inline rep movsd/movsb memcpy expansions. Finally, it asserts nOffset == nLength via g_pExoBase->m_pDebug->Assert(0xdd0, ".\resgff.cpp", 0) and returns 1.
 */

#include <string.h>

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResGFFFileHeader {
    unsigned int m_nFileType;
    unsigned int m_nFileVersion;
    unsigned int m_nStructOffset;
    unsigned int m_nStructCount;
    unsigned int m_nFieldOffset;
    unsigned int m_nFieldCount;
    unsigned int m_nLabelOffset;
    unsigned int m_nLabelCount;
    unsigned int m_nDataFieldOffset;
    unsigned int m_nDataFieldSize;
    unsigned int m_nFieldIndicesOffset;
    unsigned int m_nFieldIndicesSize;
    unsigned int m_nListIndicesOffset;
    unsigned int m_nListIndicesSize;
};

class CResGFF {
public:
    unsigned char m_pad00[0x40];
    CResGFFFileHeader* m_pFileHeader;
    void* m_pStructArray;
    unsigned char m_pad48[0x04];
    void* m_pFieldArray;
    unsigned char m_pad50[0x04];
    void* m_pLabelArray;
    unsigned char m_pad58[0x04];
    void* m_pDataField;
    unsigned char m_pad60[0x04];
    void* m_pFieldIndices;
    unsigned char m_pad68[0x08];
    void* m_pListIndices;

    void Pack(unsigned char bFlag1, unsigned int nFlag2);
    int WriteGFFToPointer(void** ppData, unsigned int& nLength);
};

int CResGFF::WriteGFFToPointer(void** ppData, unsigned int& nLength) {
    if (!m_pFileHeader) {
        return 0;
    }

    Pack(0, 0);

    nLength = sizeof(CResGFFFileHeader);
    m_pFileHeader->m_nStructOffset = sizeof(CResGFFFileHeader);
    nLength += m_pFileHeader->m_nStructCount * 12;
    m_pFileHeader->m_nFieldOffset = nLength;
    nLength += m_pFileHeader->m_nFieldCount * 12;
    m_pFileHeader->m_nLabelOffset = nLength;
    nLength += m_pFileHeader->m_nLabelCount * 16;
    m_pFileHeader->m_nDataFieldOffset = nLength;
    nLength += m_pFileHeader->m_nDataFieldSize;
    m_pFileHeader->m_nFieldIndicesOffset = nLength;
    nLength += m_pFileHeader->m_nFieldIndicesSize;
    m_pFileHeader->m_nListIndicesOffset = nLength;
    nLength += m_pFileHeader->m_nListIndicesSize;

    unsigned char* pBuffer = new unsigned char[nLength];
    if (!pBuffer) {
        return 0;
    }
    *ppData = pBuffer;

    unsigned int nOffset = 0;
    memcpy(pBuffer, m_pFileHeader, sizeof(CResGFFFileHeader));
    nOffset += sizeof(CResGFFFileHeader);

    unsigned int nSize = m_pFileHeader->m_nStructCount * 12;
    memcpy(pBuffer + nOffset, m_pStructArray, nSize);
    nOffset += nSize;

    nSize = m_pFileHeader->m_nFieldCount * 12;
    memcpy(pBuffer + nOffset, m_pFieldArray, nSize);
    nOffset += nSize;

    nSize = m_pFileHeader->m_nLabelCount * 16;
    memcpy(pBuffer + nOffset, m_pLabelArray, nSize);
    nOffset += nSize;

    nSize = m_pFileHeader->m_nDataFieldSize;
    memcpy(pBuffer + nOffset, m_pDataField, nSize);
    nOffset += nSize;

    nSize = m_pFileHeader->m_nFieldIndicesSize;
    memcpy(pBuffer + nOffset, m_pFieldIndices, nSize);
    nOffset += nSize;

    nSize = m_pFileHeader->m_nListIndicesSize;
    memcpy(pBuffer + nOffset, m_pListIndices, nSize);
    nOffset += nSize;

    if (nOffset != nLength) {
        g_pExoBase->m_pDebug->Assert(0xdd0, ".\\resgff.cpp", 0);
    }

    return 1;
}
