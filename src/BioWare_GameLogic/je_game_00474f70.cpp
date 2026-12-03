// Function: je_game_00474f70
// Address:  0x00474f70 (569 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:07:06.647Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00474f70
/*
 * Notes:
 * Purpose: TextTableParser::sub_00474f70 parses a structured text table block from a character buffer range [curPos, endPos), updating *outLen with each consumed line's length and optionally populating a TableBuffer. It reads five sequential header lines via NextLine (je_game_00474d90) and validates their prefixes with strncmp (je_crt_006b2c80) of lengths 5, 9, 10, 9, and 5 bytes, extracting three integer parameters (val1, val2, val3) with atoi (je_crt_006b2c72) immediately after the 9-, 10-, and 9-byte prefixes.
 * 
 * Struct Offsets & Callees: EngineGlobals holds ErrorLogger* m_pLogger at offset +0x08 (used to invoke ReportError on parse failure with line numbers 401, 408, 415, 422, and 429 in reverse nesting order). TableBuffer holds void* m_pData at offset +0x08 and exposes __thiscall Allocate(totalCount, val1, val3) (je_ai_004764d0). TextTableParser exposes __thiscall NextLine (je_game_00474d90) and ReadEntries(curPos, endPos, outData, count) (je_game_00474e60).
 * 
 * ABI & Codegen Rationale: This is a __thiscall member function taking 4 stack arguments (ret 0x10) with this in ecx (preserved in edi). Leaving val2 * val1 as a repeated expression lets MSVC .NET 2003 CSE create a compiler temporary that beats the fifth line pointer for ebp; this spills the fifth line pointer into the dead outLen argument slot ([esp+0x20]) and introduces the 4-byte local frame slot (push ecx) storing val3 at [esp+0x10]. Selecting outTable ? outTable->m_pData : 0 (rather than pre-initializing data = 0) produces the exact test ecx, ecx / je / xor eax, eax control flow.
 * 
 * Edge Cases: If val2 * val1 <= 0, no allocation or entry read occurs and NextLine(line + *outLen, endPos, outLen) is returned directly. If outTable is null, allocation is skipped and ReadEntries receives a null output pointer (allowing validation/skipping). If outTable->Allocate returns 0, the function immediately returns null without logging an error. Any missing or mismatched header line reports the corresponding line number via g_pEngineGlobals->m_pLogger and returns null.
 */

#include "je_common.h"

extern "C" int __cdecl strncmp(const char* a, const char* b, unsigned int n);
extern "C" int __cdecl atoi(const char* s);

struct ErrorLogger {
    void ReportError(int line, const char* file, const char* msg);
};

struct EngineGlobals {
    int pad0;
    int pad4;
    ErrorLogger* m_pLogger;
};

extern EngineGlobals* g_pEngineGlobals;

struct TableBuffer {
    int pad0;
    int pad4;
    void* m_pData;

    int Allocate(int totalCount, int dim1, int dim3);
};

struct TextTableParser {
    const char* NextLine(const char* curPos, const char* endPos, int* outLen);
    const char* ReadEntries(const char* curPos, const char* endPos, void* outData, int count);
    const char* sub_00474f70(const char* curPos, const char* endPos, int* outLen, TableBuffer* outTable);
};

const char* TextTableParser::sub_00474f70(const char* curPos, const char* endPos, int* outLen, TableBuffer* outTable) {
    const char* line = NextLine(curPos, endPos, outLen);
    if (line && strncmp(line, "TABLE", 5) == 0) {
        line = NextLine(line + *outLen, endPos, outLen);
        if (line && strncmp(line, "NUMCOLS: ", 9) == 0) {
            int val1 = atoi(line + 9);
            line = NextLine(line + *outLen, endPos, outLen);
            if (line && strncmp(line, "ROWCOUNT: ", 10) == 0) {
                int val2 = atoi(line + 10);
                line = NextLine(line + *outLen, endPos, outLen);
                if (line && strncmp(line, "STRIDES: ", 9) == 0) {
                    int val3 = atoi(line + 9);
                    line = NextLine(line + *outLen, endPos, outLen);
                    if (line && strncmp(line, "DATA:", 5) == 0) {
                        if (val2 * val1 > 0) {
                            void* data;
                            if (outTable) {
                                if (!outTable->Allocate(val2 * val1, val1, val3)) {
                                    return 0;
                                }
                                data = outTable->m_pData;
                            } else {
                                data = 0;
                            }
                            return ReadEntries(line + *outLen, endPos, data, val2 * val1);
                        }
                        return NextLine(line + *outLen, endPos, outLen);
                    } else {
                        g_pEngineGlobals->m_pLogger->ReportError(401, "BioWare_GameLogic.cpp", "Expected DATA");
                    }
                } else {
                    g_pEngineGlobals->m_pLogger->ReportError(408, "BioWare_GameLogic.cpp", "Expected STRIDES");
                }
            } else {
                g_pEngineGlobals->m_pLogger->ReportError(415, "BioWare_GameLogic.cpp", "Expected ROWCOUNT");
            }
        } else {
            g_pEngineGlobals->m_pLogger->ReportError(422, "BioWare_GameLogic.cpp", "Expected NUMCOLS");
        }
    } else {
        g_pEngineGlobals->m_pLogger->ReportError(429, "BioWare_GameLogic.cpp", "Expected TABLE");
    }
    return 0;
}
