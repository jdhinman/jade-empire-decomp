// Function: je_anim_004a8a50
// Address:  0x004a8a50 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:24:52.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8a50
/*
 * Notes:
 * CAnimatedObject::FindClosestAttachNode searches all attachment nodes of the object's active animation model, transforms each node into world space using the object's current transform, and returns the node closest to the target 3D point while caching its index and pointer on the object.
 * 
 * Parameters: CVector3 vPoint (12-byte 3D position passed by value at [esp+0x60..0x68], ret 0xC).
 * 
 * Key fields: CAnimatedObject::m_cTransform (+0x234, exposing virtual GetSceneNode(0xFF) at +0xC and GetPosition at +0x44), m_nModelId (+0x28C), m_pModelController (+0x290), m_nClosestNodeIndex (+0x3EC), and m_pClosestNode (+0x454). CModelAnimData stores m_nNodeCount at +0xC0.
 * 
 * Algorithm: Resolves pAnimData = m_pModelController ? m_pModelController->GetAnimData(m_nModelId) : 0 and clears m_pClosestNode = 0. If !pAnimData, returns 0. Initializes fBestDistSq = FLT_MAX (0x7F7FFFFF) and iterates i = 0..pAnimData->m_nNodeCount-1: fetches pNode = pAnimData->GetNode(i), queries orientation quaternion qOrient via m_cTransform.GetSceneNode(0xFF)->GetOrientation(&qOrient) and position via m_cTransform.GetPosition(&vPos), transforms the node via pNode->TransformPoint(*pPos, qOrient), computes squared distance dz*dz + dy*dy + dx*dx to vPoint, and updates fBestDistSq, pBestNode, m_nClosestNodeIndex, and m_pClosestNode whenever fDistSq <= fBestDistSq.
 * 
 * Compiler codegen details: MSVC 7.1 (/O2 /G7) allocates a 0x4C-byte frame, keeps &m_cTransform in esi across the loop, evaluates fcom / test ah, 0x41 / jp for <=, and uses add ebx, 1 for loop iteration.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator-(const CVector3& rhs) const {
        CVector3 r;
        r.x = x - rhs.x;
        r.y = y - rhs.y;
        r.z = z - rhs.z;
        return r;
    }

    float LengthSq() const {
        return x * x + y * y + z * z;
    }
};

struct CQuaternion {
    float x;
    float y;
    float z;
    float w;
};

class CAttachNode {
public:
    CVector3* TransformPoint(CVector3 vPos, CQuaternion qOrient);
};

class CModelAnimData {
public:
    int m_nPad0[48];
    int m_nNodeCount;

    CAttachNode* GetNode(int nIndex);
};

class CModelController {
public:
    CModelAnimData* GetAnimData(int nModelId);
};

class CSceneNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void GetOrientation(CQuaternion* pOutOrient);
};

class CTransformComponent {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CSceneNode* GetSceneNode(int nMask);
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual CVector3* GetPosition(CVector3* pOutPos);
};

class CAnimatedObject {
public:
    int m_nPad0[141];
    CTransformComponent m_cTransform;
    int m_nPad1[21];
    int m_nModelId;
    CModelController* m_pModelController;
    int m_nPad2[86];
    int m_nClosestNodeIndex;
    int m_nPad3[25];
    CAttachNode* m_pClosestNode;

    CAttachNode* FindClosestAttachNode(CVector3 vPoint);
};

CAttachNode* CAnimatedObject::FindClosestAttachNode(CVector3 vPoint) {
    CAttachNode* pBestNode = 0;
    CModelAnimData* pAnimData = m_pModelController ? m_pModelController->GetAnimData(m_nModelId) : 0;
    m_pClosestNode = 0;
    if (pAnimData) {
        float fBestDistSq = 3.402823466e+38f;
        for (int i = 0; i < pAnimData->m_nNodeCount; ++i) {
            CAttachNode* pNode = pAnimData->GetNode(i);
            CQuaternion qOrient;
            m_cTransform.GetSceneNode(0xff)->GetOrientation(&qOrient);
            CVector3 vPos;
            CVector3* pPos = m_cTransform.GetPosition(&vPos);
            CVector3 vWorldPos = *pNode->TransformPoint(*pPos, qOrient);
            CVector3 vDiff = vWorldPos - vPoint;
            float fDistSq = vDiff.LengthSq();
            if (fDistSq <= fBestDistSq) {
                fBestDistSq = fDistSq;
                pBestNode = pNode;
                m_nClosestNodeIndex = i;
                m_pClosestNode = pNode;
            }
        }
    }
    return pBestNode;
}
