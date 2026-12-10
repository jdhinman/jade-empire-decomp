// Function: je_res_0064e090
// Address:  0x0064e090 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:11:48.552Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064e090
/*
 * Notes:
 * CMeshStripper::CountUnvisitedNeighbors counts how many of a triangle's three adjacent neighbor triangles exist (index != -1) and have not yet been marked visited during triangle strip generation.
 * 
 * Parameters: int nTriangleIndex (0-based triangle index into the 24-byte STriangleAdjacency array, ret 4).
 * 
 * Key fields: CMeshStripper::m_pAdjacency (+0x8, flat int array with 6 integers per triangle storing the three neighbor indices at base+0, base+1, base+2) and m_pVisited (+0xC, array of 32-bit visited flags indexed by triangle ID).
 * 
 * Algorithm: Computes base = nTriangleIndex * 6 (via lea edx, [eax+eax*2]; add edx, edx) and evaluates the sum of three ternary predicates ((n != -1 && m_pVisited[n] == 0) ? 1 : 0) for the three neighbor entries, returning the resulting count in [0, 3].
 * 
 * Compiler codegen details: MSVC 7.1 fully unrolls the 3-iteration loop (i = 0..2), folding 0 + (cond0 ? 1 : 0) into eax, shrink-wrapping push ebx / pop ebx locally inside the middle neighbor lookup, and emitting duplicated add eax, ecx; ret 4 tails for the final iteration.
 */

class CMeshStripper {
public:
    int m_nPad0[2];
    int* m_pAdjacency;
    int* m_pVisited;

    int CountUnvisitedNeighbors(int nTriangleIndex);
};

int CMeshStripper::CountUnvisitedNeighbors(int nTriangleIndex) {
    int nCount = 0;
    int nBase = nTriangleIndex * 6;
    for (int i = 0; i < 3; ++i) {
        int n = m_pAdjacency[nBase + i];
        nCount += (n != -1 && m_pVisited[n] == 0) ? 1 : 0;
    }
    return nCount;
}
