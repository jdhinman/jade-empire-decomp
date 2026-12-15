// Function: je_render_005c4730
// Address:  0x005c4730 (68 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:24:44.774Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c4730
/*
 * Notes:
 * Subsystem & Role:
 * 3D geometry / walkmesh height helper in Aurora_Renderer_D3D9.cpp (ComputePlaneZAtPoint, __cdecl, 3 const Vector3& arguments, returns float on x87 ST(0)). Given a plane defined by normal vNormal and point vPlanePoint, solves the plane equation for the Z coordinate at the 2D (x, y) location of vQueryPoint.
 * 
 * Parameters & Key Offsets:
 * - vNormal (stack +0x4): Plane normal Vector3 (x at +0x00, y at +0x04, z at +0x08).
 * - vPlanePoint (stack +0x8): Known point lying on the plane (x at +0x00, y at +0x04, z at +0x08).
 * - vQueryPoint (stack +0xC): Query point whose x (+0x00) and y (+0x04) coordinates are projected vertically onto the plane (z is unused).
 * 
 * Algorithm & Side Effects:
 * 1. Guards against vertical planes by checking vNormal.z == 0.0f; returns 0.0f immediately to avoid division by zero.
 * 2. Evaluates z = -((vQueryPoint.y - vPlanePoint.y) * vNormal.y - vPlanePoint.z * vNormal.z + (vQueryPoint.x - vPlanePoint.x) * vNormal.x) / vNormal.z, which is algebraically equivalent to solving N . (Q - P) = 0 for Q.z. Pure math helper with no side effects.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) performs the zero check with fld 0.0f; fld [ecx+8]; fucompp; fnstsw ax; test ah, 0x44; jp, and keeps all intermediate products on the x87 stack using fsubp st(1),st for the Z term and faddp st(1),st for the X term, followed by fdiv [ecx+8] and fchs.
 */

#include "je_common.h"

float ComputePlaneZAtPoint(const Vector3& vNormal, const Vector3& vPlanePoint, const Vector3& vQueryPoint) {
    if (vNormal.z == 0.0f) {
        return 0.0f;
    }
    return -((vQueryPoint.y - vPlanePoint.y) * vNormal.y - vPlanePoint.z * vNormal.z + (vQueryPoint.x - vPlanePoint.x) * vNormal.x) / vNormal.z;
}
