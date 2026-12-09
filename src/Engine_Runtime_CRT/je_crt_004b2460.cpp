// Function: je_crt_004b2460
// Address:  0x004b2460 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:07:34.805Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b2460
/*
 * Notes:
 * Member function CHeightMap::SampleAtPosition(const CVector2* pPos) in the terrain/minimap grid subsystem (0x004b2460, 169 bytes, __thiscall, 0x08-byte local frame, 0 branches).
 * 
 * Role and Algorithm:
 * Converts a 2D world-space coordinate pPos (x at +0x00, y at +0x04) into discrete integer grid cell coordinates (nCellX, nCellY) and queries GetCellValue(nCellX, nCellY) (0x004adfd0).
 * 1. Computes normalized vertical offset fNormY = (pPos->y - m_fOriginY) / m_fWorldHeight using m_fOriginY (offset 0x18C) and m_fWorldHeight (offset 0x184).
 * 2. Computes nCellX = (int)floor((double)(((pPos->x - m_fOriginX) / m_fWorldWidth) * m_nGridWidth)) using m_fOriginX (0x188), m_fWorldWidth (0x180), and m_nGridWidth (0x194).
 * 3. Computes vertically flipped nCellY = (int)floor((double)((1.0f - fNormY) * m_nGridHeight)) using m_nGridHeight (0x198), and passes (nCellX, nCellY) to GetCellValue.
 * 
 * Compiler Codegen Notes:
 * Explicitly casting both floor() arguments to double with <math.h> selects the double floor(double) overload (0x006b43f0) directly rather than MSVC's inline float floor(float) wrapper, matching the exact inline x87 control-word truncation (fnstcw/or ah,0xc/fldcw/fistp/fldcw) and mov ecx, [esp+0xc] scheduling.
 */

#include <math.h>

struct CVector2 {
    float x;
    float y;
};

class CHeightMap {
public:
    unsigned char m_pad00[0x180];
    float m_fWorldWidth;
    float m_fWorldHeight;
    float m_fOriginX;
    float m_fOriginY;
    unsigned char m_pad190[0x4];
    int m_nGridWidth;
    int m_nGridHeight;

    int GetCellValue(int nCellX, int nCellY);
    int SampleAtPosition(const CVector2* pPos);
};

int CHeightMap::SampleAtPosition(const CVector2* pPos) {
    float fNormY = (pPos->y - m_fOriginY) / m_fWorldHeight;
    int nCellX = (int)floor((double)(((pPos->x - m_fOriginX) / m_fWorldWidth) * m_nGridWidth));
    int nCellY = (int)floor((double)((1.0f - fNormY) * m_nGridHeight));
    return GetCellValue(nCellX, nCellY);
}
