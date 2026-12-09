// Function: je_res_006506b0
// Address:  0x006506b0 (684 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:29:27.358Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006506b0
/*
 * Notes:
 * Role & Subsystem:
 * CResGFF::InitializeForWriting (__thiscall, 0 stack args, frame 0x18) in the BioWare Aurora GFF resource serializer (`Resource_Scripting.cpp`). Prepares a `CResGFF` instance for mutable editing/writing by allocating fresh heap-owned copies of the 0x38-byte GFF file header and all six GFF section buffers.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX -> EBX): `CResGFF` containing growth block sizes (`+0x28..+0x3c`), `m_pHeader` (+0x40), `m_pStructs` (+0x44, 12-byte entries) / `m_nStructArraySize` (+0x48), `m_pFields` (+0x4c, 12-byte entries) / `m_nFieldArraySize` (+0x50), `m_pLabels` (+0x54, 16-byte entries) / `m_nLabelArraySize` (+0x58), `m_pFieldData` (+0x5c) / size (+0x60), `m_pFieldIndices` (+0x64) / size (+0x68), `m_pListIndices` (+0x70) / size (+0x74), and `m_bLoadedFromRes` (+0x98).
 * 
 * Algorithm & Side Effects:
 * Allocates a new `CResGFFFileHeader` (0x38 B) with zeroed section offsets. If `m_pHeader != 0`, copies file type/version and all six counts while expanding each array capacity by its block size (`+0x28..+0x3c`); otherwise zeroes counts and initializes default capacities (110 structs, 646 fields, 98 labels, 1836 field data bytes, 4052 field index bytes, 4052 list index bytes). Allocates all six new buffers, `memcpy`s existing data where non-null, releases prior backing storage via `ReleaseResourceData()` if `m_bLoadedFromRes != 0` or `delete[]`/`delete` otherwise, and swaps in all seven new pointers.
 * 
 * Codegen Details:
 * POD struct arrays of size 12/16/1 emit exact `lea [eax+eax*2]; add x2` and `shl 4` scaling plus intrinsic `rep movs`, and all seven `delete` cleanups coalesce into `add esp, 0x1c`.
 */

#include "je_common.h"
#include <string.h>

struct CResGFFFileHeader {
    unsigned int m_nFileType;           // +0x00
    unsigned int m_nFileVersion;        // +0x04
    unsigned int m_nStructOffset;       // +0x08
    unsigned int m_nStructCount;        // +0x0c
    unsigned int m_nFieldOffset;        // +0x10
    unsigned int m_nFieldCount;         // +0x14
    unsigned int m_nLabelOffset;        // +0x18
    unsigned int m_nLabelCount;         // +0x1c
    unsigned int m_nFieldDataOffset;    // +0x20
    unsigned int m_nFieldDataCount;     // +0x24
    unsigned int m_nFieldIndicesOffset; // +0x28
    unsigned int m_nFieldIndicesCount;  // +0x2c
    unsigned int m_nListIndicesOffset;  // +0x30
    unsigned int m_nListIndicesCount;   // +0x34
}; // size 0x38

struct CResGFFStruct {
    unsigned int m_nType;
    unsigned int m_nDataOrDataOffset;
    unsigned int m_nFieldCount;
}; // size 12

struct CResGFFField {
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    unsigned int m_nDataOrDataOffset;
}; // size 12

struct CResGFFLabel {
    char m_pLabel[16];
}; // size 16

struct CResGFF {
    unsigned char m_pad00[0x28];
    unsigned int m_nStructBlockSize;        // +0x28
    unsigned int m_nFieldBlockSize;         // +0x2c
    unsigned int m_nLabelBlockSize;         // +0x30
    unsigned int m_nFieldDataBlockSize;     // +0x34
    unsigned int m_nFieldIndicesBlockSize;  // +0x38
    unsigned int m_nListIndicesBlockSize;   // +0x3c
    CResGFFFileHeader* m_pHeader;           // +0x40
    CResGFFStruct* m_pStructs;              // +0x44
    unsigned int m_nStructArraySize;        // +0x48
    CResGFFField* m_pFields;                // +0x4c
    unsigned int m_nFieldArraySize;         // +0x50
    CResGFFLabel* m_pLabels;                // +0x54
    unsigned int m_nLabelArraySize;         // +0x58
    unsigned char* m_pFieldData;            // +0x5c
    unsigned int m_nFieldDataArraySize;     // +0x60
    unsigned char* m_pFieldIndices;         // +0x64
    unsigned int m_nFieldIndicesArraySize;  // +0x68
    unsigned char m_pad6c[0x4];
    unsigned char* m_pListIndices;          // +0x70
    unsigned int m_nListIndicesArraySize;   // +0x74
    unsigned char m_pad78[0x20];
    int m_bLoadedFromRes;                   // +0x98

    void ReleaseResourceData();
    void InitializeForWriting();
};

void CResGFF::InitializeForWriting() {
    CResGFFFileHeader* pNewHeader = new CResGFFFileHeader;
    pNewHeader->m_nStructOffset = 0;
    pNewHeader->m_nFieldOffset = 0;
    pNewHeader->m_nLabelOffset = 0;
    pNewHeader->m_nFieldDataOffset = 0;
    pNewHeader->m_nFieldIndicesOffset = 0;
    pNewHeader->m_nListIndicesOffset = 0;

    if (m_pHeader != 0) {
        pNewHeader->m_nFileType = m_pHeader->m_nFileType;
        pNewHeader->m_nFileVersion = m_pHeader->m_nFileVersion;

        pNewHeader->m_nStructCount = m_pHeader->m_nStructCount;
        m_nStructArraySize = m_pHeader->m_nStructCount + m_nStructBlockSize;

        pNewHeader->m_nFieldCount = m_pHeader->m_nFieldCount;
        m_nFieldArraySize = m_pHeader->m_nFieldCount + m_nFieldBlockSize;

        pNewHeader->m_nLabelCount = m_pHeader->m_nLabelCount;
        m_nLabelArraySize = m_pHeader->m_nLabelCount + m_nLabelBlockSize;

        pNewHeader->m_nFieldDataCount = m_pHeader->m_nFieldDataCount;
        m_nFieldDataArraySize = m_pHeader->m_nFieldDataCount + m_nFieldDataBlockSize;

        pNewHeader->m_nFieldIndicesCount = m_pHeader->m_nFieldIndicesCount;
        m_nFieldIndicesArraySize = m_pHeader->m_nFieldIndicesCount + m_nFieldIndicesBlockSize;

        pNewHeader->m_nListIndicesCount = m_pHeader->m_nListIndicesCount;
        m_nListIndicesArraySize = m_nListIndicesBlockSize + m_pHeader->m_nListIndicesCount;
    } else {
        pNewHeader->m_nFileType = 0;
        pNewHeader->m_nFileVersion = 0;
        pNewHeader->m_nStructCount = 0;
        m_nStructArraySize = 0x6e;
        pNewHeader->m_nFieldCount = 0;
        m_nFieldArraySize = 0x286;
        pNewHeader->m_nLabelCount = 0;
        m_nLabelArraySize = 0x62;
        pNewHeader->m_nFieldDataCount = 0;
        m_nFieldDataArraySize = 0x72c;
        pNewHeader->m_nFieldIndicesCount = 0;
        m_nFieldIndicesArraySize = 0xfd4;
        pNewHeader->m_nListIndicesCount = 0;
        m_nListIndicesArraySize = 0xfd4;
    }

    CResGFFStruct* pNewStructs = new CResGFFStruct[m_nStructArraySize];
    if (m_pStructs != 0) {
        memcpy(pNewStructs, m_pStructs, pNewHeader->m_nStructCount * sizeof(CResGFFStruct));
    }

    CResGFFField* pNewFields = new CResGFFField[m_nFieldArraySize];
    if (m_pFields != 0) {
        memcpy(pNewFields, m_pFields, pNewHeader->m_nFieldCount * sizeof(CResGFFField));
    }

    CResGFFLabel* pNewLabels = new CResGFFLabel[m_nLabelArraySize];
    if (m_pLabels != 0) {
        memcpy(pNewLabels, m_pLabels, pNewHeader->m_nLabelCount * sizeof(CResGFFLabel));
    }

    unsigned char* pNewFieldData = new unsigned char[m_nFieldDataArraySize];
    if (m_pFieldData != 0) {
        memcpy(pNewFieldData, m_pFieldData, pNewHeader->m_nFieldDataCount);
    }

    unsigned char* pNewFieldIndices = new unsigned char[m_nFieldIndicesArraySize];
    if (m_pFieldIndices != 0) {
        memcpy(pNewFieldIndices, m_pFieldIndices, pNewHeader->m_nFieldIndicesCount);
    }

    unsigned char* pNewListIndices = new unsigned char[m_nListIndicesArraySize];
    if (m_pListIndices != 0) {
        memcpy(pNewListIndices, m_pListIndices, pNewHeader->m_nListIndicesCount);
    }

    if (m_bLoadedFromRes != 0) {
        ReleaseResourceData();
    } else {
        delete[] m_pListIndices;
        delete[] m_pFieldIndices;
        delete[] m_pFieldData;
        delete[] m_pLabels;
        delete[] m_pFields;
        delete[] m_pStructs;
        delete m_pHeader;
    }

    m_pListIndices = pNewListIndices;
    m_pFieldIndices = pNewFieldIndices;
    m_pFieldData = pNewFieldData;
    m_pHeader = pNewHeader;
    m_pLabels = pNewLabels;
    m_pFields = pNewFields;
    m_pStructs = pNewStructs;
}
