// Function: je_res_006519e0
// Address:  0x006519e0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:52:50.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006519e0
/*
 * Notes:
 * Reads an unsigned 8-bit BYTE field (GFF field type 0) by label name from a BioWare GFF struct in CResGFF::ReadFieldBYTE (resgff.cpp).
 * 
 * Parameters & Struct Layout:
 * - this (CResGFF* in ECX): callee-clean ret 0x10.
 * - pStruct (CResStruct*): target GFF structure node.
 * - szFieldName (const char*): field label to search for within pStruct.
 * - bSuccess (int&): output status flag set to 1 on a valid type-0 match, or 0 on missing/invalid field.
 * - nDefault (uint8_t): fallback byte returned when lookup or type validation fails.
 * - CResGFFField: uint32_t m_nType (+0x0), uint32_t m_nLabelIndex (+0x4), uint32_t m_dwDataOrOffset (+0x8).
 * 
 * Algorithm & Side Effects:
 * - If pStruct or szFieldName is NULL, sets bSuccess = 0 and returns nDefault.
 * - Resolves the field index via GetFieldByLabel(pStruct, szFieldName) and fetches CResGFFField* via GetField(pStruct, nFieldIndex).
 * - If found and m_nType == 0 (BYTE), sets bSuccess = 1 and returns the low byte of m_dwDataOrOffset.
 * - If found with a mismatched type, logs an error via g_pDebugSystem->m_pLog->LogError(0x686, ".\\resgff.cpp", NULL), sets bSuccess = 0, and returns nDefault.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 keeps the null-argument fallback as a separate tail return block and returns the 8-bit result in AL across all three exit paths.
 */

#include "je_common.h"

struct CDebugLog {
    void LogError(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_dwDataOrOffset;
};

class CResGFF {
public:
    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* szFieldName);
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);

    uint8_t ReadFieldBYTE(CResStruct* pStruct, const char* szFieldName, int& bSuccess, uint8_t nDefault);
};

uint8_t CResGFF::ReadFieldBYTE(CResStruct* pStruct, const char* szFieldName, int& bSuccess, uint8_t nDefault) {
    if (pStruct == NULL || szFieldName == NULL) {
        bSuccess = 0;
        return nDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, szFieldName);
    CResGFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField != NULL) {
        if (pField->m_nType == 0) {
            bSuccess = 1;
            return (uint8_t)pField->m_dwDataOrOffset;
        }
        g_pDebugSystem->m_pLog->LogError(0x686, ".\\resgff.cpp", NULL);
    }

    bSuccess = 0;
    return nDefault;
}
