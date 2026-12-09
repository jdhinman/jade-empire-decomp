// Function: je_render_00607ca0
// Address:  0x00607ca0 (206 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:40:19.780Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607ca0
/*
 * Notes:
 * CEmitterGroup::UpdateChildTransforms synchronizes the world-space position and orientation of all child emitters belonging to a visual effect or emitter group. Key fields on CEmitterGroup are m_vPosition (+0x78, 12-byte CVector), m_qOrientation (+0x84, 16-byte CQuaternion), m_pChildren (+0x188, array of CEmitterChild*), and m_nChildCount (+0x18c).
 * 
 * Before entering the loop, the function initializes local stack temporaries vPos to (0, 0, 0) and qRot to the identity quaternion (w=1, x=0, y=0, z=0). If m_nChildCount is non-positive, it exits immediately without pushing esi. Otherwise, for each child i in [0, m_nChildCount), it checks pChild->m_pAttachNode (+0x34): when non-null, it queries the attachment node's world transform via virtual slot 3 (GetWorldTransform(&vPos, &qRot) at vtable +0x0c); otherwise it copies the parent group's m_vPosition and m_qOrientation by value into vPos and qRot. Finally, it applies the resolved transform to the child via CEmitterChild::SetWorldTransform(&vPos, &qRot). Initializing qRot's fields in z, y, x, w order matches MSVC 7.1's exact store ordering in the prologue before the loop-guard jump.
 */

struct CVector {
    float x, y, z;
};

struct CQuaternion {
    float w, x, y, z;
};

class CAttachNode {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void GetWorldTransform(CVector* pPos, CQuaternion* pRot);
};

class CEmitterChild {
public:
    unsigned char m_pad00[0x34];
    CAttachNode* m_pAttachNode;

    void SetWorldTransform(const CVector* pPos, const CQuaternion* pRot);
};

class CEmitterGroup {
public:
    unsigned char m_pad00[0x78];
    CVector m_vPosition;
    CQuaternion m_qOrientation;
    unsigned char m_pad94[0xf4];
    CEmitterChild** m_pChildren;
    int m_nChildCount;

    void UpdateChildTransforms();
};

void CEmitterGroup::UpdateChildTransforms() {
    CVector vPos;
    vPos.x = 0.0f;
    vPos.y = 0.0f;
    vPos.z = 0.0f;

    CQuaternion qRot;
    qRot.z = 0.0f;
    qRot.y = 0.0f;
    qRot.x = 0.0f;
    qRot.w = 1.0f;

    for (int i = 0; i < m_nChildCount; ++i) {
        CEmitterChild* pChild = m_pChildren[i];
        if (pChild->m_pAttachNode) {
            pChild->m_pAttachNode->GetWorldTransform(&vPos, &qRot);
        } else {
            vPos = m_vPosition;
            qRot = m_qOrientation;
        }
        pChild->SetWorldTransform(&vPos, &qRot);
    }
}
