// Function: je_res_00651bf0
// Address:  0x00651bf0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:11:29.281Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651bf0
/*
 * Notes:
 * Reads a 32-bit signed integer (GFF field type 5 / INT) from a CResStruct inside a BioWare Aurora GFF resource (CResGFF::ReadFieldINT in resgff.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (CResStruct* pStruct, const char* szFieldName, int& bSuccess, int32_t nDefault), cleaning 16 bytes on return (ret 0x10).
 * - CResGFFField layout: uint32_t m_nType at +0x00, uint32_t m_nLabelIndex at +0x04, int32_t m_nDataOrOffset at +0x08.
 * 
 * Algorithm & Side Effects:
 * 1. Validates pStruct != NULL and szFieldName != NULL; if either is NULL, sets bSuccess = 0 and returns nDefault.
 * 2. Resolves the field index via GetFieldByLabel(pStruct, szFieldName) and fetches the CResGFFField* via GetField(pStruct, nFieldIndex).
 * 3. If pField != NULL and pField->m_nType == 5 (GFF INT), sets bSuccess = 1 and returns pField->m_nDataOrOffset.
 * 4. If the field exists with a mismatched type, logs an error at line 0x735 of ".\\resgff.cpp" via g_pDebugSystem->m_pLog->LogError.
 * 5. On missing field or type mismatch, sets bSuccess = 0 and returns nDefault.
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
    int32_t m_nDataOrOffset;
};

class CResGFF {
public:
    uint32_t GetFieldByLabel(CResStruct* pStruct, const char* szFieldName);
    CResGFFField* GetField(CResStruct* pStruct, uint32_t nFieldIndex);

    int32_t ReadFieldINT(CResStruct* pStruct, const char* szFieldName, int& bSuccess, int32_t nDefault);
};

int32_t CResGFF::ReadFieldINT(CResStruct* pStruct, const char* szFieldName, int& bSuccess, int32_t nDefault) {
    if (pStruct == NULL || szFieldName == NULL) {
        bSuccess = 0;
        return nDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, szFieldName);
    CResGFFField* pField = GetField(pStruct, nFieldIndex);
    if (pField != NULL) {
        if (pField->m_nType == 5) {
            bSuccess = 1;
            return pField->m_nDataOrOffset;
        }
        g_pDebugSystem->m_pLog->LogError(0x735, ".\\resgff.cpp", NULL);
    }

    bSuccess = 0;
    return nDefault;
}
