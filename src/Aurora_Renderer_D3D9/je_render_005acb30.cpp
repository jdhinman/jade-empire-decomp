// Function: je_render_005acb30
// Address:  0x005acb30 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:44:06.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005acb30
/*
 * Notes:
 * Resets the local translation and orientation quaternion of a renderer emitter's associated scene transform node to identity in CRenderEmitter::ResetNodeTransform.
 * 
 * Parameters & Struct Layout:
 * - this (CRenderEmitter* in ECX): int m_nNodeId at offset +0x6c.
 * - SNodeTransform: Vec3 m_vPosition at offset +0x08 (12 bytes), Quat m_qOrientation at offset +0x14 (16 bytes, w-first layout).
 * 
 * Algorithm & Side Effects:
 * - Calls GetTransformNode(m_nNodeId) to look up the associated SNodeTransform*.
 * - If non-null, assigns Vec3(0.0f, 0.0f, 0.0f) to pNode->m_vPosition and Quat(1.0f, 0.0f, 0.0f, 0.0f) to pNode->m_qOrientation.
 * - Does nothing if GetTransformNode returns NULL.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 reserves a 0x10-byte stack frame reused by both temporary constructors (Vec3(0,0,0) and Quat(1,0,0,0)), storing immediate bit patterns (0x00000000 and 0x3f800000) into the stack temporary and copying each dword into the target node struct.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct Quat {
    float w, x, y, z;
    Quat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
};

struct SNodeTransform {
    unsigned char m_pad00[0x8];
    Vec3 m_vPosition;
    Quat m_qOrientation;
};

class CRenderEmitter {
public:
    unsigned char m_pad00[0x6c];
    int m_nNodeId;

    SNodeTransform* GetTransformNode(int nNodeId);
    void ResetNodeTransform();
};

void CRenderEmitter::ResetNodeTransform() {
    SNodeTransform* pNode = GetTransformNode(m_nNodeId);
    if (pNode != NULL) {
        pNode->m_vPosition = Vec3(0.0f, 0.0f, 0.0f);
        pNode->m_qOrientation = Quat(1.0f, 0.0f, 0.0f, 0.0f);
    }
}
