// Function: je_res_00651a60
// Address:  0x00651a60 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:53:11.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651a60
/*
 * Notes:
 * Reads a signed 8-bit CHAR field (GFF field type 1) by label name from a BioWare GFF struct in CResGFF::ReadFieldCHAR (resgff.cpp).
 * 
 * Parameters & Struct Layout:
 * - this (CResGFF* in ECX): callee-clean ret 0x10.
 * - pStruct (CResStruct*): target GFF structure node.
 * - szFieldName (const char*): field label to look up within pStruct.
 * - bSuccess (int&): output status flag set to 1 when a type-1 field is found, or 0 otherwise.
 * - cDefault (char): fallback value returned on lookup failure or type mismatch.
 * - CResGFFField: uint32_t m_nType (+0x0), uint32_t m_nLabelIndex (+0x4), uint32_t m_dwDataOrOffset (+0x8).
 * 
 * Algorithm & Side Effects:
 * - Validates pStruct != NULL && szFieldName != NULL; on failure clears bSuccess = 0 and returns cDefault.
 * - Calls GetFieldByLabel(pStruct, szFieldName) followed by GetField(pStruct, nFieldIndex).
 * - If pField is non-null and m_nType == 1 (CHAR), sets bSuccess = 1 and returns the low byte of m_dwDataOrOffset as char.
 * - On type mismatch, logs an error via g_pDebugSystem->m_pLog->LogError(0x6a9, ".\\resgff.cpp", NULL), clears bSuccess = 0, and returns cDefault.
 * 
 * Compiler Codegen:
 * - Exact twin of CResGFF::ReadFieldBYTE, checking cmp DWORD PTR [eax], 1 and returning the 8-bit value in AL with callee-clean ret 0x10.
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

    char ReadFieldCHAR(CResStruct* pStruct, const char* szFieldName, int& bSuccess, char cDefault);
};

char CResGFF::ReadFieldCHAR(CResStruct* pStruct, const char* szFieldName, int& bSuccess, char cDefault) {
    if (pStruct == NULL || szFieldName == NULL) {
        bSuccess = 0;
        return cDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, szFieldName);
    CResGFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField != NULL) {
        if (pField->m_nType == 1) {
            bSuccess = 1;
            return (char)pField->m_dwDataOrOffset;
        }
        g_pDebugSystem->m_pLog->LogError(0x6a9, ".\\resgff.cpp", NULL);
    }

    bSuccess = 0;
    return cDefault;
}
