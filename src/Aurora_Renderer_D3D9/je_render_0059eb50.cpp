// Function: je_render_0059eb50
// Address:  0x0059eb50 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:04:12.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eb50
/*
 * Notes:
 * CAurModelNode::GetBoundingBox (VA 0x0059eb50, 57 bytes) copies a renderer model node's axis-aligned bounding box (minimum and maximum 3D extents) into two caller-supplied Vector3 output references.
 * 
 * Calling convention and layout: __thiscall on CAurModelNode (this in ECX) taking two Vector3& output parameters (vMin at [esp+0x4] and vMax at [esp+0x8], callee-cleaned via ret 0x8). Inside CAurModelNode, the two contiguous 12-byte Vector3 fields reside at offset +0x1a8 (m_vBoundsMin: x, y, z) and offset +0x1b4 (m_vBoundsMax: x, y, z).
 * 
 * Algorithm and side effects:
 * 1. Performs a 12-byte bitwise copy of m_vBoundsMin (+0x1a8..+0x1b3) into vMin.
 * 2. Performs a 12-byte bitwise copy of m_vBoundsMax (+0x1b4..+0x1bf) into vMax.
 * No object state is modified and no floating-point instructions are executed.
 * 
 * Edge cases and codegen: Both output references are assumed valid and non-aliasing with the source node fields. Under MSVC 7.1 /O2, each 12-byte POD struct assignment lowers to three 32-bit integer register moves (saving ESI for the first copy via lea eax, [ecx+0x1a8], then advancing ECX with add ecx, 0x1b4 and reusing EAX/ECX for the second copy before popping ESI and returning with ret 0x8).
 */

#include "je_common.h"

class CAurModelNode {
public:
    unsigned char m_pad000[0x1a8];
    Vector3 m_vBoundsMin;            // +0x1a8
    Vector3 m_vBoundsMax;            // +0x1b4

    void GetBoundingBox(Vector3& vMin, Vector3& vMax) const;
};

void CAurModelNode::GetBoundingBox(Vector3& vMin, Vector3& vMax) const {
    vMin = m_vBoundsMin;
    vMax = m_vBoundsMax;
}
