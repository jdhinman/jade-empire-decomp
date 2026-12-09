// Function: je_crt_00413db0
// Address:  0x00413db0 (233 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:00:51.159Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00413db0
/*
 * Notes:
 * CConversationCamera::UpdateFocusActor(CActor* pActor) (0x00413db0, 233 bytes) recalculates camera framing distance constraints and updates active speaker/participant IDs when focusing on an actor.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CConversationCamera instance.
 *   - +0x10 (CCameraNode* m_pCameraNode): camera scene node; vtable slot +0xac returns world position as CVector3 (via hidden sret).
 *   - +0x38 / +0x3c (uint32_t m_nPrimaryId / m_nSecondaryId): object IDs of the primary and secondary focus actors.
 *   - +0x40 / +0x44 (CActor* m_pPrimaryActor / m_pSecondaryActor): actor pointers; vtable slot +0xdc returns float bounding radius.
 *   - +0x58 (float m_fBlendTime): reset to 0.25f (0x3e800000).
 *   - +0xc4 (CCameraAnchor* m_pAnchor): anchor provider with GetTargetPosition(CActor*, int32_t) (0x00412f00, returning CVector3 via sret).
 *   - +0xd8 (float m_fMinDistance): initialized to 2.0f (0x40000000), incremented by both actors' bounding radii when non-null.
 *   - +0xdc (float m_fCurrentDistance): planar distance from camera node to target anchor position.
 * - pActor (stack +0x4 -> edi): focused CActor whose object ID is at +0x08 and whose state predicate HasState(0x2d) is at 0x004b81f0.
 * 
 * Algorithm & Side Effects:
 * 1. Sets m_fMinDistance = 2.0f and adds both actors' bounding radii if m_pPrimaryActor and m_pSecondaryActor are non-null.
 * 2. Fetches camera position vCamPos, zeroes vCamPos.z, fetches target anchor position vTargetPos, computes horizontal delta vDiff = (vCamPos.x - vTargetPos.x, vCamPos.y - vTargetPos.y, vCamPos.z), and stores Vector3Length(&vDiff) (0x005c0960) into m_fCurrentDistance.
 * 3. Resets m_fBlendTime = 0.25f. If pActor->HasState(0x2d) returns nonzero, invalidates m_nSecondaryId (if pActor matches m_nPrimaryId) or m_nPrimaryId using g_InvalidObjectId (0x0075b394).
 * 
 * Codegen Notes:
 * The three local CVector3 temporaries occupy the 0x24-byte stack frame in exact order (vCamPos, vDiff, vTargetPos), and zeroing vCamPos.z before GetTargetPosition preserves the exact post-call reload of vCamPos.z into vDiff.z and MSVC 7.1's tail-duplicated epilogue.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

extern uint32_t g_InvalidObjectId;
extern "C" float Vector3Length(const CVector3* pVec);

class CActor {
public:
    uint8_t m_pad04[0x4];
    uint32_t m_nObjectId;

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual float GetBoundingRadius();

    int32_t HasState(int32_t nState);
};

class CCameraNode {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual CVector3 GetPosition();
};

class CCameraAnchor {
public:
    CVector3 GetTargetPosition(CActor* pActor, int32_t nFlags);
};

class CConversationCamera {
public:
    uint8_t m_pad00[0x10];
    CCameraNode* m_pCameraNode;
    uint8_t m_pad14[0x24];
    uint32_t m_nPrimaryId;
    uint32_t m_nSecondaryId;
    CActor* m_pPrimaryActor;
    CActor* m_pSecondaryActor;
    uint8_t m_pad48[0x10];
    float m_fBlendTime;
    uint8_t m_pad5C[0x68];
    CCameraAnchor* m_pAnchor;
    uint8_t m_padC8[0x10];
    float m_fMinDistance;
    float m_fCurrentDistance;

    void UpdateFocusActor(CActor* pActor);
};

void CConversationCamera::UpdateFocusActor(CActor* pActor) {
    m_fMinDistance = 2.0f;
    if (m_pPrimaryActor != 0 && m_pSecondaryActor != 0) {
        m_fMinDistance += m_pPrimaryActor->GetBoundingRadius();
        m_fMinDistance += m_pSecondaryActor->GetBoundingRadius();
    }

    CVector3 vCamPos = m_pCameraNode->GetPosition();
    vCamPos.z = 0.0f;
    CVector3 vTargetPos = m_pAnchor->GetTargetPosition(pActor, 0);
    CVector3 vDiff;
    vDiff.x = vCamPos.x - vTargetPos.x;
    vDiff.y = vCamPos.y - vTargetPos.y;
    vDiff.z = vCamPos.z;
    m_fCurrentDistance = Vector3Length(&vDiff);

    m_fBlendTime = 0.25f;
    if (pActor->HasState(0x2d)) {
        if (pActor->m_nObjectId == m_nPrimaryId) {
            m_nSecondaryId = g_InvalidObjectId;
        } else {
            m_nPrimaryId = g_InvalidObjectId;
        }
    }
}
