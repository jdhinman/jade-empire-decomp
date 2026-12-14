// Function: je_crt_0042ffb0
// Address:  0x0042ffb0 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:00:43.778Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0042ffb0
/*
 * Notes:
 * CAurMeshNode::GetLocalVertexPosition(int nVertexIndex, Vector3& vOutPosition) const is a mesh-query helper on an Aurora engine scene/mesh node (49 bytes, __thiscall, callee-cleaned 2 stack arguments via ret 0x8).
 * 
 * Parameters & Layout:
 * - this (ECX): CAurMeshNode instance containing m_pMeshInstance at offset +0x4c.
 * - CAurMeshInstance::m_pMesh at offset +0x48 points to the underlying CAurMesh geometry object.
 * - nVertexIndex ([esp+0x4]): zero-based vertex index forwarded to CAurMesh::GetVertexPosition (0x005ab0d0), which indexes the 12-byte Vector3 array at [this->m_pData + 0x124].
 * - vOutPosition ([esp+0x8]): output Vector3 reference receiving the local-space vertex coordinates.
 * 
 * Algorithm & Edge Cases:
 * The method resolves the mesh pointer via an inline null-checked getter (m_pMeshInstance ? m_pMeshInstance->m_pMesh : NULL), invokes CAurMesh::GetVertexPosition(nVertexIndex), and copies all three 32-bit float components (x, y, z) into vOutPosition. Notably, if m_pMeshInstance is NULL, NULL is still passed as ECX to GetVertexPosition without an early guard, so callers must ensure a valid mesh instance is bound. The adjacent sibling method at 0x0042ff60 performs the same lookup and additionally transforms the vertex into world space via virtual slot +0x7c.
 * 
 * Codegen Notes:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oy), the inline GetMesh() produces the test/je/mov/jmp/xor sequence, and the 12-byte Vector3 copy lowers to three dword mov pairs using ECX/EDX/EAX with zero local stack frame.
 */

#include "je_common.h"

class CAurMesh {
public:
    const Vector3& GetVertexPosition(int nVertexIndex) const;
};

struct CAurMeshInstance {
    unsigned char m_pad00[0x48];
    CAurMesh* m_pMesh;
};

class CAurMeshNode {
public:
    unsigned char m_pad00[0x4c];
    CAurMeshInstance* m_pMeshInstance;

    CAurMesh* GetMesh() const {
        if (m_pMeshInstance) {
            return m_pMeshInstance->m_pMesh;
        }
        return 0;
    }

    void GetLocalVertexPosition(int nVertexIndex, Vector3& vOutPosition) const;
};

void CAurMeshNode::GetLocalVertexPosition(int nVertexIndex, Vector3& vOutPosition) const {
    vOutPosition = GetMesh()->GetVertexPosition(nVertexIndex);
}
