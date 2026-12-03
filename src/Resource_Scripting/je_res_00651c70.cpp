// Function: je_res_00651c70
// Address:  0x00651c70 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:55:57.225Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651c70
/*
 * Notes:
 * Resource_Scripting.cpp CResGFF::ReadFieldFLOAT implementation (VA 0x00651C70, 134 bytes, __thiscall with 4 stack arguments and ret 0x10, returning an IEEE-754 float in x87 ST(0)). Reads a named GFF float field from a CResStruct node: first validates that both pStruct ([esp+0x0C]) and szFieldID ([esp+0x10]) are non-null, otherwise sets bSuccess ([esp+0x14]) to 0 and returns fDefault ([esp+0x18]). Resolves the field index via CResGFF::GetFieldByLabel (je_res_00651610) keeping this in ecx, then reloads ecx from esi to fetch the CResGFFField record via CResGFF::GetField (je_res_006505a0). In CResGFFField, offset +0x00 is m_nType (compared against 8, GFF type FLOAT), offset +0x04 is m_nLabelIndex, and offset +0x08 is the 32-bit inline payload m_nDataOrDataOffset. When pField is non-null and m_nType == 8, it writes 1 to bSuccess, copies m_nDataOrDataOffset into a local uint32_t, and reinterprets its address as float*; MSVC .NET 2003 reuses the dead bSuccess parameter slot [esp+0x14] as the spill temporary before issuing fld DWORD PTR [esp+0x14]. If the field exists with a mismatched type (!= 8), it logs an assertion at line 0x759 (1881) through the global assertion logger ([g_pAssertSystem+0x08]->Report(0x759, g_szAssertFile, 0)) before falling through to set bSuccess = 0 and return fDefault; missing fields (pField == null) jump directly to that same failure epilogue.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];

struct CResStruct;

struct CResGFFField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct CResGFF {
    uint32_t GetFieldByLabel(CResStruct *pStruct, const char *szFieldID);
    CResGFFField *GetField(CResStruct *pStruct, uint32_t nFieldIndex);
    float sub_00651c70(CResStruct *pStruct, const char *szFieldID, int32_t &bSuccess, float fDefault);
};

float CResGFF::sub_00651c70(CResStruct *pStruct, const char *szFieldID, int32_t &bSuccess, float fDefault) {
    if (pStruct == 0 || szFieldID == 0) {
        bSuccess = 0;
        return fDefault;
    }
    uint32_t nFieldIndex = GetFieldByLabel(pStruct, szFieldID);
    CResGFFField *pField = GetField(pStruct, nFieldIndex);
    if (pField != 0) {
        if (pField->m_nType == 8) {
            bSuccess = 1;
            uint32_t nRaw = pField->m_nDataOrDataOffset;
            return *(float *)&nRaw;
        }
        g_pAssertSystem->logger->Report(0x759, g_szAssertFile, 0);
    }
    bSuccess = 0;
    return fDefault;
}
