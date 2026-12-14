// Function: je_render_005b9540
// Address:  0x005b9540 (486 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:46:54.229Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b9540
/*
 * Notes:
 * Parses a list of 48-byte model event/key records (SModelEvent: int m_nId at +0x00, Vector m_vPos at +0x04, 32-byte name string at +0x10) from an Aurora MDL stream into a dynamic array (CModelEventArray: m_pData at +0x00, m_nCount at +0x04, m_nCapacity at +0x08).
 * 
 * Parameters:
 * - szLine (char*): header line following the list keyword, optionally specifying an item count and binary-mode indicator.
 * - pArray (CModelEventArray*): destination dynamic array populated with parsed SModelEvent records.
 * 
 * Parsing Modes:
 * - Parses the header line via sscanf(szLine, "%d %c", &nCount, &cMode).
 * - Counted ASCII mode (nParsed == 1): reserves nCount slots via CModelEventArray::Reserve (0x005ab270), sets m_nCount = nCount, and reads up to nCount lines via ReadNextModelLine (0x00613b50), parsing each with "%d %f %f %f %s" (stopping early on EOF).
 * - Binary block mode (nParsed > 1): reserves nCount slots, sets m_nCount = nCount, reads nCount * 0x30 raw bytes via ReadModelBinaryData (0x00613bb0), copies them into m_pData via memcpy, and clears szLine[0] = '\0'.
 * - Uncounted endlist-terminated ASCII mode (nParsed <= 0): reads lines until SkipWhitespace(pLine) starts with "endlist" (strncmp length 7), growing pArray geometrically (initial capacity 8, doubling via Reserve) with default-initialized SModelEvent entries as needed, parsing each line with "%d %f %f %f %s", and skipping past the "endlist" token.
 * 
 * Compiler Codegen Notes:
 * - Typing the 32-byte name storage as int m_nNameData[8] avoids MSVC 7.1's /GS buffer-security cookie insertion for stack-allocated SModelEvent temporaries, matching the exact 0x38-byte stack frame.
 */

#include <stdio.h>
#include <string.h>

extern "C" {
    char* ReadNextModelLine();
    void* ReadModelBinaryData(int nBytes);
}

struct Vector {
    float x;
    float y;
    float z;

    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct SModelEvent {
    int m_nId;
    Vector m_vPos;
    int m_nNameData[8];
};

struct CModelEventArray {
    SModelEvent* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Reserve(int nCap);
};

inline char* SkipWhitespace(char* p) {
    if (!p) {
        return 0;
    }
    while (*p == ' ' || *p == '\t') {
        ++p;
    }
    return p;
}

void ParseModelEventList(char* szLine, CModelEventArray* pArray) {
    int nCount = 0;
    char cMode;
    int nParsed = sscanf(szLine, "%d %c", &nCount, &cMode);

    if (nParsed > 0) {
        int nTotal = nCount;
        pArray->Reserve(nTotal);
        pArray->m_nCount = nTotal;

        if (nParsed == 1) {
            for (int i = 0; i < pArray->m_nCount; ++i) {
                char* pLine = ReadNextModelLine();
                if (!pLine) {
                    break;
                }
                SModelEvent& e = pArray->m_pData[i];
                sscanf(pLine, "%d %f %f %f %s", &e.m_nId, &e.m_vPos.x, &e.m_vPos.y, &e.m_vPos.z, e.m_nNameData);
            }
        } else {
            int nBytes = nCount * sizeof(SModelEvent);
            void* pSrc = ReadModelBinaryData(nBytes);
            memcpy(pArray->m_pData, pSrc, nBytes);
            szLine[0] = '\0';
        }
    } else {
        char* pLine = ReadNextModelLine();
        while (pLine) {
            if (strncmp(SkipWhitespace(pLine), "endlist", 7) == 0) {
                break;
            }
            while (pArray->m_nCount <= nCount) {
                SModelEvent empty;
                if (pArray->m_nCount == pArray->m_nCapacity) {
                    pArray->Reserve(pArray->m_nCapacity ? pArray->m_nCapacity * 2 : 8);
                }
                pArray->m_pData[pArray->m_nCount++] = empty;
            }
            SModelEvent& e = pArray->m_pData[nCount];
            sscanf(pLine, "%d %f %f %f %s", &e.m_nId, &e.m_vPos.x, &e.m_vPos.y, &e.m_vPos.z, e.m_nNameData);
            ++nCount;
            pLine = ReadNextModelLine();
        }
        pLine = SkipWhitespace(pLine);
        SkipWhitespace(pLine + 7);
    }
}
