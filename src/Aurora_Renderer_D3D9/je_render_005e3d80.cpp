// Function: je_render_005e3d80
// Address:  0x005e3d80 (463 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:23:39.696Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e3d80
/*
 * Notes:
 * Performs double-dispatch geometric collision testing between two CCollisionVolume instances in the Aurora renderer/physics subsystem (Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (CCollisionVolume* pOther, const Matrix4* pThisTransform, const Matrix4* pOtherTransform), returning int (non-zero on intersection; ret 0xc).
 * - CCollisionVolume: CCollisionNode* m_pNode at +0x04; CCollisionNode::GetShapeDesc() (0x59d050) returns SCollisionShapeDesc* whose uint32_t m_dwShapeType is at +0x00.
 * - Shape type globals: g_dwShapeTypeBox (0x706288 = 0x6001), g_dwShapeTypeCylinder (0x70628c = 0xa001), g_dwShapeTypeMesh (0x706290 = 0x22001).
 * 
 * Algorithm & Dispatch Matrix:
 * 1. Returns 0 immediately if pOther == NULL.
 * 2. Queries this->m_pNode->GetShapeDesc()->m_dwShapeType and pOther->m_pNode->GetShapeDesc()->m_dwShapeType through a nested if/else-if chain.
 * 3. Dispatches to the appropriate symmetric pairwise intersection helper (swapping argument pairs when the first shape has higher precedence):
 *    - Box vs Box -> IntersectBoxBox (0x5e1ea0)
 *    - Box vs Cylinder / Cylinder vs Box -> IntersectBoxCylinder (0x5e2b10)
 *    - Box vs Mesh / Mesh vs Box -> IntersectBoxMesh (0x5e3b80)
 *    - Cylinder vs Cylinder -> IntersectCylinderCylinder (0x5e2c10)
 *    - Cylinder vs Mesh / Mesh vs Cylinder -> IntersectCylinderMesh (0x5e3c80)
 *    - Mesh vs Mesh / unsupported pairs -> returns 0.
 */

#include "je_common.h"

struct SCollisionShapeDesc {
    uint32_t m_dwShapeType;
};

struct CCollisionNode {
    SCollisionShapeDesc* GetShapeDesc();
};

class CCollisionVolume {
public:
    unsigned char m_pad00[0x4];
    CCollisionNode* m_pNode;

    int TestIntersection(CCollisionVolume* pOther, const Matrix4* pThisTransform, const Matrix4* pOtherTransform);
};

extern uint32_t g_dwShapeTypeBox;
extern uint32_t g_dwShapeTypeCylinder;
extern uint32_t g_dwShapeTypeMesh;

extern int IntersectBoxBox(CCollisionVolume* pA, const Matrix4* pMatA, CCollisionVolume* pB, const Matrix4* pMatB);
extern int IntersectBoxCylinder(CCollisionVolume* pA, const Matrix4* pMatA, CCollisionVolume* pB, const Matrix4* pMatB);
extern int IntersectBoxMesh(CCollisionVolume* pA, const Matrix4* pMatA, CCollisionVolume* pB, const Matrix4* pMatB);
extern int IntersectCylinderCylinder(CCollisionVolume* pA, const Matrix4* pMatA, CCollisionVolume* pB, const Matrix4* pMatB);
extern int IntersectCylinderMesh(CCollisionVolume* pA, const Matrix4* pMatA, CCollisionVolume* pB, const Matrix4* pMatB);

int CCollisionVolume::TestIntersection(CCollisionVolume* pOther, const Matrix4* pThisTransform, const Matrix4* pOtherTransform) {
    int bResult = 0;
    if (pOther == NULL) {
        return 0;
    }
    if (m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeBox) {
        if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeBox) {
            bResult = IntersectBoxBox(this, pThisTransform, pOther, pOtherTransform);
        } else if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeCylinder) {
            bResult = IntersectBoxCylinder(this, pThisTransform, pOther, pOtherTransform);
        } else if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeMesh) {
            bResult = IntersectBoxMesh(this, pThisTransform, pOther, pOtherTransform);
        }
    } else if (m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeCylinder) {
        if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeBox) {
            bResult = IntersectBoxCylinder(pOther, pOtherTransform, this, pThisTransform);
        } else if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeCylinder) {
            bResult = IntersectCylinderCylinder(this, pThisTransform, pOther, pOtherTransform);
        } else if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeMesh) {
            bResult = IntersectCylinderMesh(this, pThisTransform, pOther, pOtherTransform);
        }
    } else if (m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeMesh) {
        if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeBox) {
            bResult = IntersectBoxMesh(pOther, pOtherTransform, this, pThisTransform);
        } else if (pOther->m_pNode->GetShapeDesc()->m_dwShapeType == g_dwShapeTypeCylinder) {
            bResult = IntersectCylinderMesh(pOther, pOtherTransform, this, pThisTransform);
        }
    }
    return bResult;
}
