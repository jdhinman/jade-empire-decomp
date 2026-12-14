// Function: je_crt_00430e80
// Address:  0x00430e80 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:08:03.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430e80
/*
 * Notes:
 * Role & Subsystem:
 * CAurTransformNode::TransformLocalZToWorld (VA 0x00430e80, 50 bytes, virtual __thiscall) is a scene/transform-node virtual method shared across three Aurora engine vtables (0x6e18f4, 0x6e464c, 0x6e8e1c) adjacent to the node's local-to-world position and orientation helpers. It converts a single local-space Z coordinate into world space.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CAurTransformNode pointer.
 *   - +0x04 (int32_t m_bUseWorldSpace): non-zero flag indicating coordinates are already expressed in world space.
 *   - +0x20 (Vector3 m_vPosition): local position vector; m_vPosition.z is at +0x28.
 *   - +0x34 (float m_fZOffset): auxiliary local Z offset applied when no parent world transform is bound.
 *   - +0x4C (CAurScenePart* m_pParentPart): optional parent scene part pointer.
 *     - +0x48 (CAurWorldTransform* m_pWorldTransform): parent's cached world transform.
 *       - +0x08 (Vector3 m_vPosition): parent world translation, with world Z at +0x10 (followed by orientation quaternion at +0x14).
 * - fLocalZ ([esp+0x4], float): input local Z coordinate, returned in ST(0) with callee cleanup (ret 0x4).
 * 
 * Algorithm & Edge Cases:
 * 1. If m_bUseWorldSpace is non-zero, returns fLocalZ directly without modification.
 * 2. Otherwise, if m_pParentPart and m_pParentPart->m_pWorldTransform are both non-null, returns fLocalZ + m_pParentPart->m_pWorldTransform->m_vPosition.z.
 * 3. Otherwise (unparented node or missing cached world transform), accumulates m_fZOffset and m_vPosition.z onto fLocalZ and returns the sum.
 * All null-pointer checks short-circuit cleanly with no side effects or memory writes.
 * 
 * Compiler Codegen Notes:
 * Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), separating `fLocalZ += m_fZOffset;` before `return fLocalZ + m_vPosition.z;` preserves the exact x87 load/add order (`fld DWORD PTR [esp+0x4]; fadd DWORD PTR [ecx+0x34]; fadd DWORD PTR [ecx+0x28]; ret 0x4`) rather than loading `[ecx+0x34]` first.
 */

#include "je_common.h"

struct CAurWorldTransform {
    unsigned char m_pad00[0x08];
    Vector3 m_vPosition;
    Quaternion m_qOrientation;
};

struct CAurScenePart {
    unsigned char m_pad00[0x48];
    CAurWorldTransform* m_pWorldTransform;
};

class CAurTransformNode {
public:
    virtual ~CAurTransformNode();
    virtual float TransformLocalZToWorld(float fLocalZ);

    int32_t m_bUseWorldSpace;
    unsigned char m_pad08[0x18];
    Vector3 m_vPosition;
    unsigned char m_pad2C[0x08];
    float m_fZOffset;
    unsigned char m_pad38[0x14];
    CAurScenePart* m_pParentPart;
};

float CAurTransformNode::TransformLocalZToWorld(float fLocalZ) {
    if (m_bUseWorldSpace) {
        return fLocalZ;
    }
    if (m_pParentPart != 0 && m_pParentPart->m_pWorldTransform != 0) {
        return fLocalZ + m_pParentPart->m_pWorldTransform->m_vPosition.z;
    }
    fLocalZ += m_fZOffset;
    return fLocalZ + m_vPosition.z;
}
