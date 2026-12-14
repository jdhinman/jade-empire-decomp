// Function: je_render_005b8cc0
// Address:  0x005b8cc0 (450 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:52:21.834Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8cc0
/*
 * Notes:
 * Parses an Aurora ASCII or binary MDL list of 56-byte (`0x38`) model face/element records into a dynamic array (`CFaceArrayList`).
 * 
 * Parameters:
 * - `szLine` (`char*`): Current header line of the list section (e.g., `"<count>"`, `"<count> <flag>"`, or empty for an `endlist`-terminated block).
 * - `pList` (`CFaceArrayList*`): Destination `CExoArrayList`-layout container (`m_pElements` at `+0x00`, `m_nCount` at `+0x04`, `m_nAllocated` at `+0x08`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `sscanf(szLine, "%d %c", &nCount, &cFlag)`.
 * 2. If `nScanned > 0`, resizes `pList` to `nCount` via `Allocate(nCount)` + `m_nCount = nCount`.
 *    - When `nScanned == 1` (ASCII counted list), reads up to `pList->m_nCount` lines via `ReadNextModelLine()` and parses each 56-byte entry with `ParseModelFaceLine()`, stopping early if EOF is reached.
 *    - When `nScanned > 1` (binary list), reads `nCount * 56` raw bytes via `ReadModelBinaryData()`, copies them directly into `pList->m_pElements` with `memcpy`, and null-terminates `szLine[0] = '\0'`.
 * 3. If `nScanned <= 0` (uncounted ASCII list), reads lines until EOF or a line whose trimmed prefix matches `"endlist"` (case-insensitive `_strnicmp` of length 7), zero-initializing and appending elements as needed before parsing each line, then advances past `"endlist"` and trailing whitespace.
 * 
 * Compiler Codegen:
 * Inlining `ReadModelBinaryData(nBytes)` directly inside the `memcpy` call aligns MSVC 7.1's `ebx`/`edi` register coloring with the original binary, and `SkipLeadingWhitespace` with an early `if (!p) return 0;` reproduces the exact branch layout.
 */

#include <string.h>

struct SModelFace {
    int m_aData[14];
};

struct CFaceArrayList {
    SModelFace* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }

    void Add(const SModelFace& elem) {
        if (m_nCount == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nCount++] = elem;
    }
};

extern "C" {
    int sscanf(const char* buffer, const char* format, ...);
    int _strnicmp(const char* s1, const char* s2, size_t n);
}

char* ReadNextModelLine();
void* ReadModelBinaryData(int nBytes);
void ParseModelFaceLine(char* szLine, SModelFace* pOutFace);

inline char* SkipLeadingWhitespace(char* p) {
    if (!p) return 0;
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    return p;
}

void ParseModelFaceList(char* szLine, CFaceArrayList* pList) {
    int nCount = 0;
    char cFlag;
    int nScanned = sscanf(szLine, "%d %c", &nCount, &cFlag);
    if (nScanned > 0) {
        pList->SetSize(nCount);
        if (nScanned == 1) {
            for (int i = 0; i < pList->m_nCount; i++) {
                char* pLine = ReadNextModelLine();
                if (!pLine) {
                    break;
                }
                ParseModelFaceLine(pLine, &pList->m_pElements[i]);
            }
            return;
        }
        int nBytes = nCount * sizeof(SModelFace);
        memcpy(pList->m_pElements, ReadModelBinaryData(nBytes), nBytes);
        szLine[0] = '\0';
        return;
    }

    char* pLine = ReadNextModelLine();
    while (pLine && _strnicmp(SkipLeadingWhitespace(pLine), "endlist", 7) != 0) {
        while (pList->m_nCount <= nCount) {
            SModelFace empty;
            memset(&empty, 0, sizeof(empty));
            pList->Add(empty);
        }
        ParseModelFaceLine(pLine, &pList->m_pElements[nCount]);
        nCount++;
        pLine = ReadNextModelLine();
    }

    char* pAfter = SkipLeadingWhitespace(pLine);
    pAfter += 7;
    SkipLeadingWhitespace(pAfter);
}
