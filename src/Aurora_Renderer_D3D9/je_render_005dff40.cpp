// Function: je_render_005dff40
// Address:  0x005dff40 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:59:08.423Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dff40
/*
 * Notes:
 * Role & Subsystem: Orientation setter on an Aurora D3D9 scene/render node (CRenderNode::SetOrientation in Aurora_Renderer_D3D9.cpp) that validates an incoming quaternion for NaN components before storing it and returning the resulting quaternion by value.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, hidden 16-byte UDT return pointer at [esp+0x18], 16-byte CQuaternion passed by value at [esp+0x1C..+0x28]; callee cleans 20 bytes via ret 0x14).
 * - CQuaternion layout: w (+0x00), x (+0x04), y (+0x08), z (+0x0C).
 * - CRenderNode::m_qOrientation at offset +0x88 (16 bytes).
 * 
 * Algorithm & Side Effects:
 * 1. Checks each quaternion component in the order x, y, z, w using the cdecl helper IsFloatNaN (0x005c3ba0, which returns true when !(v > 0.0f) && !(v <= 0.0f)).
 * 2. If any component is NaN, replaces q by invoking CQuaternion::CQuaternion(Vector3 axis, float angle) at 0x005c3010 with the global unit-Z vector at 0x0075d0e4..0x0075d0ec ((0.0f, 0.0f, 1.0f)) and angle 0.0f, producing an identity quaternion (1, 0, 0, 0).
 * 3. Stores the sanitized quaternion into this->m_qOrientation (+0x88) and copies the same four floats into the caller-supplied return buffer.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Protects downstream D3D9 matrix/transform math from NaN propagation by falling back to identity orientation.
 * - MSVC 7.1 (/O2) constructs the fallback CQuaternion directly into the parameter stack slot (&q) while keeping the four quaternion floats live in callee-saved registers (ESI=w, EDI=x, EBP=y, EBX=z) and spilling this to [esp+0x10].
 */

#include "je_common.h"

extern "C" bool IsFloatNaN(float value);
extern Vector3 g_vDefaultAxisZ;

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion(Vector3 axis, float angle);
};

class CRenderNode {
public:
    unsigned char m_pad00[0x88];
    CQuaternion m_qOrientation;

    CQuaternion SetOrientation(CQuaternion q);
};

CQuaternion CRenderNode::SetOrientation(CQuaternion q) {
    if (IsFloatNaN(q.x) || IsFloatNaN(q.y) || IsFloatNaN(q.z) || IsFloatNaN(q.w)) {
        q = CQuaternion(g_vDefaultAxisZ, 0.0f);
    }
    m_qOrientation = q;
    return m_qOrientation;
}
