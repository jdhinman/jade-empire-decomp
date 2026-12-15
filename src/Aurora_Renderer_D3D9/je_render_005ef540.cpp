// Function: je_render_005ef540
// Address:  0x005ef540 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:05:21.543Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef540
/*
 * Notes:
 * CAurRenderObject::SetBoundingBox (VA 0x005ef540, 57 bytes) updates a renderer object's axis-aligned bounding box extents (minimum and maximum 3D corners) from two caller-supplied Vector3 references.
 * 
 * Calling convention and layout: __thiscall on CAurRenderObject (this in ECX) accepting two const Vector3& parameters (vMin at [esp+0x4] and vMax at [esp+0x8], callee-cleaned via ret 0x8). Inside CAurRenderObject, the two contiguous 12-byte Vector3 fields occupy offsets +0x394 (m_vBoundsMin: x, y, z) and +0x3a0 (m_vBoundsMax: x, y, z).
 * 
 * Algorithm and side effects:
 * 1. Performs a 12-byte bitwise copy from vMin into m_vBoundsMin (+0x394..+0x39f).
 * 2. Performs a 12-byte bitwise copy from vMax into m_vBoundsMax (+0x3a0..+0x3ab).
 * No floating-point validation, min/max clamping, or dirty-flag updates occur here.
 * 
 * Edge cases and codegen: Both input references are assumed non-null. Under MSVC 7.1 /O2, each 12-byte POD struct copy lowers to three 32-bit integer moves: ESI is saved for the first copy into [ecx+0x394] (via lea eax, [ecx+0x394]), and then ECX is incremented by 0x3a0 so the second 12-byte copy executes directly into [ecx+0..+8] using EAX and EDX before popping ESI and returning with ret 0x8.
 */

#include "je_common.h"

class CAurRenderObject {
public:
    unsigned char m_pad000[0x394];
    Vector3 m_vBoundsMin;            // +0x394
    Vector3 m_vBoundsMax;            // +0x3a0

    void SetBoundingBox(const Vector3& vMin, const Vector3& vMax);
};

void CAurRenderObject::SetBoundingBox(const Vector3& vMin, const Vector3& vMax) {
    m_vBoundsMin = vMin;
    m_vBoundsMax = vMax;
}
