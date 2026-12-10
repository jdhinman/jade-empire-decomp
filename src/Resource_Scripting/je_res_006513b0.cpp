// Function: je_res_006513b0
// Address:  0x006513b0 (353 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:56:03.681Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006513b0
/*
 * Notes:
 * CResGFF::WriteGFFToFile serializes an in-memory BioWare Generic File Format (GFF) resource header and all six contiguous data sections into an open CExoFile stream.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CResGFF*`, in `ecx`/`esi`): holds `m_pHeader` (`CResGFFHeader*`, 56 bytes) at `+0x40`, `m_pStructArray` at `+0x44`, `m_pFieldArray` at `+0x4c`, `m_pLabelArray` at `+0x54`, `m_pFieldData` at `+0x5c`, `m_pFieldIndices` at `+0x64`, and `m_pListIndices` at `+0x70`.
 * - `file` (`CExoFile&`): destination file stream exposing `Write(const void*, unsigned long, unsigned long)`.
 * - `nBytesWritten` (`unsigned long&`): output parameter receiving the total serialized GFF byte length computed from the header counts.
 * 
 * Algorithm & Side Effects:
 * Returns `0` immediately if `m_pHeader` is null. Otherwise, initializes `nBytesWritten` and `m_pHeader->m_nStructOffset` to `56` (`0x38`), then sequentially computes and writes the section offsets (`m_nFieldOffset`, `m_nLabelOffset`, `m_nFieldDataOffset`, `m_nFieldIndicesOffset`, `m_nListIndicesOffset`) using record strides of 12 bytes for structs, 12 bytes for fields, 16 bytes for labels, and raw byte counts for the remaining three sections. Next, writes the 56-byte header and each of the six buffers via `file.Write(ptr, nSize, 1)`, returning `0` on any short write and returning whether the final list-indices write matched its expected byte count.
 * 
 * Codegen Notes:
 * Storing each section byte length in a local `nSize` keeps the expected count in `ebx` across `CExoFile::Write`, and passing `nBytesWritten` by reference prevents MSVC 7.1 from caching `m_pHeader` across mutations, reproducing all 144 instructions exactly.
 */

class CExoFile {
public:
    unsigned long Write(const void* pBuffer, unsigned long nSize, unsigned long nCount);
};

struct CResGFFHeader {
    char m_cFileType[4];
    char m_cFileVersion[4];
    unsigned long m_nStructOffset;
    unsigned long m_nStructCount;
    unsigned long m_nFieldOffset;
    unsigned long m_nFieldCount;
    unsigned long m_nLabelOffset;
    unsigned long m_nLabelCount;
    unsigned long m_nFieldDataOffset;
    unsigned long m_nFieldDataCount;
    unsigned long m_nFieldIndicesOffset;
    unsigned long m_nFieldIndicesCount;
    unsigned long m_nListIndicesOffset;
    unsigned long m_nListIndicesCount;
};

struct CResGFFStruct {
    unsigned long m_nType;
    unsigned long m_nDataOrDataOffset;
    unsigned long m_nFieldCount;
};

struct CResGFFField {
    unsigned long m_nType;
    unsigned long m_nLabelIndex;
    unsigned long m_nDataOrDataOffset;
};

struct CResGFFLabel {
    char m_szLabel[16];
};

class CResGFF {
public:
    int m_nPad0[16];
    CResGFFHeader* m_pHeader;
    CResGFFStruct* m_pStructArray;
    int m_nPad48;
    CResGFFField* m_pFieldArray;
    int m_nPad50;
    CResGFFLabel* m_pLabelArray;
    int m_nPad58;
    unsigned char* m_pFieldData;
    int m_nPad60;
    unsigned long* m_pFieldIndices;
    int m_nPad68[2];
    unsigned long* m_pListIndices;

    int WriteGFFToFile(CExoFile& file, unsigned long& nBytesWritten);
};

int CResGFF::WriteGFFToFile(CExoFile& file, unsigned long& nBytesWritten) {
    if (m_pHeader == 0) {
        return 0;
    }

    nBytesWritten = sizeof(CResGFFHeader);
    m_pHeader->m_nStructOffset = sizeof(CResGFFHeader);
    nBytesWritten += m_pHeader->m_nStructCount * sizeof(CResGFFStruct);
    m_pHeader->m_nFieldOffset = nBytesWritten;
    nBytesWritten += m_pHeader->m_nFieldCount * sizeof(CResGFFField);
    m_pHeader->m_nLabelOffset = nBytesWritten;
    nBytesWritten += m_pHeader->m_nLabelCount * sizeof(CResGFFLabel);
    m_pHeader->m_nFieldDataOffset = nBytesWritten;
    nBytesWritten += m_pHeader->m_nFieldDataCount;
    m_pHeader->m_nFieldIndicesOffset = nBytesWritten;
    nBytesWritten += m_pHeader->m_nFieldIndicesCount;
    m_pHeader->m_nListIndicesOffset = nBytesWritten;
    nBytesWritten += m_pHeader->m_nListIndicesCount;

    if (file.Write(m_pHeader, sizeof(CResGFFHeader), 1) != sizeof(CResGFFHeader)) {
        return 0;
    }

    unsigned long nSize = m_pHeader->m_nStructCount * sizeof(CResGFFStruct);
    if (file.Write(m_pStructArray, nSize, 1) != nSize) {
        return 0;
    }

    nSize = m_pHeader->m_nFieldCount * sizeof(CResGFFField);
    if (file.Write(m_pFieldArray, nSize, 1) != nSize) {
        return 0;
    }

    nSize = m_pHeader->m_nLabelCount * sizeof(CResGFFLabel);
    if (file.Write(m_pLabelArray, nSize, 1) != nSize) {
        return 0;
    }

    nSize = m_pHeader->m_nFieldDataCount;
    if (file.Write(m_pFieldData, nSize, 1) != nSize) {
        return 0;
    }

    nSize = m_pHeader->m_nFieldIndicesCount;
    if (file.Write(m_pFieldIndices, nSize, 1) != nSize) {
        return 0;
    }

    nSize = m_pHeader->m_nListIndicesCount;
    return file.Write(m_pListIndices, nSize, 1) == nSize;
}
