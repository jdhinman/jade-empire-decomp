// Function: je_render_005c1940
// Address:  0x005c1940 (1325 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:33:30.929Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1940
/*
 * Notes:
 * Subsystem & Purpose:
 * polyhit / IntersectSegmentPolygon (je_render_005c1940, VA 0x005c1940, 1,325 bytes, 449 instructions) is the 6-argument overload of BioWare Aurora Engine's 3D line-segment vs. convex polygon intersection routine (paired with the 7-argument precomputed-plane overload polyhit at je_render_005c1610). Given an ordered vertex array verts[0..numVerts-1], it accumulates a Newell/triangle-fan face normal across consecutive vertex triples (v[i], v[i+1], v[i+2]), normalizes it, computes the plane equation and segment endpoint signed distances, finds the plane hit point, and verifies point-in-polygon containment across all edges while rejecting degenerate polygons.
 * 
 * Calling Convention & Registers:
 * - __cdecl (caller-cleaned stack, plain ret, 6 32-bit stack arguments): verts (const Vector3*, [esp+0x40] after sub esp,0x38 + push ebp/edi), numVerts (int, [esp+0x44]), pStart (const Vector3*, [esp+0x48]), pEnd (const Vector3*, [esp+0x4c]), pOutPoint (Vector3*, [esp+0x50]), pOutNormal (Vector3*, [esp+0x54]).
 * - Return value: int in EAX (1 if the segment crosses from front to back half-space inside a non-degenerate polygon, 0 otherwise).
 * - Local frame: sub esp, 0x38 (56 bytes, 21 stack slots), saving ebp (numVerts - 2), edi (verts), esi (pEnd), and ebx (degenerateCount).
 * 
 * Struct Layouts, Constants & Math:
 * - Vector3 (12 bytes): float x (+0x00), float y (+0x04), float z (+0x08).
 * - Normal accumulation: sums cross(v[i+1] - v[i], v[i+2] - v[i]) for i in [0, numVerts - 2), then computes len = sqrt(dot(normal, normal)) via inline x87 fsqrt; rejects if len < 1e-6f, otherwise scales by 1.0f / len.
 * - Plane test: planeD = -dot(normal, verts[0]), dist0 = dot(normal, *pStart) + planeD, dist1 = dot(normal, *pEnd) + planeD. Rejects unless dist0 >= 0.0f && dist1 <= 0.0f && dist0 != dist1 (back-face culled).
 * - Intersection point: t = dist0 / (dist0 - dist1), pt = (1.0f - t) * (*pStart) + t * (*pEnd).
 * - Edge containment loop: for i in [0, numVerts) while bInside, edge = verts[(i+1) % numVerts] - verts[i]; increments degenerateCount if dot(edge, edge) < 1e-6f; tests dot(cross(edge, pt - verts[i]), normal) >= 0.0f.
 * 
 * Edge Cases & Invariants:
 * - Returns 0 early if numVerts < 3 (normal stays zero, len < 1e-6f) or if the polygon has fewer than 3 non-degenerate edges (degenerateCount >= numVerts - 2).
 * - Writes *pOutNormal and *pOutPoint only when non-null and the hit succeeds.
 * - Unlike sibling je_render_005c1610, this overload keeps all temporaries on the stack and is fully reentrant.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * - Target compiles under the default /GB (/G6) pass (emitting inc ecx, dec ecx, inc ebx, mov edi,edi, and lea ecx,[ecx+0x0] loop-alignment NOPs) rather than /G7.
 * - Binding const Vector3& v1 = verts[i + 1] and const Vector3& v2 = verts[i + 2] while indexing verts[i] directly matches BOTH MSVC 7.1's 4x-unrolled induction base lea eax,[edi+0x1c] AND the remainder loop base lea eax,[edi+eax*4+0x14] (100% exact across all 4x-unrolled and remainder iterations).
 * - Sequential float accumulation for planeD, dist0, dist1, and pt.y locks exact x87 operand evaluation order, hitting 449/449 instructions (100.00% objdiff).
 */

#include "je_common.h"

extern "C" double __cdecl sqrt(double);

extern "C" int __cdecl IntersectSegmentPolygon(
    const Vector3* verts,
    int numVerts,
    const Vector3* pStart,
    const Vector3* pEnd,
    Vector3* pOutPoint,
    Vector3* pOutNormal)
{
    Vector3 normal;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;

    for (int i = 0; i < numVerts - 2; ++i) {
        const Vector3& v1 = verts[i + 1];
        const Vector3& v2 = verts[i + 2];
        Vector3 e1;
        e1.x = v1.x - verts[i].x;
        e1.y = v1.y - verts[i].y;
        e1.z = v1.z - verts[i].z;
        Vector3 e2;
        e2.x = v2.x - verts[i].x;
        e2.y = v2.y - verts[i].y;
        e2.z = v2.z - verts[i].z;
        normal.x += e1.y * e2.z - e1.z * e2.y;
        normal.y += e1.z * e2.x - e1.x * e2.z;
        normal.z += e1.x * e2.y - e1.y * e2.x;
    }

    float len = (float)sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    if (len < 1e-6f) {
        return 0;
    }
    float invLen = 1.0f / len;
    normal.x *= invLen;
    normal.y *= invLen;
    normal.z *= invLen;

    float dTmp = normal.y * verts[0].y;
    dTmp += normal.z * verts[0].z;
    dTmp += normal.x * verts[0].x;
    float planeD = -dTmp;
    float d0 = normal.x * pStart->x;
    d0 += normal.z * pStart->z;
    d0 += normal.y * pStart->y;
    float dist0 = d0 + planeD;
    float d1 = normal.z * pEnd->z;
    d1 += normal.y * pEnd->y;
    d1 += normal.x * pEnd->x;
    float dist1 = d1 + planeD;

    if (dist0 < 0.0f || dist1 > 0.0f || dist0 == dist1) {
        return 0;
    }

    float t = dist0 / (dist0 - dist1);
    float oneMinusT = 1.0f - t;
    Vector3 pt;
    pt.x = oneMinusT * pStart->x + t * pEnd->x;
    float py = t * pEnd->y;
    py += oneMinusT * pStart->y;
    pt.y = py;
    pt.z = oneMinusT * pStart->z + t * pEnd->z;

    int degenerateCount = 0;
    bool bInside = true;
    for (int i = 0; bInside && i < numVerts; ++i) {
        int next = (i + 1) % numVerts;
        Vector3 edge;
        edge.x = verts[next].x - verts[i].x;
        edge.y = verts[next].y - verts[i].y;
        edge.z = verts[next].z - verts[i].z;
        if (edge.x * edge.x + edge.y * edge.y + edge.z * edge.z < 1e-6f) {
            ++degenerateCount;
        }
        Vector3 toPt;
        toPt.x = pt.x - verts[i].x;
        toPt.y = pt.y - verts[i].y;
        toPt.z = pt.z - verts[i].z;
        Vector3 c;
        c.x = edge.y * toPt.z - edge.z * toPt.y;
        c.y = edge.z * toPt.x - edge.x * toPt.z;
        c.z = edge.x * toPt.y - edge.y * toPt.x;
        bInside = (c.x * normal.x + c.y * normal.y + c.z * normal.z >= 0.0f);
    }

    if (degenerateCount < numVerts - 2) {
        if (bInside) {
            if (pOutNormal) {
                *pOutNormal = normal;
            }
            if (pOutPoint) {
                *pOutPoint = pt;
            }
        }
    } else {
        bInside = false;
    }

    return bInside ? 1 : 0;
}
