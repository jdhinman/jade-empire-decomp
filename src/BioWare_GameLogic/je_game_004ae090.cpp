// Function: je_game_004ae090
// Address:  0x004ae090 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:34:37.627Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae090
/*
 * Notes:
 * CAreaDirtyRegion::ExpandBounds merges a 2D integer bounding rectangle into an area object's tracked dirty/update bounds. Using the __thiscall convention with four signed 32-bit stack parameters—nMinX, nMinY, nMaxX, and nMaxY (cleaned via ret 0x10)—the method operates on four consecutive integer fields stored at offsets +0x19C (m_nMinX), +0x1A0 (m_nMinY), +0x1A4 (m_nMaxX), and +0x1A8 (m_nMaxY).
 * 
 * The function first checks whether the existing bounding box is valid (non-empty), defined by the invariant m_nMinX <= m_nMaxX && m_nMinY <= m_nMaxY. If the existing box is valid, it computes the union by updating m_nMinX = min(nMinX, m_nMinX), m_nMinY = min(nMinY, m_nMinY), m_nMaxX = max(nMaxX, m_nMaxX), and m_nMaxY = max(nMaxY, m_nMaxY). If the existing bounds are inverted/uninitialized (m_nMinX > m_nMaxX or m_nMinY > m_nMaxY), it replaces all four fields directly with the incoming parameters.
 * 
 * Under MSVC 7.1 /O2, expressing the union with four ternary min/max assignments inside the valid-bounds branch reproduces the exact register allocation (edx/edi/eax/ebx/esi), early push/pop of esi on the merge path, and duplicate ret 0x10 epilogues.
 */

class CAreaDirtyRegion {
public:
    unsigned char m_pad000[0x19c];
    int m_nMinX;
    int m_nMinY;
    int m_nMaxX;
    int m_nMaxY;

    void ExpandBounds(int nMinX, int nMinY, int nMaxX, int nMaxY);
};

void CAreaDirtyRegion::ExpandBounds(int nMinX, int nMinY, int nMaxX, int nMaxY) {
    if (m_nMinX <= m_nMaxX && m_nMinY <= m_nMaxY) {
        m_nMinX = (nMinX < m_nMinX) ? nMinX : m_nMinX;
        m_nMinY = (nMinY < m_nMinY) ? nMinY : m_nMinY;
        m_nMaxX = (nMaxX > m_nMaxX) ? nMaxX : m_nMaxX;
        m_nMaxY = (nMaxY > m_nMaxY) ? nMaxY : m_nMaxY;
    } else {
        m_nMinX = nMinX;
        m_nMinY = nMinY;
        m_nMaxX = nMaxX;
        m_nMaxY = nMaxY;
    }
}
