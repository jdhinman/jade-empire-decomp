// Function: je_res_00652510
// Address:  0x00652510 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:03:56.618Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00652510
/*
 * Notes:
 * CResGFF::WriteFieldBYTE (VA 0x00652510, 77 bytes, Resource_Scripting.cpp) writes an unsigned 8-bit integer (GFF field type 0, GFF_TYPE_BYTE) into a GFF structure node within the BioWare Aurora Generic File Format (GFF) serialization subsystem.
 * 
 * Parameters and object layout:
 * - this (ECX): CResGFF* instance. Offset +0x98 holds an int flag (m_bReplaceExistingFields / read-only copy-on-write state) indicating whether the GFF buffers must be prepared for mutation before adding fields.
 * - pStruct ([esp+0x4] on entry): CResStruct* identifying the target GFF structure node (wraps a uint32_t m_nStructIndex).
 * - nValue ([esp+0x8] on entry): uint8_t value to store.
 * - szFieldID ([esp+0xC] on entry): null-terminated ASCII field label string (up to 16 characters in GFF).
 * - Return value (EAX): 1 (TRUE) on success, 0 (FALSE) on invalid arguments or allocation failure.
 * 
 * Algorithm and side effects:
 * 1. Validates both pStruct and szFieldID are non-null; returns 0 immediately if either is null.
 * 2. If this->m_bReplaceExistingFields (+0x98) is non-zero, calls CResGFF::InitializeForWriting (VA 0x006506b0) to allocate/copy mutable GFF header and table buffers.
 * 3. Calls CResGFF::AddField(pStruct, szFieldID, 0) (VA 0x00651720) with field type 0 (GFF_TYPE_BYTE) to create or locate the CResGFFField entry (12 bytes: m_nType at +0x00, m_nLabelIndex at +0x04, m_nDataOrDataOffset at +0x08). Returns 0 if AddField returns null.
 * 4. Zero-extends nValue (movzx ecx, byte ptr [esp+0x14]) into pField->m_nDataOrDataOffset (+0x08) and returns 1.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - Uses __thiscall (ret 0xC) with callee-saved ebx (pStruct), esi (this), and edi (szFieldID). Because ecx still holds this after the null checks, the conditional call to InitializeForWriting omits a redundant mov ecx, esi reload, whereas the subsequent AddField call reloads ecx from esi.
 * - Both failure paths share a single tail epilogue returning 0 (xor eax, eax), while the success path pops edi/esi before the final store to [eax+0x8] and returns 1.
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

    void InitializeForWriting();
    CResGFFField* AddField(CResStruct* pStruct, char* szFieldID, uint32_t nFieldType);
    int WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, char* szFieldID);
};

int CResGFF::WriteFieldBYTE(CResStruct* pStruct, uint8_t nValue, char* szFieldID)
{
    if (pStruct == 0 || szFieldID == 0) {
        return 0;
    }

    if (m_bReplaceExistingFields != 0) {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStruct, szFieldID, 0);
    if (pField == 0) {
        return 0;
    }

    pField->m_nDataOrDataOffset = nValue;
    return 1;
}
