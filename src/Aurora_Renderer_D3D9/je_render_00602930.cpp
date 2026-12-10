// Function: je_render_00602930
// Address:  0x00602930 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:21:47.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00602930
/*
 * Notes:
 * CAurSceneNode::UpdateWaterRipples (Aurora renderer / dynamic water-ripple emission subsystem) emits a water ripple disturbance at the scene node's position whenever the node has the ripple flag enabled, belongs to a scene with an active ripple manager, and moves faster than 1/30 units per frame.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAurSceneNode instance.
 *   - virtual +0x60: HasNodeFlag(uint32_t) tested with 0x2000000.
 *   - +0x68: CAurScene* m_pScene containing CWaterRippleManager* m_pRippleManager at +0x444.
 *   - +0x78: Vector m_vPosition (current 3D world coordinates).
 *   - +0x94: Vector m_vPrevPosition (previous frame coordinates).
 *   - +0x1FC: float m_fRippleRadius (defaults to 1.2f when 0.0f).
 *   - +0x200: float m_fRippleStrength.
 *   - +0x204: float m_fRippleSpeed (computed as |m_vPosition - m_vPrevPosition| via 0x5C09A0 when 0.0f).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns unless HasNodeFlag(0x2000000) is true and both m_pScene and m_pScene->m_pRippleManager are non-null.
 * 2. Resolves fRadius to 1.2f (0x3F99999A) if m_fRippleRadius == 0.0f, otherwise m_fRippleRadius.
 * 3. Resolves fSpeed to VectorLength(m_vPosition - m_vPrevPosition) if m_fRippleSpeed == 0.0f, otherwise m_fRippleSpeed.
 * 4. If fSpeed > 1.0f / 30.0f (~0.0333333f), calls m_pScene->m_pRippleManager->EmitRipple(&m_vPosition, fRadius, fSpeed, m_fRippleStrength) at 0x5F3D90.
 * 
 * Compiler Codegen Notes:
 * Direct equality checks against 0.0f emit fucompp / fnstsw ax / test ah, 0x44 / jp, and keeping fSpeed in st(0) across the conditional branches reproduces the exact fst [esp+0x4]; fcomp (1/30) sequence with a 0x14-byte stack frame.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

extern "C" float VectorLength2DOr3D(const Vector* pVec);

class CWaterRippleManager {
public:
    void EmitRipple(const Vector* pPos, float fRadius, float fSpeed, float fStrength);
};

class CAurScene {
public:
    uint8_t m_pad00[0x444];
    CWaterRippleManager* m_pRippleManager;
};

class CAurSceneNode {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual bool HasNodeFlag(uint32_t nFlag);

    uint8_t m_pad04[0x64];
    CAurScene* m_pScene;
    uint8_t m_pad6C[0x0C];
    Vector m_vPosition;
    uint8_t m_pad84[0x10];
    Vector m_vPrevPosition;
    uint8_t m_padA0[0x15C];
    float m_fRippleRadius;
    float m_fRippleStrength;
    float m_fRippleSpeed;

    void UpdateWaterRipples();
};

void CAurSceneNode::UpdateWaterRipples() {
    if (!HasNodeFlag(0x2000000) || !m_pScene || !m_pScene->m_pRippleManager) {
        return;
    }

    float fRadius = (m_fRippleRadius == 0.0f) ? 1.2f : m_fRippleRadius;
    float fSpeed;
    if (m_fRippleSpeed == 0.0f) {
        Vector vDelta;
        vDelta.x = m_vPosition.x - m_vPrevPosition.x;
        vDelta.y = m_vPosition.y - m_vPrevPosition.y;
        vDelta.z = m_vPosition.z - m_vPrevPosition.z;
        fSpeed = VectorLength2DOr3D(&vDelta);
    } else {
        fSpeed = m_fRippleSpeed;
    }

    if (fSpeed > 1.0f / 30.0f) {
        m_pScene->m_pRippleManager->EmitRipple(&m_vPosition, fRadius, fSpeed, m_fRippleStrength);
    }
}
