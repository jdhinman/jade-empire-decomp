// Function: je_crt_0040fac0
// Address:  0x0040fac0 (1398 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:33:43.440Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040fac0
/*
 * Notes:
 * Engine Subsystem & Purpose: CArea::NoPlaceablesOnLine (VA 0x0040fac0, 1398 bytes, 363 x86 instructions) in the BioWare Aurora/Jade Empire area collision subsystem tests whether a swept 3D line segment (with radius fRadius) from *pStart to *pEnd is unobstructed by any CArtPlaceable collision mesh in the area, optionally recording the closest hit in CWalkHitInfo and flagging transparent placeables for camera occlusion.
 * 
 * Calling Convention & Registers: __thiscall with CArea* this in ecx (saved to [esp+0x78]), six stack arguments (pStart, pEnd, fRadius, pOutHit, bMarkTransparent, nIgnoreObjectId; callee cleans 0x18 bytes via ret 0x18), and returns int in eax (1 = clear / no collision, 0 = obstructed). Local frame is 0x140 bytes with ebx/ebp/esi/edi callee-saved; ebp holds pStart, ebx holds CArtPlaceable*, esi holds &pPlaceable->m_vPosition.
 * 
 * Struct Layouts & Callees: Iterates area object type 9 (CArtPlaceable) via CArea::GetFirstObjectInArea (0x004ad810) and CArea::GetNextObjectInArea (0x004ad850), downcasting via CGameObject::AsCArtPlaceable (vtable +0x3c, slot 15). Key CArtPlaceable fields: m_nObjectId (+0x08), m_vPosition (+0x44), m_VisualObject (+0x234, CAurObject::GetNode at vtable +0x0c, CAurModelNode::GetOrientation at vtable +0xb0), m_pMesh (+0x290, CArtPlaceableMesh* with state array m_pStates +0x00 of 0xc4-byte CPlaceableMeshState entries containing m_vPosition +0x20 and m_qOrientation +0x38, m_nStateCount +0x04, m_nActiveState +0x08), m_bCanBeTransparent (+0x500), and m_bMarkTransparent (+0x504). Broadphase calls GetMeshRadius (0x00403090, skips if <= 1e-6f), GetMeshLocalCenter (0x00403030), sphere-segment quadratic test with +0.1f margin, GetMeshBoundingBoxLocal (0x00402ff0), quaternion-to-3x3 conversion (0x005c3eb0), AABB transform (0x005c0520), and IntersectSegmentBoundingBox (0x0040f6e0). Narrowphase constructs CWalkHitInfo (0x6c bytes, ctor 0x0040eba0; m_vHitPos +0x08, m_nObjectId +0x50, m_nField58 +0x58, m_fDistSq +0x5c, m_nField60 +0x60) and calls CArtPlaceableMesh::LineSegmentIntersection (0x00402f30) with Z bounds padded by +/- (fRadius + 0.2f).
 * 
 * Edge Cases & Invariants: Skips objects failing AsCArtPlaceable(), null m_pMesh, matching nIgnoreObjectId, or degenerate bounding radius <= 1e-6f. Handles zero-length segments (fSegLenSq == 0.0f) by checking fC <= 0.0f. If pOutHit is NULL, returns 0 immediately upon the first hit closer than 9999999.0f; otherwise tracks the closest hit across all placeables while still marking all hit transparent-capable placeables.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc, BioWare's Vector default constructor zero-initializes (x, y, z) to 0.0f. Declaring vToStart before vSegDir(*pEnd - *pStart) with a zero-initializing default constructor creates C2 field sub-symbols for vToStart.y/z prior to vSegDir.y/z before DSE removes the dead zero-stores to non-address-taken vToStart. Consequently, MSVC 7.1's SymCmp commutative multiply canonicalizer consistently orders vSegDir.x/y/z ahead of vToStart.x/y/z in CVector3Dot(vSegDir, vToStart), allowing fld [esp+0x28] to schedule above mov [esp+0x34],eax and achieving a 363/363 (100%) byte-identical match.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3& operator+=(const CVector3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
};

inline CVector3 operator-(const CVector3& a, const CVector3& b) {
    return CVector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline float CVector3Dot(const CVector3& a, const CVector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;
};

struct CMatrix3x3 {
    float m[9];
};

struct CQuatOrientation : public CQuaternion {
    void ToCMatrix3x3(CMatrix3x3* pOut);
};

struct CWalkHitInfo {
    int m_nField00;
    int m_nField04;
    CVector3 m_vHitPos;     // +0x08
    int m_nPad14[15];     // +0x14 .. +0x4c
    uint32_t m_nObjectId; // +0x50
    int m_nField54;       // +0x54
    int m_nField58;       // +0x58
    float m_fDistSq;      // +0x5c
    int m_nField60;       // +0x60
    int m_nField64;       // +0x64
    int m_nField68;       // +0x68

    CWalkHitInfo();
}; // size 0x6c

extern "C" void __cdecl TransformBoundingBox(const CMatrix3x3* pMat, const CVector3* pInMin, const CVector3* pInMax, CVector3* pOutMin, CVector3* pOutMax);
extern "C" bool __cdecl IntersectSegmentBoundingBox(const CVector3* pStart, const CVector3* pEnd, float fRadius, const CVector3* pBoxMin, const CVector3* pBoxMax);

struct CPlaceableMeshState {
    uint8_t m_pad00[0x20];
    CVector3 m_vPosition;       // +0x20
    uint8_t m_pad2C[0x0c];
    CQuaternion m_qOrientation;// +0x38
    uint8_t m_pad48[0x7c];
}; // size 0xc4

struct CArtPlaceableMesh {
    CPlaceableMeshState* m_pStates; // +0x00
    int m_nStateCount;              // +0x04
    int m_nActiveState;             // +0x08

    void GetMeshRadius(float* pOutRadius);
    void GetMeshLocalCenter(CVector3* pOutCenter);
    int GetMeshBoundingBoxLocal(CVector3* pOutMin, CVector3* pOutMax);
    int LineSegmentIntersection(const CVector3* pStart, const CVector3* pEnd, float* pMinZ, float* pMaxZ, float* pRadius, CWalkHitInfo* pOutHit);

    __forceinline void SetPosition(const CVector3& vPos) {
        if (m_nActiveState >= 0 && m_nActiveState < m_nStateCount) {
            m_pStates[m_nActiveState].m_vPosition = vPos;
        }
    }

    __forceinline void SetOrientation(const CQuaternion& qRot) {
        if (m_nActiveState >= 0 && m_nActiveState < m_nStateCount) {
            m_pStates[m_nActiveState].m_qOrientation = qRot;
        }
    }
};

struct CAurModelNode {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual void VFunc0F();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc1A();
    virtual void VFunc1B();
    virtual void VFunc1C();
    virtual void VFunc1D();
    virtual void VFunc1E();
    virtual void VFunc1F();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc2A();
    virtual void VFunc2B();
    virtual void GetOrientation(CQuatOrientation* pOutRot); // vtable +0xb0 (slot 44)
};

struct CAurObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual CAurModelNode* GetNode(int nNodeId); // vtable +0x0c (slot 3)
};

struct CArtPlaceable {
    uint32_t m_nPad00[2];
    uint32_t m_nObjectId;           // +0x08
    uint8_t m_pad0C[0x38];
    CVector3 m_vPosition;             // +0x44
    uint8_t m_pad50[0x1e4];
    CAurObject m_VisualObject;      // +0x234
    uint8_t m_pad238[0x58];
    CArtPlaceableMesh* m_pMesh;     // +0x290
    uint8_t m_pad294[0x26c];
    int m_bCanBeTransparent;        // +0x500
    int m_bMarkTransparent;         // +0x504
};

struct CGameObject {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc0A();
    virtual void VFunc0B();
    virtual void VFunc0C();
    virtual void VFunc0D();
    virtual void VFunc0E();
    virtual CArtPlaceable* AsCArtPlaceable(); // vtable +0x3c (slot 15)
};

class CArea {
public:
    CGameObject* GetFirstObjectInArea(int nObjType, int* pIterHandle);
    CGameObject* GetNextObjectInArea(int nObjType, int* pIterHandle);

    int NoPlaceablesOnLine(CVector3* pStart, CVector3* pEnd, float fRadius, CWalkHitInfo* pOutHit, int bMarkTransparent, uint32_t nIgnoreObjectId);
};

int CArea::NoPlaceablesOnLine(CVector3* pStart, CVector3* pEnd, float fRadius, CWalkHitInfo* pOutHit, int bMarkTransparent, uint32_t nIgnoreObjectId) {
    int bClear = 1;
    float fClosestDistSq = 9999999.0f;

    CVector3 vToStart;
    CVector3 vSegDir(*pEnd - *pStart);
    float fProj;
    float fSegLenSq = CVector3Dot(vSegDir, vSegDir);

    CVector3 vLocalBoxMin;
    CVector3 vLocalBoxMax;
    CVector3 vSphereCenter;
    CVector3 vBoxMin;
    CVector3 vBoxMax;

    int nIterHandle;
    for (CGameObject* pObj = GetFirstObjectInArea(9, &nIterHandle); pObj != NULL; pObj = GetNextObjectInArea(9, &nIterHandle)) {
        CArtPlaceable* pPlaceable = pObj->AsCArtPlaceable();
        if (pPlaceable == NULL) {
            continue;
        }
        if (pPlaceable->m_pMesh == NULL) {
            continue;
        }
        if (pPlaceable->m_nObjectId == nIgnoreObjectId) {
            continue;
        }

        float fSphereRadius;
        pPlaceable->m_pMesh->GetMeshRadius(&fSphereRadius);
        if (!(fSphereRadius > 1e-6f)) {
            continue;
        }

        pPlaceable->m_pMesh->GetMeshLocalCenter(&vSphereCenter);
        vSphereCenter += pPlaceable->m_vPosition;

        vToStart = *pStart - vSphereCenter;
        fProj = CVector3Dot(vSegDir, vToStart);
        fSphereRadius = fSphereRadius + fRadius + 0.1f;
        float fC = CVector3Dot(vToStart, vToStart) - fSphereRadius * fSphereRadius;
        if (!((fSegLenSq != 0.0f) ? (fProj * fProj >= fC * fSegLenSq) : (fC <= 0.0f))) {
            continue;
        }

        pPlaceable->m_pMesh->SetPosition(pPlaceable->m_vPosition);
        CQuatOrientation qRot1;
        pPlaceable->m_VisualObject.GetNode(0xff)->GetOrientation(&qRot1);
        pPlaceable->m_pMesh->SetOrientation(qRot1);

        CArtPlaceableMesh* pMesh = pPlaceable->m_pMesh;
        if (!pMesh->GetMeshBoundingBoxLocal(&vLocalBoxMin, &vLocalBoxMax)) {
            continue;
        }

        CQuatOrientation qRot2;
        pPlaceable->m_VisualObject.GetNode(0xff)->GetOrientation(&qRot2);
        CMatrix3x3 mRotMat;
        qRot2.ToCMatrix3x3(&mRotMat);
        TransformBoundingBox(&mRotMat, &vLocalBoxMin, &vLocalBoxMax, &vBoxMin, &vBoxMax);

        vBoxMin += pPlaceable->m_vPosition;
        vBoxMax += pPlaceable->m_vPosition;
        if (!IntersectSegmentBoundingBox(pStart, pEnd, fRadius, &vBoxMin, &vBoxMax)) {
            continue;
        }

        CWalkHitInfo localHit;
        if (pOutHit != NULL) {
            localHit.m_nField60 = pOutHit->m_nField60;
            localHit.m_nField58 = pOutHit->m_nField58;
        }

        float fMinZ = ((pStart->z < pEnd->z) ? pStart->z : pEnd->z) - fRadius - 0.2f;
        float fMaxZ = ((pStart->z > pEnd->z) ? pStart->z : pEnd->z) + fRadius + 0.2f;
        CArtPlaceableMesh* pMesh2 = pPlaceable->m_pMesh;
        if (pMesh2->LineSegmentIntersection(pStart, pEnd, &fMinZ, &fMaxZ, &fRadius, &localHit) != 0) {
            continue;
        }

        bClear = 0;
        CVector3 vHitPos = localHit.m_vHitPos;
        float fDx = vHitPos.x - pStart->x;
        float fDy = vHitPos.y - pStart->y;
        float fDz = vHitPos.z - pStart->z;
        float fDistSq = fDz * fDz + fDy * fDy + fDx * fDx;

        if (bMarkTransparent != 0 && pPlaceable->m_bCanBeTransparent != 0) {
            pPlaceable->m_bMarkTransparent = 1;
        }

        if (fDistSq < fClosestDistSq) {
            fClosestDistSq = fDistSq;
            if (pOutHit == NULL) {
                return 0;
            }
            *pOutHit = localHit;
            pOutHit->m_nObjectId = pPlaceable->m_nObjectId;
            pOutHit->m_fDistSq = fDistSq;
        }
    }

    return bClear;
}
