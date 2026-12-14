// Function: je_render_005b9370
// Address:  0x005b9370 (453 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:06:03.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b9370
/*
 * Notes:
 * Parses a list of 12-byte model entries (two 32-bit integers and one 32-bit float per element, matching the "%d %d %f" ASCII schema) from the Aurora MDL model stream into a dynamic CModelEntryArray (m_pData at +0x00, m_nCount at +0x04, m_nAlloc at +0x08).
 * 
 * Parameters:
 * - pLine (char*): Current header line of the list section in the model parser buffer.
 * - pArray (CModelEntryArray*): Destination dynamic array to populate.
 * 
 * Algorithm & Modes:
 * 1. Calls sscanf(pLine, "%d %c", &nCount, &cBinaryFlag) to detect fixed-count ASCII, fixed-count binary, or unsized "endlist"-terminated ASCII lists.
 * 2. Fixed-count mode (nParsed > 0): Calls pArray->SetSize(nCount), which allocates storage via Allocate(nCount) and sets m_nCount = nCount.
 *    - If nParsed == 1 (ASCII counted list): loops i from 0 to m_nCount - 1, reading each line via ReadNextModelLine() (stopping early on NULL) and parsing "%d %d %f" into m_pData[i].
 *    - If nParsed > 1 (binary counted list): reads nCount * 12 bytes via ReadBinaryModelData(), copies them into m_pData via rep movsd/movsb memcpy, and clears pLine[0] = '\0'.
 * 3. Unsized mode (nParsed <= 0): Reads lines until NULL or until SkipWhitespace(pCurLine) starts with "endlist" (strncmp length 7). For each line, grows pArray via GetAtGrow(nCount) (doubling capacity from initial 8), parses "%d %d %f", increments nCount, and after loop exit advances past "endlist" and trailing spaces/tabs.
 * 
 * Compiler Codegen Notes:
 * - Passing nCount by const int& to GetAtGrow prevents caching the index in ebx across Allocate(), allowing MSVC 7.1 to hoist empty.m_nFirst into ebp and empty.m_nSecond into ebx.
 * - Explicit SModelEntry::operator= copies fields in forward declaration order (m_nFirst, m_nSecond, m_fWeight), matching the exact hoisted register stores.
 */

#include "je_common.h"
#include <stdio.h>
#include <string.h>

struct SModelEntry {
    int m_nFirst;
    int m_nSecond;
    float m_fWeight;
    SModelEntry& operator=(const SModelEntry& r) {
        m_nFirst = r.m_nFirst;
        m_nSecond = r.m_nSecond;
        m_fWeight = r.m_fWeight;
        return *this;
    }
};

struct CModelEntryArray {
    SModelEntry* m_pData;
    int m_nCount;
    int m_nAlloc;

    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nCount = nSize;
    }

    __forceinline SModelEntry& GetAtGrow(const int& nIndex) {
        SModelEntry empty;
        while (m_nCount <= nIndex) {
            if (m_nCount == m_nAlloc) {
                Allocate(m_nAlloc ? (m_nAlloc * 2) : 8);
            }
            SModelEntry* pDst = &m_pData[m_nCount++];
            if (&empty != pDst) {
                *pDst = empty;
            }
        }
        return m_pData[nIndex];
    }
};

extern char* ReadNextModelLine();
extern void* ReadBinaryModelData(int nBytes);

static char* SkipWhitespace(char* pStr) {
    if (pStr == NULL) return pStr;
    while (*pStr == ' ' || *pStr == '\t') pStr++;
    return pStr;
}

void ParseModelEntryList(char* pLine, CModelEntryArray* pArray) {
    int nCount = 0;
    char cBinaryFlag;
    int nParsed = sscanf(pLine, "%d %c", &nCount, &cBinaryFlag);
    if (nParsed > 0) {
        pArray->SetSize(nCount);
        if (nParsed == 1) {
            for (int i = 0; i < pArray->m_nCount; i++) {
                char* pNextLine = ReadNextModelLine();
                if (pNextLine == NULL) {
                    break;
                }
                SModelEntry* pEntry = &pArray->m_pData[i];
                sscanf(pNextLine, "%d %d %f", &pEntry->m_nFirst, &pEntry->m_nSecond, &pEntry->m_fWeight);
            }
        } else {
            int nBytes = nCount * sizeof(SModelEntry);
            void* pSrc = ReadBinaryModelData(nBytes);
            memcpy(pArray->m_pData, pSrc, nBytes);
            pLine[0] = '\0';
        }
    } else {
        char* pCurLine = ReadNextModelLine();
        while (pCurLine != NULL) {
            if (strncmp(SkipWhitespace(pCurLine), "endlist", 7) == 0) {
                break;
            }
            SModelEntry& rEntry = pArray->GetAtGrow(nCount);
            sscanf(pCurLine, "%d %d %f", &rEntry.m_nFirst, &rEntry.m_nSecond, &rEntry.m_fWeight);
            nCount++;
            pCurLine = ReadNextModelLine();
        }
        pCurLine = SkipWhitespace(SkipWhitespace(pCurLine) + 7);
    }
}
