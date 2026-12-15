// Function: je_res_00652560
// Address:  0x00652560 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:04:01.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652560
/*
 * Notes:
 * CResGFF::WriteFieldCHAR(CResStruct* pStruct, char nValue, char* szFieldID) writes a signed 8-bit CHAR field (GFF field type 1) into a BioWare Aurora GFF struct inside a CResGFF document.
 * 
 * Parameters and object layout (this in ECX, __thiscall, 3 stack arguments, ret 0xc):
 * - pStruct (CResStruct*, [esp + 0x4]): target GFF struct handle; must be non-null.
 * - nValue (char, [esp + 0x8]): signed 8-bit character value to store in the field's inline 32-bit data slot.
 * - szFieldID (char*, [esp + 0xc]): null-terminated field label string; must be non-null.
 * - [this + 0x98]: m_bReplaceExistingFields (int/BOOL), flag indicating whether PrepareForWrite() must be invoked before adding fields.
 * - CResGFFField: 12-byte GFF field header record where offset +0x08 (m_nDataOrDataOffset) holds the inline 32-bit value for simple scalar GFF types.
 * 
 * Algorithm and side effects:
 * 1. Validates that both pStruct and szFieldID are non-null; returns 0 if either is NULL.
 * 2. If m_bReplaceExistingFields ([this + 0x98]) is non-zero, calls PrepareForWrite() on this to prepare the internal write buffers/tables.
 * 3. Calls AddField(pStruct, szFieldID, 1) to allocate or locate a GFF_FIELD_TYPE_CHAR (type 1) field entry in pStruct.
 * 4. If AddField returns NULL, returns 0.
 * 5. Sign-extends nValue to 32 bits and writes it into pField->m_nDataOrDataOffset ([eax + 0x8]), then returns 1.
 * 
 * Edge cases and codegen notes:
 * - Safely rejects NULL pStruct or szFieldID and propagates AddField failure as 0.
 * - Under MSVC 7.1 (/O2 /Oy), EBX/ESI/EDI preserve pStruct, this, and szFieldID across PrepareForWrite and AddField; ECX is kept as this for PrepareForWrite and reloaded from ESI before AddField; the signed char load uses movsx ecx, BYTE PTR [esp + 0x14] interleaved with the epilogue pops.
 */

#include "je_common.h"

struct CResStruct {
    uint32_t m_nStructIndex;
};

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

class CResGFF {
public:
    uint8_t m_pad00[0x98];
    int m_bReplaceExistingFields;

    void PrepareForWrite();
    CResGFFField* AddField(CResStruct* pStruct, char* szFieldID, uint32_t nType);
    int WriteFieldCHAR(CResStruct* pStruct, char nValue, char* szFieldID);
};

int CResGFF::WriteFieldCHAR(CResStruct* pStruct, char nValue, char* szFieldID) {
    if (!pStruct || !szFieldID) {
        return 0;
    }
    if (m_bReplaceExistingFields) {
        PrepareForWrite();
    }
    CResGFFField* pField = AddField(pStruct, szFieldID, 1);
    if (!pField) {
        return 0;
    }
    pField->m_nDataOrDataOffset = nValue;
    return 1;
}
