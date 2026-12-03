// Function: je_res_00651ae0
// Address:  0x00651ae0 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:10:34.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00651ae0
/*
 * Notes:
 * BioWare GFF resource reader method CResGFF::ReadFieldWORD in Resource_Scripting.cpp (VA 0x00651ae0, 130 bytes) using 32-bit x86 __thiscall (this in ECX, 4 stack parameters, ret 0x10). It validates non-null GffStruct* (arg1) and field label string (arg2), returning nDefault (arg4) with bSuccess (arg3, int32_t&) set to 0 if either is null. Otherwise it resolves the field index via GetFieldByLabel (je_res_00651610) and fetches the GffField* via GetField (je_res_006505a0). If the field exists and its m_nType at offset +0x00 equals 2 (GFF WORD type), it sets bSuccess = 1 and returns the 16-bit value at GffField+0x08. On type mismatch, it logs an error through the global engine base pointer (offset +0x08) with line number 0x6cc (1740), a source filename string literal, and 0, then falls through to set bSuccess = 0 and return nDefault.
 */

#include "je_common.h"

struct GffStruct;

struct GffField {
    uint32_t m_nType;
    uint32_t m_nLabelIndex;
    uint32_t m_nDataOrDataOffset;
};

struct DebugLogger {
    void ReportError(int32_t line, const char* file, int32_t code);
};

struct EngineBase {
    uint8_t pad00[0x08];
    DebugLogger* m_pLogger;
};

extern EngineBase* g_pEngineBase;

struct CResGFF {
    uint32_t GetFieldByLabel(GffStruct* pStruct, const char* szFieldID);
    GffField* GetField(GffStruct* pStruct, uint32_t nFieldIndex);

    uint16_t sub_00651ae0(GffStruct* pStruct, const char* szFieldID, int32_t& bSuccess, uint16_t nDefault);
};

uint16_t CResGFF::sub_00651ae0(GffStruct* pStruct, const char* szFieldID, int32_t& bSuccess, uint16_t nDefault) {
    if (!pStruct || !szFieldID) {
        bSuccess = 0;
        return nDefault;
    }

    uint32_t nFieldIndex = GetFieldByLabel(pStruct, szFieldID);
    GffField* pField = GetField(pStruct, nFieldIndex);
    if (pField) {
        if (pField->m_nType == 2) {
            bSuccess = 1;
            return static_cast<uint16_t>(pField->m_nDataOrDataOffset);
        }
        g_pEngineBase->m_pLogger->ReportError(0x6cc, "CResGFF.cpp", 0);
    }

    bSuccess = 0;
    return nDefault;
}
