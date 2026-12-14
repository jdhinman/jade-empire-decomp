// Function: je_res_00651d00
// Address:  0x00651d00 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:55:23.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651d00
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine Generic File Format (GFF) reader method CResGFF::ReadFieldUINT64 (Resource_Scripting.cpp / .\resgff.cpp). Reads a 64-bit unsigned integer field (GFF field type 6, GFF_FIELD_TYPE_UINT64) by label from a specified GFF struct, returning the stored 64-bit value on success or a caller-provided default value on failure.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResGFF* resource instance.
 * - pStruct ([esp+0x0C]): CResStruct* target GFF structure containing the field.
 * - szFieldID ([esp+0x10]): const char* null-terminated GFF field label string.
 * - bSuccess ([esp+0x14]): int& output flag set to 1 on a valid read or 0 on any error/fallback.
 * - nDefaultValue ([esp+0x18..0x1C]): uint64_t 64-bit fallback value returned in EAX:EDX when the field is missing, null, undersized, or mistyped.
 * - g_pExoBase->m_pDebug (+0x08): CExoDebug* used to log type-mismatch assertions at .\resgff.cpp line 1919 (0x77F).
 * - CResGFFField::m_nType (+0x00): uint32_t field type tag checked against 6 (UINT64).
 * 
 * Algorithm & Side Effects:
 * 1. Validates pStruct and szFieldID are non-null; otherwise clears bSuccess to 0 and returns nDefaultValue.
 * 2. Resolves the field index via GetFieldByLabel(pStruct, szFieldID) and fetches the CResGFFField* via GetField(pStruct, nFieldIndex).
 * 3. If the field exists and m_nType == 6, retrieves the raw data buffer and byte size via GetDataField(pField, nSize). If pData is non-null and nSize >= 8, sets bSuccess = 1 and returns *(uint64_t*)pData; otherwise clears bSuccess and returns nDefaultValue.
 * 4. If m_nType != 6, logs a debug assertion via WriteAssert(0x77F, ".\\resgff.cpp", 0), then clears bSuccess and returns nDefaultValue.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 reuses the dead pStruct parameter stack slot ([esp+0x0C]) for the address-taken local uint32_t nSize, avoiding any sub esp prologue allocation. The two distinct default-return paths produce the exact dual epilogue layout with ret 0x14.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
};

class CResGFF {
public:
    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* szFieldID);
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);
    void* GetDataField(CResGFFField* pField, uint32_t& nSize);

    uint64_t ReadFieldUINT64(CResStruct* pStruct, const char* szFieldID, int& bSuccess, uint64_t nDefaultValue);
};

uint64_t CResGFF::ReadFieldUINT64(CResStruct* pStruct, const char* szFieldID, int& bSuccess, uint64_t nDefaultValue) {
    if (pStruct == 0 || szFieldID == 0) {
        bSuccess = 0;
        return nDefaultValue;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, szFieldID);
    CResGFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField != 0) {
        if (pField->m_nType == 6) {
            uint32_t nSize;
            uint64_t* pData = (uint64_t*)GetDataField(pField, nSize);
            if (pData == 0 || nSize < 8) {
                bSuccess = 0;
                return nDefaultValue;
            }
            bSuccess = 1;
            return *pData;
        }
        g_pExoBase->m_pDebug->WriteAssert(0x77f, ".\\resgff.cpp", 0);
    }

    bSuccess = 0;
    return nDefaultValue;
}
