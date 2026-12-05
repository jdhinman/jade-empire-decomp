// Function: je_render_00416450
// Address:  0x00416450 (2467 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T04:50:24.554Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00416450
/*
 * Notes:
 * CConversationCamera::UpdateCamera (0x00416450) computes the framing focus points and vertical Z offset for two-character conversation cameras and returns a pointer to m_vResultPos (+0x38).
 * 
 * Behavior and stages:
 * 1. Active speaker selection and look-at: Requires both m_pSpeakerA (+0x18) and m_pSpeakerB (+0x1c) to be non-null with at least one reporting IsSpeaking() (vtable+0x28). Clears m_pState->m_bCameraMoved (+0x7c), stores the listener's anchor position in m_vListenerPos (+0x74), and invokes UpdateCameraLookAt (0x414a10) when m_pState->m_bLookAtEnabled (+0x78) is set and the active speaker is a creature (vtable+0x18).
 * 2. Focus point tracking (m_vFocusA at +0x20, m_vFocusB at +0x2c): In over-the-shoulder mode (m_pState->m_bOverShoulderMode at +0x94), projects 0.4 units along the speaker's orientation (0x412410) and shrinks the deadzone from 0.5625 to 0.0625 if IsTargetValid (0x412520) returns 0; otherwise offsets 0.5 units along the normalized vector from m_vFocusB. When m_vFocusA exceeds the deadzone + 0.0001, shifts it by cross(g_vWorldUp, flatOrient) * 0.2 (sign controlled by m_pState->m_fSideMode at +0x60 == -1.0f or +1.0f) or tracks toward vTargetA. Updates m_vFocusB whenever distance exceeds 0.5626, then calls ApplyCameraConstraints (0x414440).
 * 3. Halohook head-height framing and clamping: Queries the 'halohook' attachment point (model 0xff, vtable+0xe4) relative to object Z (0x4123d0). For two creatures outside over-shoulder mode, frames the taller creature by comparing CModelScale::GetScale (0x4503a0 at creature+0x524). Applies animation-state height clamping (states 0x1b, 6, 7 and IsMoving at 0x4b8fd0) when close (m_fDistToTarget <= 2.0f) or blending height, caps target height at 2.5 units, and rate-limits height steps to +/-0.15 (overridden in over-shoulder mode with walkmesh ground clearance via GetGroundHeight + 0.3f so the camera stays above the floor).
 * 4. Damped smoothing: Blends m_fHeightOffset (+0x68) 25% toward fTargetHeight each frame and adds it to both m_vCamPos.z (+0x4c) and m_vCamTarget.z (+0x58).
 * 
 * Modding notes: Custom creature models missing a 'halohook' dummy node will report zero hook Z and collapse conversation camera height unless clamped by GetHeight() + 0.8f; the 2.5-unit ceiling cap prevents giant creatures from pushing dialogue framing out of bounds.
 */

#include "je_common.h"

struct CCamVec3 {
    float x, y, z;
    CCamVec3() {}
    CCamVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    void Normalize();
    inline CCamVec3 operator+(const CCamVec3& o) const {
        return CCamVec3(x + o.x, y + o.y, z + o.z);
    }
    inline CCamVec3 operator-(const CCamVec3& o) const {
        return CCamVec3(x - o.x, y - o.y, z - o.z);
    }
    inline CCamVec3 operator*(float s) const {
        return CCamVec3(x * s, y * s, z * s);
    }
    inline CCamVec3& operator+=(const CCamVec3& o) {
        x += o.x; y += o.y; z += o.z; return *this;
    }
};

extern CCamVec3 g_vWorldUp;
extern float VecMagnitude(const CCamVec3& v);
extern CCamVec3 CrossProduct(const CCamVec3& a, const CCamVec3& b);
extern CCamVec3 ScaleVecExt(const CCamVec3& v, float s);
extern CCamVec3 AddVecExt(const CCamVec3& a, const CCamVec3& b);

struct CModelScale {
    float GetScale();
};

struct CGameCreature {
    uint8_t m_pad00[0x524];
    CModelScale* m_pScale;
    int32_t HasAnimState(int32_t nState);
    int32_t IsMoving();
    int32_t HasAnimStateFlag(int32_t nState, int32_t nFlag);
};

struct CVisualModel {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual void Vcc();
    virtual void Vd0();
    virtual void Vd4();
    virtual void Vd8();
    virtual void Vdc();
    virtual void Ve0();
    virtual void GetHookPosition(const char* szHook, CCamVec3* pOutPos, int32_t bLocal);
};

struct CVisualObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CVisualModel* GetModel(int32_t nPart);
};

struct CGameObject {
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual CGameCreature* AsCreature();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual int32_t IsSpeaking();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual CVisualObject* GetVisual();
    virtual void Vd0();
    virtual void Vd4();
    virtual void Vd8();
    virtual float GetHeight();

    CCamVec3* GetPosition();
    CCamVec3* GetOrientation();
};

struct CWalkmesh {
    float GetGroundHeight(CCamVec3 vPos, int32_t bFlagA, int32_t bFlagB);
};

struct CWorldManager {
    CWalkmesh* GetWalkmesh();
};

struct CGameApp {
    uint8_t m_pad00[0xa0];
    CWorldManager* m_pWorldMgr;
};

extern CGameApp* g_pGameApp;

struct CCameraState {
    uint8_t m_pad00[0x60];
    float m_fSideMode;             // +0x60
    uint8_t m_pad64[0x14];
    int32_t m_bLookAtEnabled;      // +0x78
    int32_t m_bCameraMoved;        // +0x7c
    uint32_t m_pad80;              // +0x80
    int32_t m_bUseHeightClamp;     // +0x84
    uint32_t m_pad88[3];           // +0x88..0x90
    int32_t m_bOverShoulderMode;   // +0x94
    uint8_t m_pad98[0x34];
    int32_t m_bDisableHeightAdjust;// +0xcc
    uint32_t m_padd0[3];           // +0xd0..0xd8
    float m_fDistToTarget;         // +0xdc

    int32_t IsTargetValid(int32_t nSpeakerVal);
};

struct CConversationCamera {
    uint32_t m_pad00[2];           // +0x00..0x04
    CCameraState* m_pState;        // +0x08
    uint32_t m_pad0c[3];           // +0x0c..0x14
    CGameObject* m_pSpeakerA;      // +0x18
    CGameObject* m_pSpeakerB;      // +0x1c
    CCamVec3 m_vFocusA;            // +0x20
    CCamVec3 m_vFocusB;            // +0x2c
    CCamVec3 m_vResultPos;         // +0x38
    CCamVec3 m_vCamPos;            // +0x44
    CCamVec3 m_vCamTarget;         // +0x50
    uint32_t m_pad5c[3];           // +0x5c..0x64
    float m_fHeightOffset;         // +0x68
    uint32_t m_pad6c[2];           // +0x6c..0x70
    CCamVec3 m_vListenerPos;       // +0x74

    CCamVec3 GetObjectAnchorPosition(CGameObject* pObj, int32_t bFlag);
    void UpdateCameraLookAt(CGameObject* pActive, CGameObject* pOther);
    void ApplyCameraConstraints();
    int32_t IsHeightBlendActive();

    CCamVec3* UpdateCamera();
};

CCamVec3* CConversationCamera::UpdateCamera() {
    float fTargetHeight = m_fHeightOffset;

    if (m_pSpeakerA == 0 || m_pSpeakerB == 0 ||
        (!m_pSpeakerA->IsSpeaking() && !m_pSpeakerB->IsSpeaking())) {
        return &m_vResultPos;
    }

    m_pState->m_bCameraMoved = 0;

    CGameObject* pActive;
    CGameObject* pOther;
    if (m_pSpeakerA->IsSpeaking()) {
        m_vListenerPos = GetObjectAnchorPosition(m_pSpeakerB, 1);
        pActive = m_pSpeakerA;
        pOther = m_pSpeakerB;
    } else {
        m_vListenerPos = GetObjectAnchorPosition(m_pSpeakerA, 1);
        pActive = m_pSpeakerB;
        pOther = m_pSpeakerA;
    }

    if (m_pState->m_bLookAtEnabled && pActive != 0 && pActive->AsCreature() != 0 && pOther != 0) {
        UpdateCameraLookAt(pActive, pOther);
    }

    float fMinDist = 0.5625f;
    CCamVec3 vTargetA;
    if (m_pState->m_bOverShoulderMode != 0) {
        CCamVec3 vAnchor = GetObjectAnchorPosition(pActive, 1);
        CCamVec3* pOrient = pActive->GetOrientation();
        vAnchor += (*pOrient) * 0.4f;
        vTargetA = vAnchor;
        if (!m_pState->IsTargetValid(pActive->IsSpeaking())) {
            fMinDist = 0.0625f;
        }
    } else {
        CCamVec3 vAnchor = GetObjectAnchorPosition(pActive, 1);
        CCamVec3 vDir = vAnchor - m_vFocusB;
        vDir.Normalize();
        vTargetA = vAnchor + vDir * 0.5f;
    }

    CCamVec3 vDelta = vTargetA - m_vFocusA;
    float fDistA = VecMagnitude(vDelta);
    if (fDistA > fMinDist + 0.0001f) {
        vDelta.Normalize();
        if (m_pState->m_bOverShoulderMode != 0) {
            if (m_pState->m_fSideMode == -1.0f) {
                CCamVec3 vOrient = *pActive->GetOrientation();
                vOrient.z = 0.0f;
                CCamVec3 vSide = CrossProduct(g_vWorldUp, vOrient);
                m_vFocusA = vTargetA - vSide * 0.2f;
            } else if (m_pState->m_fSideMode == 1.0f) {
                CCamVec3 vOrient = *pActive->GetOrientation();
                vOrient.z = 0.0f;
                CCamVec3 vSide = ScaleVecExt(CrossProduct(g_vWorldUp, vOrient), -1.0f);
                m_vFocusA = vTargetA - vSide * 0.2f;
            } else {
                m_vFocusA = AddVecExt(m_vFocusA, ScaleVecExt(vDelta, fDistA - fMinDist));
            }
        } else {
            m_vFocusA = AddVecExt(m_vFocusA, ScaleVecExt(vDelta, fDistA - fMinDist));
        }
        m_pState->m_bCameraMoved = 1;
    }

    vDelta = GetObjectAnchorPosition(pOther, 1) - m_vFocusB;
    float fDistB = VecMagnitude(vDelta);
    if (fDistB > 0.5626f) {
        vDelta.Normalize();
        float fMove = fDistB - 0.5625f;
        m_vFocusB = m_vFocusB + vDelta * fMove;
        m_pState->m_bCameraMoved = 1;
    }

    ApplyCameraConstraints();

    float fMaxStep = 0.3f;
    if (m_pSpeakerA->AsCreature() != 0 && m_pSpeakerB->AsCreature() != 0) {
        if (m_pSpeakerA->GetVisual() != 0 && m_pSpeakerA->GetVisual()->GetModel(0xff) != 0 &&
            m_pSpeakerB->GetVisual() != 0 && m_pSpeakerB->GetVisual()->GetModel(0xff) != 0) {
            if (m_pState->m_bOverShoulderMode != 0) {
                fMaxStep = 0.1f;
                CCamVec3 vHook(0.0f, 0.0f, 0.0f);
                pActive->GetVisual()->GetModel(0xff)->GetHookPosition("halohook", &vHook, 0);
                fTargetHeight = vHook.z - pActive->GetPosition()->z;
            } else {
                CModelScale* pScaleA = m_pSpeakerA->AsCreature()->m_pScale;
                CModelScale* pScaleB = m_pSpeakerB->AsCreature()->m_pScale;
                float fScaleA = pScaleA->GetScale();
                float fScaleB = pScaleB->GetScale();
                CCamVec3 vHook;
                vHook.z = 0.0f;
                vHook.y = 0.0f;
                vHook.x = 0.0f;
                if (fScaleB < fScaleA) {
                    m_pSpeakerA->GetVisual()->GetModel(0xff)->GetHookPosition("halohook", &vHook, 0);
                    fTargetHeight = vHook.z - m_pSpeakerA->GetPosition()->z;
                } else {
                    m_pSpeakerB->GetVisual()->GetModel(0xff)->GetHookPosition("halohook", &vHook, 0);
                    fTargetHeight = vHook.z - m_pSpeakerB->GetPosition()->z;
                }
            }
        }
    } else {
        if (m_pState->m_bOverShoulderMode != 0) {
            fMaxStep = 0.1f;
        }
        CCamVec3 vHook(0.0f, 0.0f, 0.0f);
        pActive->GetVisual()->GetModel(0xff)->GetHookPosition("halohook", &vHook, 0);
        fTargetHeight = vHook.z - pActive->GetPosition()->z;
    }

    if ((m_pState->m_fDistToTarget <= 2.0f ||
         (m_fHeightOffset - fTargetHeight > 0.5f && IsHeightBlendActive())) &&
        (m_pState->m_bUseHeightClamp != 0 || m_pState->m_bOverShoulderMode != 0) &&
        m_pState->m_bDisableHeightAdjust == 0) {
        fMinDist = pActive->GetHeight() + 0.8f;
        if (IsHeightBlendActive()) {
            if (pActive->AsCreature()->HasAnimState(0x1b) || pActive->AsCreature()->IsMoving()) {
                fMinDist += 0.5f;
            }
        }
        if (fTargetHeight < fMinDist ||
            pActive->AsCreature()->HasAnimState(0x1b) ||
            pActive->AsCreature()->HasAnimState(6) ||
            pActive->AsCreature()->HasAnimState(7)) {
            if (m_fHeightOffset < fMinDist) {
                fTargetHeight = m_fHeightOffset;
            } else {
                fTargetHeight = fMinDist;
            }
        }
    }

    if (!(fTargetHeight < 2.5f)) {
        fTargetHeight = 2.5f;
    }

    float fDeltaH = fTargetHeight - m_fHeightOffset;
    fTargetHeight = m_fHeightOffset;
    if (fDeltaH > fMaxStep) {
        if (fDeltaH < 0.0f) {
            fDeltaH = 0.0f;
        }
        float fStep = (fDeltaH < 0.15f) ? fDeltaH : 0.15f;
        fTargetHeight += fStep;
    } else if (fDeltaH < -fMaxStep) {
        if (fDeltaH > -0.15f) {
            fMaxStep = fDeltaH;
        } else {
            fMaxStep = -0.15f;
        }
        if (m_pState->m_bOverShoulderMode != 0) {
            if (m_pState->m_fDistToTarget < 1.0f || pActive->AsCreature()->HasAnimStateFlag(0x1b, 1)) {
                fMaxStep = fDeltaH;
                CWorldManager* pWorld = g_pGameApp->m_pWorldMgr;
                float fGroundZ = pWorld->GetWalkmesh()->GetGroundHeight(m_vCamPos, 1, 0);
                float fNewZ = (fDeltaH + fTargetHeight) + m_vCamPos.z;
                if (fNewZ < fGroundZ + 0.3f) {
                    fMaxStep = fNewZ - (fGroundZ + 0.3f);
                }
            }
        }
        fTargetHeight += fMaxStep;
    }

    m_fHeightOffset = (fTargetHeight - m_fHeightOffset) * 0.25f + m_fHeightOffset;
    m_vCamPos.z += m_fHeightOffset;
    m_vCamTarget.z += m_fHeightOffset;

    return &m_vResultPos;
}
