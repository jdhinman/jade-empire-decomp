// Function: je_render_005c04f0
// Address:  0x005c04f0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:51:52.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c04f0
/*
 * Notes:
 * Subsystem & Role:
 * SpherePlaneSignedDistance() is a geometric culling helper in Aurora_Renderer_D3D9.cpp. It evaluates the signed clearance between a bounding sphere (center + radius) and a 3D plane (a, b, c, d), used during view-frustum and portal visibility culling.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: __cdecl (caller cleans stack, plain ret, single-precision float result returned on x87 ST(0)).
 * - Parameters:
 *   - pCenter ([esp+0x4]): const Vector3* pointing to sphere center { float x, y, z } at offsets +0x00, +0x04, +0x08.
 *   - fRadius ([esp+0x8]): float sphere radius subtracted from the point-plane distance.
 *   - pPlane ([esp+0xc]): const AuroraPlane* pointing to plane equation { float a, b, c, d } at offsets +0x00, +0x04, +0x08, +0x0c.
 * 
 * Algorithm & Side Effects:
 * Computes the dot product (pCenter->z * pPlane->c + pCenter->y * pPlane->b + pCenter->x * pPlane->a), adds the plane offset pPlane->d, and subtracts fRadius. Pure read-only mathematical helper with no side effects; assumes pCenter and pPlane are non-null and the plane normal (a, b, c) is normalized if Euclidean distance is required.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2, default x87 /Op-) loads pCenter into ECX and pPlane into EAX, accumulates the three products in z, y, x order on the x87 stack using fld/fmul/faddp pairs, and finishes with memory-operand fadd dword ptr [eax+0xc] and fsub dword ptr [esp+0x8], leaving the result in ST(0) with zero stack frame overhead.
 */

#include "je_common.h"

struct AuroraPlane {
    float a;
    float b;
    float c;
    float d;
};

float __cdecl SpherePlaneSignedDistance(const Vector3* pCenter, float fRadius, const AuroraPlane* pPlane) {
    return (pCenter->z * pPlane->c + pCenter->y * pPlane->b + pCenter->x * pPlane->a) + pPlane->d - fRadius;
}
