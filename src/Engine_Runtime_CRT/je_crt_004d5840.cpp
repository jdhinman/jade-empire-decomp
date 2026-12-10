// Function: je_crt_004d5840
// Address:  0x004d5840 (542 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:44:16.252Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d5840
/*
 * Notes:
 * CNWSTrigger::InTrigger(const CVector& vPos) (0x004d5840, 542 bytes) performs a 2D XY point-in-polygon ray-casting test with an axis-aligned bounding-box fast reject for area trigger / encounter polygon volumes in the BioWare Aurora Engine.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CNWSTrigger*): +0x40 m_vGeometry[] (inline CVector vertex array, stride 0xc), +0x98 m_nNumVertices (signed int vertex count), +0x1f48 m_fMinX, +0x1f4c m_fMinY, +0x1f50 m_fMaxX, +0x1f54 m_fMaxY (cached 2D AABB bounds).
 * - vPos (const CVector&): world-space query point; only X (+0x00) and Y (+0x04) are tested.
 * 
 * Algorithm & Side Effects:
 * 1. Fast-rejects points outside [m_fMinX, m_fMaxX] x [m_fMinY, m_fMaxY] by returning 0 immediately.
 * 2. Iterates over each polygon edge (v0 = m_vGeometry[i], v1 = m_vGeometry[(i + 1) % m_nNumVertices]), skipping zero-length 2D edges (v0.x == v1.x && v0.y == v1.y).
 * 3. For non-vertical edges, computes the intersection Y coordinate fY = v0.y - ((v1.y - v0.y) / (v1.x - v0.x)) * (v0.x - vPos.x) along the +Y vertical ray from vPos. If fY > vPos.y, selects either the X-extent interval test (when fabs(dy)/dx <= 1.0f) or the Y-extent interval test otherwise, using half-open endpoint conventions to avoid double-counting shared vertices, incrementing nCrossings on hit.
 * 4. For collinear vertical edges where vPos.x == v0.x == v1.x, increments nCrossings if v1.y > vPos.y || v0.y >= vPos.y.
 * 5. Returns (nCrossings % 2) == 1 (odd-even parity rule; pure read-only query with no side effects).
 * 
 * Modding Hooks:
 * - Modifying the cached AABB bounds (+0x1f48..+0x1f54) or inline vertex coordinates (+0x40) dynamically resizes trigger detection zones in real time.
 */

#include <math.h>

struct CVector {
    float x;
    float y;
    float z;
};

struct CNWSTrigger {
    unsigned char m_pad00[0x40];
    CVector m_vGeometry[7];        // +0x40
    unsigned char m_pad94[0x4];
    int m_nNumVertices;            // +0x98
    unsigned char m_pad9c[0x1eac];
    float m_fMinX;                 // +0x1f48
    float m_fMinY;                 // +0x1f4c
    float m_fMaxX;                 // +0x1f50
    float m_fMaxY;                 // +0x1f54

    int InTrigger(const CVector& vPos);
};

int CNWSTrigger::InTrigger(const CVector& vPos)
{
    if (vPos.x < m_fMinX || vPos.x > m_fMaxX || vPos.y < m_fMinY || vPos.y > m_fMaxY) {
        return 0;
    }

    int nCrossings = 0;
    for (int i = 0; i < m_nNumVertices; i++) {
        int nNext = (i != m_nNumVertices - 1) ? (i + 1) : 0;

        if (m_vGeometry[nNext].x == m_vGeometry[i].x && m_vGeometry[nNext].y == m_vGeometry[i].y) {
            continue;
        }

        if (m_vGeometry[nNext].x != m_vGeometry[i].x) {
            float fSlope = (m_vGeometry[nNext].y - m_vGeometry[i].y) / (m_vGeometry[nNext].x - m_vGeometry[i].x);
            float fY = m_vGeometry[i].y - fSlope * (m_vGeometry[i].x - vPos.x);
            if (fY > vPos.y) {
                if (m_vGeometry[nNext].x != m_vGeometry[i].x && !((float)(fabs(m_vGeometry[nNext].y - m_vGeometry[i].y) / (m_vGeometry[nNext].x - m_vGeometry[i].x)) > 1.0f)) {
                    if (m_vGeometry[nNext].x > m_vGeometry[i].x) {
                        if (vPos.x >= m_vGeometry[i].x && vPos.x < m_vGeometry[nNext].x) {
                            nCrossings++;
                        }
                    } else if (m_vGeometry[i].x > m_vGeometry[nNext].x) {
                        if (vPos.x > m_vGeometry[nNext].x && vPos.x <= m_vGeometry[i].x) {
                            nCrossings++;
                        }
                    }
                } else {
                    if (m_vGeometry[nNext].y > m_vGeometry[i].y) {
                        if (fY >= m_vGeometry[i].y && fY < m_vGeometry[nNext].y) {
                            nCrossings++;
                        }
                    } else if (m_vGeometry[i].y > m_vGeometry[nNext].y) {
                        if (fY > m_vGeometry[nNext].y && fY <= m_vGeometry[i].y) {
                            nCrossings++;
                        }
                    }
                }
            }
        }

        if (m_vGeometry[i].x == vPos.x && m_vGeometry[nNext].x == vPos.x) {
            if (m_vGeometry[nNext].y > vPos.y || m_vGeometry[i].y >= vPos.y) {
                nCrossings++;
            }
        }
    }

    return (nCrossings % 2) == 1;
}
