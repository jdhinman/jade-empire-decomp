// Function: je_render_005beee0
// Address:  0x005beee0 (562 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:37:47.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005beee0
/*
 * Notes:
 * ParseMeshFaceList(char* szLine, CMeshFaceArray* pFaces) parses the face index list section of an Aurora Engine ASCII/hybrid MDL model file into a dynamic array of 32-byte CMeshFace records.
 * 
 * Parameters and key structures:
 * - szLine (char*): remainder of the "faces" directive line immediately following the keyword; may contain an explicit face count ("%d"), an explicit count plus a binary marker character ("%d %c"), or no count (uncounted list terminated by "endlist").
 * - pFaces (CMeshFaceArray*): 12-byte dynamic array header (CMeshFace* m_pData at +0x0, int m_nNum at +0x4, int m_nAllocated at +0x8).
 * - CMeshFace (32 bytes = 0x20 bytes): six int* pointers (m_pVertIndices +0x0, m_pAdjacentFaces +0x4, m_pTexVertIndices0..3 at +0x8..+0x14) pointing into a single 0x48-byte heap block allocated by CMeshFace(), plus m_nSmoothGroup (+0x18) and m_nMatId (+0x1c).
 * 
 * Algorithm and execution paths:
 * 1. Calls sscanf(szLine, "%d %c", &nCount, &cBinaryFlag) with nCount initialized to 0.
 * 2. Counted path (nParsed > 0): calls pFaces->SetSize(nCount) (which invokes Allocate(nCount) and sets m_nNum = nCount).
 *    - If nParsed == 1 (ASCII counted): loops i from 0 to pFaces->m_nNum - 1, reads each line via ReadNextModelLine() (stopping early on EOF/NULL), and parses 8 integers ("%d %d %d %d %d %d %d %d") into m_pVertIndices[0..2], m_nSmoothGroup, m_pTexVertIndices0[0..2], and m_nMatId.
 *    - Otherwise (nParsed >= 2, binary payload): computes nBytes = nCount * 32, reads a raw block via ReadBinaryModelBlock(nBytes), copies it directly into pFaces->m_pData via intrinsic memcpy, and clears szLine[0] = '\0'.
 * 3. Uncounted "endlist" path (nParsed <= 0): repeatedly reads lines until EOF or _strnicmp(SkipLineWhitespace(szNext), "endlist", 7) == 0. For each face line, grows pFaces while m_nNum <= nCount by appending default-constructed CMeshFace() temporaries (doubling capacity from initial 8 via Allocate), parses the 8 face integers into pFaces->m_pData[nCount], and increments nCount. After the loop, advances past leading whitespace and the 7-byte "endlist" token via SkipLineWhitespace(SkipLineWhitespace(szNext) + 7).
 * 
 * Compiler codegen details (MSVC 7.1 /O2 /G7 /EHsc):
 * Constructing the temporary CMeshFace() inside the growth loop creates a single C++ EH unwind state (state 0 -> ~CMeshFace()). Writing SkipLineWhitespace with an explicit early `if (!szText) return 0;` places both whitespace-skipping loops out-of-line behind `jne` branches, matching the exact basic-block layout of the binary.
 */

#include <stdio.h>
#include <string.h>

extern char* __cdecl ReadNextModelLine();
extern void* __cdecl ReadBinaryModelBlock(int nBytes);

struct CMeshFace {
    int* m_pVertIndices;
    int* m_pAdjacentFaces;
    int* m_pTexVertIndices0;
    int* m_pTexVertIndices1;
    int* m_pTexVertIndices2;
    int* m_pTexVertIndices3;
    int m_nSmoothGroup;
    int m_nMatId;

    CMeshFace();
    ~CMeshFace();
    CMeshFace& operator=(const CMeshFace& other);
};

struct CMeshFaceArray {
    CMeshFace* m_pData;
    int m_nNum;
    int m_nAllocated;

    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nNum = nSize;
    }

    void Add(const CMeshFace& item) {
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pData[m_nNum++] = item;
    }
};

static char* SkipLineWhitespace(char* szText) {
    if (!szText) {
        return 0;
    }
    while (*szText == ' ' || *szText == '\t') {
        ++szText;
    }
    return szText;
}

void __cdecl ParseMeshFaceList(char* szLine, CMeshFaceArray* pFaces) {
    int nCount = 0;
    char cBinaryFlag;
    int nParsed = sscanf(szLine, "%d %c", &nCount, &cBinaryFlag);
    if (nParsed > 0) {
        pFaces->SetSize(nCount);
        if (nParsed == 1) {
            for (int i = 0; i < pFaces->m_nNum; ++i) {
                char* szNext = ReadNextModelLine();
                if (!szNext) {
                    break;
                }
                CMeshFace& face = pFaces->m_pData[i];
                sscanf(
                    szNext,
                    "%d %d %d %d %d %d %d %d",
                    &face.m_pVertIndices[0],
                    &face.m_pVertIndices[1],
                    &face.m_pVertIndices[2],
                    &face.m_nSmoothGroup,
                    &face.m_pTexVertIndices0[0],
                    &face.m_pTexVertIndices0[1],
                    &face.m_pTexVertIndices0[2],
                    &face.m_nMatId);
            }
        } else {
            int nBytes = nCount * sizeof(CMeshFace);
            memcpy(pFaces->m_pData, ReadBinaryModelBlock(nBytes), nBytes);
            szLine[0] = '\0';
        }
    } else {
        char* szNext = ReadNextModelLine();
        while (szNext) {
            if (_strnicmp(SkipLineWhitespace(szNext), "endlist", 7) == 0) {
                break;
            }
            while (pFaces->m_nNum <= nCount) {
                pFaces->Add(CMeshFace());
            }
            CMeshFace& face = pFaces->m_pData[nCount];
            sscanf(
                szNext,
                "%d %d %d %d %d %d %d %d",
                &face.m_pVertIndices[0],
                &face.m_pVertIndices[1],
                &face.m_pVertIndices[2],
                &face.m_nSmoothGroup,
                &face.m_pTexVertIndices0[0],
                &face.m_pTexVertIndices0[1],
                &face.m_pTexVertIndices0[2],
                &face.m_nMatId);
            ++nCount;
            szNext = ReadNextModelLine();
        }
        szNext = SkipLineWhitespace(SkipLineWhitespace(szNext) + 7);
    }
}
