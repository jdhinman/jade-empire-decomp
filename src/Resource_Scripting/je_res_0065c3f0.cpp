// Function: je_res_0065c3f0
// Address:  0x0065c3f0 (338 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:19:22.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c3f0
/*
 * Notes:
 * CIniFileParser::FindKeyValue (0x0065c3f0, 338 B, Resource_Scripting.cpp) scans lines within an INI section starting from szLine until it locates a key matching szKey before the '=' delimiter, returning a pointer to the trimmed value string (either lowercased in-place or case-preserved in the static scratch buffer g_szIniScratchLine).
 * 
 * Parameters and key class layout:
 * - szLine (char*): pointer to the current null-terminated line inside the loaded INI text buffer.
 * - szKey (const char*): lowercase key substring to search for before '='.
 * - bPreserveCase (int): when 1, copies each candidate line into g_szIniScratchLine (0x7ee6f8) prior to _strlwr so the returned value retains its original casing.
 * - CIniFileParser: char* m_pBufferEnd at +0x04 and int m_bSingleNewline at +0x08 (0 for CRLF +2 stride, non-zero for LF +1 stride), with helper AdvanceToValidLine(char*) at 0x0065c260.
 * 
 * Algorithm & side effects:
 * 1. Copies pLine into g_szIniScratchLine, lowercases pLine in-place via _strlwr, and computes pEq = strchr(pLine, '=') and pMatch = strstr(pLine, szKey).
 * 2. Loops while pLine is non-null, not starting a new section ('['), and lacking a key match at or before '='. Advances past the current line by strlen + (m_bSingleNewline ? 1 : 2), stops if >= m_pBufferEnd, calls AdvanceToValidLine, refreshes g_szIniScratchLine when bPreserveCase == 1, and re-runs _strlwr/strchr/strstr.
 * 3. If stopped on '[', clears pLine = 0. Otherwise locates '=' in pScratch (when bPreserveCase == 1) or pLine, advances past '=', and skips leading spaces (' '). Returns pScratch when bPreserveCase == 1, else pLine.
 * 
 * Compiler codegen details:
 * - Copying parameter szLine into local char* pLine frees the first parameter stack slot ([esp+0x10]) so MSVC 7.1 /O2 packs pScratch directly into that dead slot without emitting push ecx, matching all 126/126 instructions identically.
 */

#include <string.h>

extern "C" char* _strlwr(char* s);

extern char g_szIniScratchLine[256];

class CIniFileParser {
public:
    uint32_t m_pad00;
    char* m_pBufferEnd;   // +0x04
    int m_bSingleNewline; // +0x08

    char* AdvanceToValidLine(char* pPos);
    char* FindKeyValue(char* szLine, const char* szKey, int bPreserveCase);
};

char* CIniFileParser::FindKeyValue(char* szLine, const char* szKey, int bPreserveCase)
{
    char* pLine = szLine;
    char* pScratch = g_szIniScratchLine;
    strcpy(pScratch, pLine);
    _strlwr(pLine);
    char* pEq = strchr(pLine, '=');
    char* pMatch = strstr(pLine, szKey);

    while (pLine != 0 && (pMatch == 0 || pMatch > pEq) && pLine[0] != '[') {
        char* pNext;
        if (m_bSingleNewline != 0) {
            pNext = pLine + strlen(pLine) + 1;
        } else {
            pNext = pLine + strlen(pLine) + 2;
        }
        if (pNext >= m_pBufferEnd) {
            pLine = 0;
            break;
        }
        pLine = AdvanceToValidLine(pNext);
        if (pLine == 0) {
            break;
        }
        if (bPreserveCase == 1) {
            strcpy(g_szIniScratchLine, pLine);
        }
        _strlwr(pLine);
        pEq = strchr(pLine, '=');
        pMatch = strstr(pLine, szKey);
    }

    if (pLine != 0) {
        if (pLine[0] == '[') {
            pLine = 0;
        } else if (bPreserveCase == 1) {
            pScratch = strchr(pScratch, '=');
            if (pScratch != 0) {
                ++pScratch;
                while (*pScratch == ' ') {
                    ++pScratch;
                }
            }
        } else {
            pLine = strchr(pLine, '=');
            if (pLine != 0) {
                ++pLine;
                while (*pLine == ' ') {
                    ++pLine;
                }
            }
        }
    }

    return (bPreserveCase == 1) ? pScratch : pLine;
}
