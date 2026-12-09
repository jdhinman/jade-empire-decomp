// Function: je_res_0065c7d0
// Address:  0x0065c7d0 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:54:41.577Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c7d0
/*
 * Notes:
 * Counts the number of INI section headers (lines beginning with `'['`) in a pre-tokenized INI file buffer (`CIniParser::CountSections`), optionally loading the file into memory before scanning and freeing the buffer afterward.
 * 
 * Parameters and layout:
 * - `this` (`ecx`): pointer to `CIniParser`.
 *   - `+0x00`: `const char* m_pBuffer` (heap buffer containing NUL-terminated lines).
 *   - `+0x04`: `const char* m_pBufferEnd` (end-of-buffer pointer).
 *   - `+0x08`: `int m_bSingleCharNewline` (non-zero if lines are separated by 1 byte LF rather than 2 bytes CRLF).
 * - `sFileName`: `const char*` path passed to `LoadFromFile` (0x0065be80) when `bLoadAndFree` is non-zero.
 * - `bLoadAndFree`: `int` flag controlling whether the parser loads `sFileName` on entry and frees `m_pBuffer` via `free` (0x006b450d) on exit.
 * 
 * Algorithm and edge cases:
 * - Initializes `nCount = 0`. If `bLoadAndFree` is non-zero, calls `LoadFromFile(sFileName)`.
 * - If `m_pBuffer` is null, returns `0`.
 * - Otherwise finds the first non-blank line via `FindNextLine(m_pBuffer)` (0x0065c260) and loops while `pLine != 0`: increments `nCount` if `pLine[0] == '['`, advances `pLine` past the NUL-terminated line plus `1` (`m_bSingleCharNewline != 0`) or `2` bytes, stops if `pLine >= m_pBufferEnd`, and fetches the next line via `FindNextLine(pLine)`.
 * - Frees and clears `m_pBuffer` if `bLoadAndFree` is non-zero, and returns `nCount`.
 * 
 * Compiler codegen notes:
 * - Wrapping the scan in `if (m_pBuffer) { ... return nCount; } return 0;` places the `xor eax, eax` epilogue at the function tail, and using a single `while ((pLine = FindNextLine(pCur)) != 0)` loop with separate `pCur` and `pLine` pointers matches the exact `lea eax, [ecx+eax*1+1/2]` operand order and `lea esp, [esp+0x0]` loop alignment.
 */

extern "C" unsigned int strlen(const char* s);
extern "C" void free(void* p);

class CIniParser {
public:
    const char* m_pBuffer;
    const char* m_pBufferEnd;
    int m_bSingleCharNewline;

    void LoadFromFile(const char* sFileName);
    const char* FindNextLine(const char* pCursor);
    int CountSections(const char* sFileName, int bLoadAndFree);
};

int CIniParser::CountSections(const char* sFileName, int bLoadAndFree) {
    int nCount = 0;
    if (bLoadAndFree) {
        LoadFromFile(sFileName);
    }

    if (m_pBuffer) {
        const char* pCur = m_pBuffer;
        const char* pLine;
        while ((pLine = FindNextLine(pCur)) != 0) {
            if (pLine[0] == '[') {
                ++nCount;
            }
            if (m_bSingleCharNewline) {
                pCur = pLine + strlen(pLine) + 1;
            } else {
                pCur = pLine + strlen(pLine) + 2;
            }
            if (pCur >= m_pBufferEnd) {
                break;
            }
        }

        if (bLoadAndFree) {
            free((void*)m_pBuffer);
            m_pBuffer = 0;
        }
        return nCount;
    }

    return 0;
}
