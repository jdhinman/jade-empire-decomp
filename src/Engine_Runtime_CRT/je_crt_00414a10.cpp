// Function: je_crt_00414a10
// Address:  0x00414a10 (381 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:36:53.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00414a10
/*
 * Notes:
 * CDialogCamera::FrameConversationPair computes opposing dialog framing anchor points and the maximum eye height for a pair of conversing game objects. Parameters: implicit this pointer in ecx (CDialogCamera*), CGameObject* pSpeakerA, and CGameObject* pSpeakerB. If either pointer is NULL, the function returns immediately. Otherwise, it queries each speaker's head anchor via ComputeObjectAnchor(pSpeaker, 1), computes the normalized direction vector vDir = Normalize(vPosA - vPosB), and stores m_vFocusPointA (+0x20) = vDir + vPosA and m_vFocusPointB (+0x2c) = (vDir * -1.0f) + vPosB. Next, it checks pSpeakerB->AsCreature() (virtual slot 0x18): if non-null, it compares the eye heights returned by m_pHeightData->GetEyeHeight() (+0x524) for both creatures and assigns the taller height to m_fEyeHeight (+0x68); otherwise it uses pSpeakerA's eye height directly. Finally, it sets m_pState->m_bNeedsUpdate (+0x8 -> +0x7c) to 1 to trigger a camera transform update.
 */

struct SVector3 {
    float x, y, z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    void Normalize();
    SVector3 operator-(const SVector3& b) const { return SVector3(x - b.x, y - b.y, z - b.z); }
    SVector3 operator+(const SVector3& b) const { return SVector3(x + b.x, y + b.y, z + b.z); }
    SVector3 operator*(float s) const { return SVector3(x * s, y * s, z * s); }
};

struct CCreatureHeightData {
    float GetEyeHeight();
};

struct CCreatureObject {
    unsigned int m_pad00[329];
    CCreatureHeightData* m_pHeightData;
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual CCreatureObject* AsCreature() = 0;
};

struct CCameraState {
    unsigned int m_pad00[31];
    int m_bNeedsUpdate;
};

struct CDialogCamera {
    unsigned int m_pad00[2];
    CCameraState* m_pState;
    unsigned int m_pad0C[5];
    SVector3 m_vFocusPointA;
    SVector3 m_vFocusPointB;
    unsigned int m_pad38[12];
    float m_fEyeHeight;

    void ComputeObjectAnchor(SVector3& vOut, CGameObject* pObj, int bUseHead);
    void FrameConversationPair(CGameObject* pSpeakerA, CGameObject* pSpeakerB);
};

void CDialogCamera::FrameConversationPair(CGameObject* pSpeakerA, CGameObject* pSpeakerB) {
    if (pSpeakerA == 0 || pSpeakerB == 0) {
        return;
    }
    SVector3 vDir;
    SVector3 vPosB;
    {
        SVector3 vPosA;
        ComputeObjectAnchor(vPosA, pSpeakerA, 1);
        ComputeObjectAnchor(vPosB, pSpeakerB, 1);
        vDir.x = vPosA.x - vPosB.x;
        vDir.y = vPosA.y - vPosB.y;
        vDir.z = vPosA.z - vPosB.z;
        vDir.Normalize();
        m_vFocusPointA = vDir + vPosA;
    }
    m_vFocusPointB = (vDir * -1.0f) + vPosB;

    CCreatureObject* pTaller;
    if (pSpeakerB->AsCreature() == 0) {
        pTaller = pSpeakerA->AsCreature();
    } else {
        CCreatureHeightData* pHeightA = pSpeakerA->AsCreature()->m_pHeightData;
        CCreatureHeightData* pHeightB = pSpeakerB->AsCreature()->m_pHeightData;
        if (pHeightA->GetEyeHeight() > pHeightB->GetEyeHeight()) {
            pTaller = pSpeakerA->AsCreature();
        } else {
            pTaller = pSpeakerB->AsCreature();
        }
    }
    m_fEyeHeight = pTaller->m_pHeightData->GetEyeHeight();
    m_pState->m_bNeedsUpdate = 1;
}
