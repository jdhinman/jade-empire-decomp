// Function: je_anim_004fe440
// Address:  0x004fe440 (522 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:50:36.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe440
/*
 * Notes:
 * Purpose: Performs a 2D point-in-polygon containment test on the XY plane using an upward vertical ray (+Y) from the query point, preceded by an axis-aligned bounding-box (AABB) fast-reject check. Returns 1 if the number of edge crossings is odd ((crossings % 2) == 1), otherwise 0.
 * 
 * Struct layout (this / ecx):
 * - +0x00 (4 B): unknown header/vtable/flags field (unused in this method)
 * - +0x04 (4 B): Vector3* m_vertices — contiguous array of 12-byte 3D vertices (only .x at +0x0 and .y at +0x4 are read)
 * - +0x08 (4 B): int m_numVertices — signed vertex count
 * - +0x0C (4 B): float m_minX — AABB minimum X
 * - +0x10 (4 B): float m_maxX — AABB maximum X
 * - +0x14 (4 B): float m_minY — AABB minimum Y
 * - +0x18 (4 B): float m_maxY — AABB maximum Y
 * 
 * ABI & Codegen Rationale:
 * - __thiscall member function taking const Vector3& pt on the stack (callee cleanup ret 0x4) and returning int (4-byte boolean result via signed modulo-2 and neg/sbb/add).
 * - Hoisting Vector3* vertices = m_vertices before the loop places the +0x04 load prior to callee-saved register pushes and spills it to [esp+0x10] before the m_numVertices <= 0 guard.
 * - Computing slope in double precision while evaluating fabsf(v2.y - v1.y) / (v2.x - v1.x) > 1.0f in float precision prevents MSVC 2003 from CSE-spilling (v2.x - v1.x) into an extra stack slot, preserving the 1-slot push ecx prologue and reusing the dead stack argument slot [esp+0x18] for yIntersect.
 * 
 * Edge Cases & Quirks:
 * - Degenerate zero-length 2D edges (v2.x == v1.x && v2.y == v1.y) are skipped.
 * - Steepness test computes fabsf(dy) / dx > 1.0f without taking fabsf of the denominator dx, so edges with v2.x < v1.x yield a negative ratio and always fall into the X-interval branch.
 * - Half-open intervals [v1, v2) avoid double-counting shared vertices along non-vertical edges, and collinear vertical edges (v1.x == pt.x && v2.x == pt.x) count a crossing when v2.y > pt.y || v1.y >= pt.y.
 */

#include "je_common.h"
#include <math.h>

struct Polygon2D {
    uint32_t m_unk00;
    Vector3* m_vertices;
    int m_numVertices;
    float m_minX;
    float m_maxX;
    float m_minY;
    float m_maxY;

    int sub_004fe440(const Vector3& pt);
};

int Polygon2D::sub_004fe440(const Vector3& pt) {
    if (pt.x < m_minX || pt.x > m_maxX || pt.y < m_minY || pt.y > m_maxY) {
        return 0;
    }

    Vector3* vertices = m_vertices;
    int crossings = 0;
    for (int i = 0; i < m_numVertices; ++i) {
        int next = (i != m_numVertices - 1) ? i + 1 : 0;
        const Vector3& v1 = vertices[i];
        const Vector3& v2 = vertices[next];

        if (v2.x == v1.x && v2.y == v1.y) {
            continue;
        }

        if (v2.x != v1.x) {
            double slope = ((double)v2.y - (double)v1.y) / ((double)v2.x - (double)v1.x);
            float yIntersect = (float)(v1.y - slope * (v1.x - pt.x));
            if (yIntersect > pt.y) {
                if (v2.x == v1.x || fabsf(v2.y - v1.y) / (v2.x - v1.x) > 1.0f) {
                    if (v2.y > v1.y) {
                        if (yIntersect >= v1.y && yIntersect < v2.y) {
                            ++crossings;
                        }
                    } else if (v1.y > v2.y) {
                        if (yIntersect > v2.y && yIntersect <= v1.y) {
                            ++crossings;
                        }
                    }
                } else {
                    if (v2.x > v1.x) {
                        if (pt.x >= v1.x && pt.x < v2.x) {
                            ++crossings;
                        }
                    } else if (v1.x > v2.x) {
                        if (pt.x > v2.x && pt.x <= v1.x) {
                            ++crossings;
                        }
                    }
                }
            }
        }

        if (v1.x == pt.x && v2.x == pt.x && (v2.y > pt.y || v1.y >= pt.y)) {
            ++crossings;
        }
    }

    return (crossings % 2) == 1;
}
