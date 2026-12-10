// Function: je_ai_00476040
// Address:  0x00476040 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:52:29.220Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476040
/*
 * Notes:
 * CHexPathGrid::GetVertexOfCell (AI_Pathing_WalkMesh.cpp, 0x00476040, 276 bytes) computes the 3D world position of one of the six corner vertices of a hexagonal navigation grid cell.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CHexPathGrid* navigation grid object:
 *   - +0x1C: m_fRadius (float) full vertex radius along the vertical (+/-Y) axis (used by vertices 0 and 3).
 *   - +0x20: m_fHalfRadius (float) half-radius vertical (+/-Y) offset for diagonal hex corners (vertices 1, 2, 4, 5).
 *   - +0x24: m_fHalfWidth (float) horizontal (+/-X) half-width offset for diagonal hex corners (vertices 1, 2, 4, 5).
 * - nCellIdx (int32_t): grid cell index passed to GetCellCenter(nCellIdx).
 * - nVertexIdx (int32_t): corner index in [0..5] ordered clockwise starting at the top vertex (+Y):
 *   - 0: (0, +m_fRadius)
 *   - 1: (+m_fHalfWidth, +m_fHalfRadius)
 *   - 2: (+m_fHalfWidth, -m_fHalfRadius)
 *   - 3: (0, -m_fRadius)
 *   - 4: (-m_fHalfWidth, -m_fHalfRadius)
 *   - 5: (-m_fHalfWidth, +m_fHalfRadius)
 * 
 * Algorithm & Edge Cases:
 * Retrieves the cell's center position via GetCellCenter(nCellIdx), then dispatches through a 6-entry jump table on nVertexIdx to offset vPos.x and vPos.y while keeping vPos.z untouched. In the default branch, if nVertexIdx >= 6, triggers g_pExoBase->m_pDebug->AssertFailed(0x254, ".\\pathfind.cpp", "Bad Vertex in GetVertexOfCell"); negative indices fall through without asserting and return the unmodified cell center.
 * 
 * Compiler Codegen Notes:
 * Declaring CFloatVec3 vPos prior to assigning vPos = GetCellCenter(nCellIdx) causes MSVC 7.1 (/O2) to allocate a 0x18-byte stack frame (holding both the sret temporary and vPos), copy x/y to stack slots while caching unmodified z in edi, and emit a dense 6-entry switch jump table at 0x0047613C.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
};

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CHexPathGrid {
public:
    uint8_t m_pad00[0x1C];
    float m_fRadius;
    float m_fHalfRadius;
    float m_fHalfWidth;

    CFloatVec3 GetCellCenter(int32_t nCellIdx);
    CFloatVec3 GetVertexOfCell(int32_t nCellIdx, int32_t nVertexIdx);
};

CFloatVec3 CHexPathGrid::GetVertexOfCell(int32_t nCellIdx, int32_t nVertexIdx) {
    CFloatVec3 vPos;
    vPos = GetCellCenter(nCellIdx);
    switch (nVertexIdx) {
        case 0:
            vPos.y += m_fRadius;
            break;
        case 1:
            vPos.x += m_fHalfWidth;
            vPos.y += m_fHalfRadius;
            break;
        case 2:
            vPos.x += m_fHalfWidth;
            vPos.y -= m_fHalfRadius;
            break;
        case 3:
            vPos.y -= m_fRadius;
            break;
        case 4:
            vPos.x -= m_fHalfWidth;
            vPos.y -= m_fHalfRadius;
            break;
        case 5:
            vPos.x -= m_fHalfWidth;
            vPos.y += m_fHalfRadius;
            break;
        default:
            if (nVertexIdx >= 6) {
                g_pExoBase->m_pDebug->AssertFailed(0x254, ".\\pathfind.cpp", "Bad Vertex in GetVertexOfCell");
            }
            break;
    }
    return vPos;
}
