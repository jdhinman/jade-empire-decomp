// Function: je_res_0064e3d0
// Address:  0x0064e3d0 (477 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T10:07:09.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064e3d0
/*
 * Notes:
 * Turns an ordered list of adjacent faces into a triangle strip. Thiscall, four stack arguments (starting winding flag, face count, face list, 16-bit output), ret 0x10; returns the number of indices written. this+0x4 is the 16-bit index array, three per face. this+0x8 is an array of 24-byte face records: three adjacent face numbers, then three values used as the edge index through which the next face is entered. For each face except the last it finds the edge shared with the next face; if none of the three matches, the edge index ends at 3. The last face uses entering edge + 1 or + 2 depending on winding. The first face writes three vertices. Later faces write one vertex when the exit edge alternates as expected, otherwise two, which inserts a repeated vertex and flips the winding flag an extra time. Names are descriptive guesses. Compiler quirk: stores written in both arms and later merged load with movzx, while a store written once loads with a 16-bit mov.
 */

#include "je_common.h"

struct CTriFace {
    int32_t m_nAdjacent[3];
    int32_t m_nNext[3];
};

class CTriStripBuilder {
public:
    uint8_t m_pad00[0x4];
    uint16_t* m_pIndices;
    CTriFace* m_pFaces;

    int32_t BuildStripIndices(int32_t nEdge, int32_t nFaceCount, int32_t* pFaceList, uint16_t* pOut);
};

int32_t CTriStripBuilder::BuildStripIndices(int32_t nEdge, int32_t nFaceCount, int32_t* pFaceList, uint16_t* pOut) {
    int32_t nOut = 0;
    int32_t bFlip = nEdge;
    nEdge = -1;

    for (int32_t i = 0; i < nFaceCount; ++i) {
        int32_t nFace = pFaceList[i];
        int32_t nExit;

        if (i < nFaceCount - 1) {
            int32_t nNextFace = pFaceList[i + 1];
            for (nExit = 0; nExit < 3; ++nExit) {
                if (m_pFaces[nFace].m_nAdjacent[nExit] == nNextFace) {
                    break;
                }
            }
        } else {
            nExit = (bFlip ? nEdge + 1 : nEdge + 2) % 3;
        }

        if (i == 0) {
            if (bFlip) {
                pOut[0] = m_pIndices[nFace * 3 + (nExit + 2) % 3];
                pOut[1] = m_pIndices[nFace * 3 + nExit % 3];
                pOut[2] = m_pIndices[nFace * 3 + (nExit + 1) % 3];
            } else {
                pOut[0] = m_pIndices[nFace * 3 + (nExit + 2) % 3];
                pOut[1] = m_pIndices[nFace * 3 + (nExit + 1) % 3];
                pOut[2] = m_pIndices[nFace * 3 + nExit % 3];
            }
            nOut = 3;
        } else if (nExit == (bFlip ? nEdge + 1 : nEdge + 2) % 3) {
            pOut[nOut++] = m_pIndices[nFace * 3 + (nEdge + 2) % 3];
        } else {
            if (bFlip) {
                pOut[nOut++] = m_pIndices[nFace * 3 + nEdge % 3];
                pOut[nOut++] = m_pIndices[nFace * 3 + (nEdge + 2) % 3];
            } else {
                pOut[nOut++] = m_pIndices[nFace * 3 + (nEdge + 1) % 3];
                pOut[nOut++] = m_pIndices[nFace * 3 + (nEdge + 2) % 3];
            }
            bFlip = bFlip == 0;
        }

        nEdge = m_pFaces[nFace].m_nNext[nExit];
        bFlip = bFlip == 0;
    }

    return nOut;
}
