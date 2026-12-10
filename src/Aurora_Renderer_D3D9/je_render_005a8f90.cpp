// Function: je_render_005a8f90
// Address:  0x005a8f90 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:25:10.061Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a8f90
/*
 * Notes:
 * CAuroraModelNode::SetOrientation updates a scene-graph model node's orientation quaternion while detaching and re-attaching child nodes that require transform synchronization, returning the updated orientation quaternion by value.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CAuroraModelNode*`, `ecx`):
 *   - `+0x84..+0x93`: `CQuat m_qOrientation` (`w, x, y, z` floats).
 *   - `+0x17c`: `CAuroraChildNode** m_ppChildren` (array of child node pointers).
 *   - `+0x180`: `int32_t m_nChildCount`.
 * - `CAuroraChildNode`:
 *   - `+0xb4`: `uint8_t m_bSyncTransform` (boolean guard controlling whether the child must be detached before and re-attached after orientation updates).
 *   - Methods: `GetLocalTransform(CVector*, CQuat*)` (`0x59e170`), `BeginParentChange(CVector*, CQuat*)` (`0x59d650`), `EndParentChange(CVector*, CQuat*)` (`0x59da60`).
 * - `qOrient` (`CQuat`, `[esp+0x8..0x14]`): new orientation passed by 16-byte value; sret pointer at `[esp+0x4]` (`ret 0x14`).
 * 
 * Algorithm and codegen notes:
 * - Default-constructs stack temporaries `CVector vPos` (`0, 0, 0` at `-0x1c`) and `CQuat qRot` (initialized in `z, y, x, w = 0, 0, 0, 1` order at `-0x10`, matching the exact descending store sequence `[esp+0x24]..[esp+0x18]`).
 * - Iterates `m_ppChildren[0..m_nChildCount-1]`, invoking `GetLocalTransform` and `BeginParentChange` for each child with `m_bSyncTransform != 0`.
 * - Copies `qOrient` into `m_qOrientation`, repeats the child pass calling `GetLocalTransform` and `EndParentChange`, and copies `m_qOrientation` into the caller's hidden sret buffer.
 */

#include "je_common.h"

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CQuat {
    float w;
    float x;
    float y;
    float z;

    CQuat() { z = 0.0f; y = 0.0f; x = 0.0f; w = 1.0f; }
};

class CAuroraChildNode {
public:
    uint8_t m_pad00[0xb4];
    uint8_t m_bSyncTransform;

    void GetLocalTransform(CVector* pPos, CQuat* pRot);
    void BeginParentChange(CVector* pPos, CQuat* pRot);
    void EndParentChange(CVector* pPos, CQuat* pRot);
};

class CAuroraModelNode {
public:
    uint8_t m_pad00[0x84];
    CQuat m_qOrientation;
    uint8_t m_pad94[0xe8];
    CAuroraChildNode** m_ppChildren;
    int32_t m_nChildCount;

    CQuat SetOrientation(CQuat qOrient);
};

CQuat CAuroraModelNode::SetOrientation(CQuat qOrient) {
    CVector vPos;
    CQuat qRot;

    for (int32_t i = 0; i < m_nChildCount; i++) {
        if (m_ppChildren[i]->m_bSyncTransform) {
            m_ppChildren[i]->GetLocalTransform(&vPos, &qRot);
            m_ppChildren[i]->BeginParentChange(&vPos, &qRot);
        }
    }

    m_qOrientation = qOrient;

    for (int32_t i = 0; i < m_nChildCount; i++) {
        if (m_ppChildren[i]->m_bSyncTransform) {
            m_ppChildren[i]->GetLocalTransform(&vPos, &qRot);
            m_ppChildren[i]->EndParentChange(&vPos, &qRot);
        }
    }

    return m_qOrientation;
}
