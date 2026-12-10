// Function: je_res_0065c650
// Address:  0x0065c650 (372 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:34:44.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c650
/*
 * Notes:
 * CIniFile::FindNextSection parses a loaded or on-disk INI configuration buffer in the Aurora resource/scripting layer to locate the next section header starting at or after line index nStartLine.
 * 
 * Parameters: szOutSection (caller-supplied 256-byte output buffer receiving the section name stripped of surrounding brackets), szFilename (path passed to LoadFile when bLoadFile is non-zero), nStartLine (0-based line index to skip before searching), and bLoadFile (when non-zero, loads the file into m_pBuffer before scanning and frees/nulls m_pBuffer before returning).
 * 
 * Key CIniFile fields: m_pBuffer (offset +0x00, NUL-delimited line buffer), m_pBufferEnd (offset +0x04, end sentinel pointer), and m_bUnixNewlines (offset +0x08, non-zero when lines are separated by a single LF byte rather than CRLF, advancing by strlen(pLine)+1 instead of +2 inside the inlined NextLine helper).
 * 
 * Algorithm: if m_pBuffer is null after optional LoadFile, writes an empty string to szOutSection[0] and returns 0. Otherwise it skips leading whitespace via SkipWhitespace(m_pBuffer), advances nStartLine lines while incrementing nLine, then scans forward until pLine[0] == '['. On a match, it zero-fills 256 bytes of szOutSection (rep stosd of 0x40 dwords), copies strlen(pLine) - 2 bytes from pLine + 1 via strncpy, optionally frees m_pBuffer, and returns nLine + 1. If EOF is reached without a section header, it optionally frees m_pBuffer, writes NUL to szOutSection[0], and returns nLine. Wrapping the main body in if (m_pBuffer != 0) under MSVC 7.1 /O2 sinks the null-buffer early return to the function tail, preserves shrink-wrapped ebp/esi saves, and matches all 146 instructions including loop alignment and scratch register allocation.
 */

#include <stdlib.h>
#include <string.h>

class CIniFile {
public:
    char* m_pBuffer;
    char* m_pBufferEnd;
    int m_bUnixNewlines;

    void LoadFile(const char* szFilename);
    char* SkipWhitespace(char* pCur);

    char* NextLine(char* pLine) {
        char* pNext;
        if (m_bUnixNewlines != 0) {
            pNext = pLine + strlen(pLine) + 1;
        } else {
            pNext = pLine + strlen(pLine) + 2;
        }
        if (pNext < m_pBufferEnd) {
            return SkipWhitespace(pNext);
        }
        return 0;
    }

    int FindNextSection(char* szOutSection, const char* szFilename, int nStartLine, int bLoadFile);
};

int CIniFile::FindNextSection(char* szOutSection, const char* szFilename, int nStartLine, int bLoadFile) {
    int nLine = 0;
    if (bLoadFile != 0) {
        LoadFile(szFilename);
    }
    if (m_pBuffer != 0) {
        char* pLine = SkipWhitespace(m_pBuffer);
        for (int i = 0; pLine != 0 && i < nStartLine; ++i) {
            pLine = NextLine(pLine);
            ++nLine;
        }
        while (pLine != 0 && pLine[0] != '[') {
            pLine = NextLine(pLine);
            ++nLine;
        }
        if (pLine != 0) {
            memset(szOutSection, 0, 256);
            strncpy(szOutSection, pLine + 1, strlen(pLine) - 2);
            if (bLoadFile != 0) {
                free(m_pBuffer);
                m_pBuffer = 0;
            }
            return nLine + 1;
        }
        if (bLoadFile != 0) {
            free(m_pBuffer);
            m_pBuffer = 0;
        }
        szOutSection[0] = 0;
        return nLine;
    }
    szOutSection[0] = 0;
    return 0;
}
