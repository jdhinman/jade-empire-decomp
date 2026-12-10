// Function: je_res_006526a0
// Address:  0x006526a0 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:14:01.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006526a0
/*
 * Notes:
 * CResGFF::WriteFieldDWORD64 (VA 0x006526a0, 109 bytes, Resource_Scripting.cpp) serializes a 64-bit unsigned integer field (GFF field type 6, `GFF_DWORD64`) into a BioWare Aurora Generic File Format (GFF) structure.
 * 
 * Parameters & Layout:
 * - `this` (ECX, preserved in ESI): `CResGFF` document writer instance.
 * - `pStruct` (stack +0x04, EBX): Target `CResStruct` container receiving the new field.
 * - `nValue` (stack +0x08..+0x0F): 64-bit unsigned integer value split across low/high 32-bit dwords.
 * - `szLabel` (stack +0x10, EDI): Null-terminated field label string (max 16 chars in GFF format).
 * - `m_pFieldData` (+0x5C): Base pointer of the complex field data buffer used to compute relative offsets.
 * - `m_bReplaceExistingFields` (+0x98): Dirty/lazy-write flag triggering `InitializeForWriting()`.
 * - `CResGFFField::m_nDataOrDataOffset` (+0x08): Byte offset of the 8-byte payload from `m_pFieldData`.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `pStruct` and `szLabel` are non-null, returning `0` on invalid arguments.
 * 2. If `m_bReplaceExistingFields` (+0x98) is non-zero, calls `InitializeForWriting()` (0x6506b0).
 * 3. Allocates a `CResGFFField` entry with type `6` via `AddField(pStruct, szLabel, 6)` (0x651720) and reserves 8 bytes in the field data block via `AddFieldData(-1, 0, 8)` (0x650b80).
 * 4. Stores the relative offset `(unsigned char*)pData - m_pFieldData` into `pField->m_nDataOrDataOffset`, writes the 64-bit value, and returns `1`.
 * 
 * Modding & Codegen Notes:
 * Relevant for savegame, UTC/UTI/ARE GFF serialization mods that read or write 64-bit timestamps or object GUID fields. MSVC 7.1 splits the 64-bit write into two 32-bit `mov` instructions interleaved with `pop edi; pop esi` in the epilogue.
 */

#include "je_common.h"

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    unsigned char m_pad00[0x5C];
    unsigned char* m_pFieldData;
    unsigned char m_pad60[0x38];
    int m_bReplaceExistingFields;

    void InitializeForWriting();
    CResGFFField* AddField(CResStruct* pStruct, char* szLabel, uint32_t nType);
    unsigned char* AddFieldData(int nOffset, int bUnknown, uint32_t nSize);

    int WriteFieldDWORD64(CResStruct* pStruct, uint64_t nValue, char* szLabel);
};

int CResGFF::WriteFieldDWORD64(CResStruct* pStruct, uint64_t nValue, char* szLabel) {
    if (!pStruct || !szLabel) {
        return 0;
    }
    if (m_bReplaceExistingFields) {
        InitializeForWriting();
    }
    CResGFFField* pField = AddField(pStruct, szLabel, 6);
    if (!pField) {
        return 0;
    }
    uint64_t* pData = (uint64_t*)AddFieldData(-1, 0, 8);
    if (!pData) {
        return 0;
    }
    pField->m_nDataOrDataOffset = (uint32_t)((unsigned char*)pData - m_pFieldData);
    *pData = nValue;
    return 1;
}
