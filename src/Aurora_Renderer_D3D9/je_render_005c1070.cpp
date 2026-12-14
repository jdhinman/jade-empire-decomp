// Function: je_render_005c1070
// Address:  0x005c1070 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:04:21.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1070
/*
 * Notes:
 * Subsystem & Role:
 * NegateVector4X() is a 4-component math helper in Aurora_Renderer_D3D9.cpp (typically used for quaternion scalar-part negation when stored in (w, x, y, z) order or X-axis reflection of a 4-element vector/plane). It safely supports aliasing where pDst == pSrc by reading all four source floats onto the x87 stack before writing to the destination.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: __cdecl (caller cleans stack, plain ret, void return).
 * - Parameters:
 *   - pDst ([esp+0x4]): Vector4* output receiving { float x, y, z, w } at +0x00, +0x04, +0x08, +0x0c.
 *   - pSrc ([esp+0x8]): const Vector4* input.
 * 
 * Algorithm & Side Effects:
 * Reads pSrc->w, pSrc->z, pSrc->y, and pSrc->x, multiplies the first component (+0x00) by -1.0f, and writes the four components to pDst->x, pDst->y, pDst->z, and pDst->w. Safe for in-place operation (pDst == pSrc); assumes both pointers are non-null.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2, default x87 /Op-) pushes all four floats onto the x87 stack in reverse order (w, z, y, x) so x is on ST(0), switches EAX from pSrc to pDst, multiplies ST(0) by the -1.0f constant via fmul dword ptr ds:<addr> (explicit multiplication by -1.0f rather than unary minus avoids fchs), and pops the four results in forward order (fstp [eax], +0x4, +0x8, +0xc).
 */

#include "je_common.h"

void __cdecl NegateVector4X(Vector4* pDst, const Vector4* pSrc) {
    float w = pSrc->w;
    float z = pSrc->z;
    float y = pSrc->y;
    float x = pSrc->x * -1.0f;
    pDst->x = x;
    pDst->y = y;
    pDst->z = z;
    pDst->w = w;
}
