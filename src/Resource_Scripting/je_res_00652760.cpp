// Function: je_res_00652760
// Address:  0x00652760 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:46:50.056Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652760
/*
 * Notes:
 * Writes a `CResRef` (field type `0x0b` / 11) field into a BioWare GFF struct, storing a 1-byte length prefix followed by the ASCII-lowercased resource reference characters in the GFF field-data block.
 * 
 * Subsystem & Role:
 * Part of the Aurora GFF serialization engine (`CResGFF::WriteFieldCResRef`). Ensures the GFF document is in writable mode, allocates a type-11 field descriptor and variable-length data buffer, and normalizes uppercase ASCII characters (`'A'..'Z'`) to lowercase.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CResGFF*` containing:
 *   - `+0x5c`: `unsigned char* m_pFieldDataBlock` (base pointer for field-data relative offsets)
 *   - `+0x98`: `int m_bIsLoadedFromDisk` (triggers `PrepareForWriting()` at `0x6506b0` if non-zero)
 * - `pStruct` (`CGffStructHandle*`): destination GFF struct (must be non-NULL).
 * - `pResRef` (`CResRefStub*`): source resource reference (`GetLength()` at `0x654ee0`, `GetResRefString()` at `0x43f350`).
 * - `szFieldName` (`char*`): GFF field label (must be non-NULL).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `pStruct` or `szFieldName` is NULL.
 * 2. Calls `PrepareForWriting()` if `m_bIsLoadedFromDisk != 0`, then `AddField(pStruct, szFieldName, 0xb)` (`0x651720`); returns `0` on failure.
 * 3. Queries `nLength = pResRef->GetLength()` and allocates `nLength + 1` bytes via `AddDataField(0xffffffff, 0, nLength + 1)` (`0x650b80`); returns `0` on failure.
 * 4. Writes relative offset `pData - m_pFieldDataBlock` into `pField->m_nDataOrOffset` (`+0x08`), writes `nLength` as byte 0, and copies `nLength` bytes from `GetResRefString()`, converting `'A'..'Z'` to lowercase (`+ 0x20`). Returns `1`.
 * 
 * Edge Cases & Invariants:
 * - Zero-length `CResRef` writes only the `0` length byte and returns `1`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 reuses the `pStruct` argument stack slot to cache `pField`, strength-reduces the lowercase copy loop using relative delta `edx = pSrc - pData`, and performs unsigned range checks (`cmp al, 0x41; jb; cmp al, 0x5a; ja`).
 */

struct CGffFieldEntry {
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    unsigned int m_nDataOrOffset;
};

struct CGffStructHandle;

class CResRefStub {
public:
    unsigned char GetLength();
    const unsigned char* GetResRefString();
};

class CResGFF {
public:
    unsigned char m_pad00[0x5c];
    unsigned char* m_pFieldDataBlock;
    unsigned char m_pad60[0x38];
    int m_bIsLoadedFromDisk;

    void PrepareForWriting();
    CGffFieldEntry* AddField(CGffStructHandle* pStruct, char* szFieldName, unsigned int nFieldType);
    unsigned char* AddDataField(unsigned int nPrevOffset, unsigned int nPrevSize, unsigned int nNewSize);

    int WriteFieldCResRef(CGffStructHandle* pStruct, CResRefStub* pResRef, char* szFieldName);
};

int CResGFF::WriteFieldCResRef(CGffStructHandle* pStruct, CResRefStub* pResRef, char* szFieldName) {
    if (!pStruct || !szFieldName) {
        return 0;
    }

    if (m_bIsLoadedFromDisk) {
        PrepareForWriting();
    }

    CGffFieldEntry* pField = AddField(pStruct, szFieldName, 0xb);
    if (!pField) {
        return 0;
    }

    unsigned char nLength = pResRef->GetLength();
    unsigned char* pData = AddDataField(0xffffffff, 0, (unsigned int)nLength + 1);
    if (!pData) {
        return 0;
    }

    pField->m_nDataOrOffset = (unsigned int)(pData - m_pFieldDataBlock);
    *pData = nLength;
    pData++;

    const unsigned char* pSrc = pResRef->GetResRefString();
    for (unsigned int i = 0; i < (unsigned int)nLength; ++i) {
        unsigned char ch = pSrc[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch += 0x20;
        }
        pData[i] = ch;
    }
    return 1;
}
