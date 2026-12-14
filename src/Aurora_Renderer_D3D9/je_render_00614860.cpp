// Function: je_render_00614860
// Address:  0x00614860 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:57:01.604Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614860
/*
 * Notes:
 * IsObjectOutsideFrustum tests whether a renderable scene object's bounding sphere lies completely outside any plane of a culling frustum or portal plane list. Using the __cdecl calling convention with two pointer arguments—pObj (CAurRenderObject* at [esp+0x4]) and pPlanes (CAurPlaneArray* at [esp+0x8])—it returns 1 if the object is culled by any plane and 0 if it remains inside all planes.
 * 
 * The function default-initializes a local 3D Vector vPos to (0, 0, 0) and a Quaternion qRot to identity (1, 0, 0, 0), then queries the object's world transform via virtual pObj->GetWorldTransform(&vPos, &qRot) (vtable offset +0x0C). It then loops i from 0 to pPlanes->m_nCount - 1 (m_pData at +0x00, m_nCount at +0x04, plane stride 16 bytes), calling TestSphereAgainstPlane(&vPos, pObj->m_pSceneNode->GetBoundInfo()->m_fRadius, &pPlanes->m_pData[i]) (m_pSceneNode at +0x04, m_fRadius at +0x60). If the signed distance exceeds 0.0f, it immediately returns 1; otherwise it returns 0 after checking all planes.
 * 
 * Under MSVC 7.1 /O2, right-to-left argument evaluation pushes &pPlanes->m_pData[i] before invoking GetBoundInfo(), matching all 58 instructions identically.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CAurPlane {
    float a;
    float b;
    float c;
    float d;
};

struct CAurPlaneArray {
    CAurPlane* m_pData;
    int m_nCount;
};

struct CAurBoundInfo {
    unsigned char m_pad00[0x60];
    float m_fRadius;
};

class CAurSceneNode {
public:
    CAurBoundInfo* GetBoundInfo();
};

class CAurRenderObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void GetWorldTransform(Vector* pOutPos, Quaternion* pOutRot);

    CAurSceneNode* m_pSceneNode;
};

extern float __cdecl TestSphereAgainstPlane(const Vector* pCenter, float fRadius, const CAurPlane* pPlane);

int __cdecl IsObjectOutsideFrustum(CAurRenderObject* pObj, CAurPlaneArray* pPlanes) {
    Vector vPos;
    Quaternion qRot;
    pObj->GetWorldTransform(&vPos, &qRot);

    for (int i = 0; i < pPlanes->m_nCount; i++) {
        if (TestSphereAgainstPlane(&vPos, pObj->m_pSceneNode->GetBoundInfo()->m_fRadius, &pPlanes->m_pData[i]) > 0.0f) {
            return 1;
        }
    }
    return 0;
}
