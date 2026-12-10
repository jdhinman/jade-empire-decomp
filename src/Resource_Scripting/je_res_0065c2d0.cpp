// Function: je_res_0065c2d0
// Address:  0x0065c2d0 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:29:52.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c2d0
/*
 * Notes:
 * CExoIniParser::FindSectionBody locates a named INI section header inside an in-memory null-delimited INI buffer and returns a pointer to the first non-empty line following the matching `[section]` header, or null if not found.
 * 
 * Parameters and struct layout:
 * - `this` (`CExoIniParser*`, ECX): INI text parser holding `char* m_pBufferStart` at `+0x00`, `char* m_pBufferEnd` at `+0x04`, and `int32_t m_bSingleNewline` at `+0x08` (selects `+1` vs `+2` byte skip past each line's null terminator for LF vs CRLF-split buffers).
 * - `sSectionName` (`const char*`, stack arg 1): section name substring to locate.
 * - `bNormalizeCase` (`int32_t`, stack arg 2): when non-zero, copies `sSectionName` into a 256-byte stack buffer, forces null-termination at index `255`, and lowercases it with `_strlwr` (`0x6b5213`).
 * 
 * Algorithm and side effects:
 * 1. Optionally lowercases `sSectionName` into `char szTarget[256]`.
 * 2. Calls `SkipEmptyLines(m_pBufferStart)` (`0x65c260`) to obtain the initial line pointer `pCur`.
 * 3. Loops via `do { if (pCur == 0) break; ... } while (!bFound)`: copies `pCur` into `char szLine[256]`, lowercases it via `_strlwr`, and sets `bFound = 1` iff `szLine[0] == '['` and `strstr(szLine, sSearch) != 0` (`0x6b40c0`).
 * 4. Advances `pNext = pCur + strlen(pCur) + (m_bSingleNewline ? 1 : 2)`; if `pNext < m_pBufferEnd`, calls `SkipEmptyLines(pNext)`, otherwise sets `pCur = 0`.
 * 5. Returns `pCur` (pointing to the first line after the matched section header, or `0` on EOF).
 * 
 * Compiler codegen notes:
 * - Declaring two 256-byte local char buffers triggers `/GS` cookie protection (`sub esp, 0x204`, verified via `__security_check_cookie` at `0x6b2a40`).
 * - Using `do { if (pCur == 0) break; ... } while (!bFound); return pCur;` avoids pre-loop `xor edi, edi`, pushes all four callee-saved registers in the prologue, and shares a single epilogue.
 */

typedef signed int int32_t;
typedef unsigned int size_t;

extern "C" {
    char* __cdecl strncpy(char* dst, const char* src, size_t count);
    char* __cdecl strcpy(char* dst, const char* src);
    size_t __cdecl strlen(const char* str);
    char* __cdecl _strlwr(char* str);
    char* __cdecl strstr(const char* str, const char* substr);
}

class CExoIniParser {
public:
    char* m_pBufferStart;
    char* m_pBufferEnd;
    int32_t m_bSingleNewline;

    char* SkipEmptyLines(char* pPos);
    char* FindSectionBody(const char* sSectionName, int32_t bNormalizeCase);
};

char* CExoIniParser::FindSectionBody(const char* sSectionName, int32_t bNormalizeCase) {
    char szTarget[256];
    char szLine[256];

    const char* sSearch = sSectionName;
    if (bNormalizeCase) {
        strncpy(szTarget, sSectionName, 256);
        szTarget[255] = '\0';
        _strlwr(szTarget);
        sSearch = szTarget;
    }

    char* pCur = SkipEmptyLines(m_pBufferStart);
    int32_t bFound;
    do {
        if (pCur == 0) {
            break;
        }

        strcpy(szLine, pCur);
        _strlwr(szLine);

        if (szLine[0] == '[' && strstr(szLine, sSearch) != 0) {
            bFound = 1;
        } else {
            bFound = 0;
        }

        char* pNext;
        if (m_bSingleNewline) {
            pNext = pCur + strlen(pCur) + 1;
        } else {
            pNext = pCur + strlen(pCur) + 2;
        }

        if (pNext < m_pBufferEnd) {
            pCur = SkipEmptyLines(pNext);
        } else {
            pCur = 0;
        }
    } while (!bFound);

    return pCur;
}
