// Function: je_res_0064eb90
// Address:  0x0064eb90 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:12:56.283Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064eb90
/*
 * Notes:
 * ConvertTriStripToTriList unpacks a 16-bit indexed triangle strip into a non-degenerate indexed triangle list while alternating winding order on odd triangles.
 * 
 * Parameters: unsigned int nStripCount (number of indices in the strip), const unsigned short* pStripIndices (input strip buffer), and unsigned short* pOutList (destination triangle list buffer; __cdecl, returns output index count in eax).
 * 
 * Algorithm: Seeds a sliding 3-vertex window with nV1 = pStripIndices[0] and nV2 = pStripIndices[1], initializing nOutCount = 0. Loops unsigned i from 2 while i < nStripCount: shifts the window (nV0 = nV1, nV1 = nV2, nV2 = pStripIndices[i]), skips degenerate triangles where any two vertices match (nV0 == nV1 || nV1 == nV2 || nV2 == nV0), and emits either (nV1, nV0, nV2) when i is odd or (nV0, nV1, nV2) when i is even into pOutList, advancing nOutCount by 3 per valid triangle.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) keeps the three 16-bit vertex indices live in bp, si, and di, tests parity with test dl, 1, and uses add eax, 1 / add edx, 1 for loop and counter increments.
 */

extern "C" unsigned int ConvertTriStripToTriList(unsigned int nStripCount, const unsigned short* pStripIndices, unsigned short* pOutList) {
    unsigned short nV0;
    unsigned short nV1 = pStripIndices[0];
    unsigned short nV2 = pStripIndices[1];
    unsigned int nOutCount = 0;
    unsigned int i;
    for (i = 2; i < nStripCount; ++i) {
        nV0 = nV1;
        nV1 = nV2;
        nV2 = pStripIndices[i];
        if (nV0 != nV1 && nV1 != nV2 && nV2 != nV0) {
            if (i & 1) {
                pOutList[nOutCount++] = nV1;
                pOutList[nOutCount++] = nV0;
                pOutList[nOutCount++] = nV2;
            } else {
                pOutList[nOutCount++] = nV0;
                pOutList[nOutCount++] = nV1;
                pOutList[nOutCount++] = nV2;
            }
        }
    }
    return nOutCount;
}
