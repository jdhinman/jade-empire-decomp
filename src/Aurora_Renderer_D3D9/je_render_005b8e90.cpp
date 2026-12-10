// Function: je_render_005b8e90
// Address:  0x005b8e90 (388 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:11:20.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b8e90
/*
 * Notes:
 * ParseFloatArrayStream parses a list of 32-bit floating-point values from the Aurora ASCII/binary model stream into a CAurFloatArray. Parameters: char* pHeaderLine and CAurFloatArray* pOutArray (__cdecl). It parses pHeaderLine with sscanf("%d %c", &nCount, &cModeFlag). When nScanned > 0, it pre-allocates pOutArray via Reserve(nCount) (0x5a1a60) and sets m_nNum = nCount: if nScanned == 1 (ASCII counted list), it reads up to m_nNum lines via ReadNextStreamLine (0x613b50) and scans each float with "%f"; otherwise (binary list), it reads nCount * 4 raw bytes via DispatchReadStreamChunk (0x613bb0), copies them into m_pElement with memcpy, and clears pHeaderLine[0]. When nScanned <= 0 (uncounted list), it reads lines until a whitespace-trimmed line begins with "endlist" (strncmp 0x6b2c80), growing pOutArray exponentially (8, 16, 32...) via operator[] and scanning each float with "%f".
 */

extern "C" int sscanf(const char* pBuf, const char* pFmt, ...);
extern "C" int strncmp(const char* pA, const char* pB, unsigned int nCount);
extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned int nSize);

char* __cdecl ReadNextStreamLine();
char* __cdecl DispatchReadStreamChunk(int nByteCount);

struct CAurFloatArray {
    float* m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Reserve(int nNewCap);
    __forceinline float& operator[](const int& nIndex) {
        while (m_nNum <= nIndex) {
            if (m_nNum == m_nArraySize) {
                Reserve(m_nArraySize ? (m_nArraySize * 2) : 8);
            }
            m_pElement[m_nNum++] = 0.0f;
        }
        return m_pElement[nIndex];
    }
};

inline char* SkipSpacesAndTabs(char* pText) {
    if (pText == 0) {
        return 0;
    }
    while (*pText == ' ' || *pText == '\t') {
        ++pText;
    }
    return pText;
}

inline char* SkipLeadingWhitespace(char* pStr) {
    if (!pStr) {
        return 0;
    }
    char c = *pStr;
    while (c == ' ' || c == '\t') {
        ++pStr;
        c = *pStr;
    }
    return pStr;
}

void __cdecl ParseFloatArrayStream(char* pHeaderLine, CAurFloatArray* pOutArray) {
    int nCount = 0;
    char cModeFlag;
    int nScanned = sscanf(pHeaderLine, "%d %c", &nCount, &cModeFlag);
    if (nScanned > 0) {
        int nSize = nCount;
        pOutArray->Reserve(nSize);
        pOutArray->m_nNum = nSize;
        if (nScanned == 1) {
            for (int i = 0; i < pOutArray->m_nNum; ++i) {
                char* pLine = ReadNextStreamLine();
                if (pLine == 0) {
                    break;
                }
                sscanf(pLine, "%f", &pOutArray->m_pElement[i]);
            }
        } else {
            int nBytes = nCount * 4;
            char* pChunk = DispatchReadStreamChunk(nBytes);
            memcpy(pOutArray->m_pElement, pChunk, nBytes);
            pHeaderLine[0] = 0;
        }
    } else {
        char* pLine = ReadNextStreamLine();
        while (pLine != 0) {
            char* pTrimmed = SkipSpacesAndTabs(pLine);
            if (strncmp(pTrimmed, "endlist", 7) == 0) {
                break;
            }
            sscanf(pLine, "%f", &(*pOutArray)[nCount]);
            ++nCount;
            pLine = ReadNextStreamLine();
        }
        char* pAfter = SkipLeadingWhitespace(pLine);
        SkipSpacesAndTabs(pAfter + 7);
    }
}
