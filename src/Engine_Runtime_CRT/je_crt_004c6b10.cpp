// Function: je_crt_004c6b10
// Address:  0x004c6b10 (198 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:47:44.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c6b10
/*
 * Notes:
 * CCreatureObject::SetPosition (0x004c6b10, 198 bytes) updates a creature's world-space coordinates in BioWare's Aurora Engine, synchronizing its embedded positional component, attached visual model, desired movement position, and area trigger overlap tracking.
 * 
 * Parameters & Key Offsets:
 * - Takes const Vector& vNewPos (12-byte x/y/z coordinate) and int bUpdateArea (boolean flag controlling area/walkmesh-aware placement).
 * - CCreatureObject::m_PositionalData (+0x40) embeds CPositionalData with Vector m_vPosition at +0x04 (creature +0x44).
 * - CCreatureObject::m_vDesiredPosition (+0x4b8) stores the creature's target/desired position vector.
 * - CCreatureObject::m_pModel (+0x520) points to the visual model interface, whose virtual slot 16 (+0x40) updates model position from const Vector&.
 * 
 * Algorithm & Side Effects:
 * 1. Captures the current position via m_PositionalData.GetPosition() into local vOldPos.
 * 2. If bUpdateArea is non-zero, fetches the creature's current area via GetArea() (0x004d8180) and invokes the area-aware overload m_PositionalData.SetPosition(vNewPos, pArea) (0x004e27d0); otherwise calls the direct overload m_PositionalData.SetPosition(vNewPos) (0x004e2780).
 * 3. If m_pModel is non-null, forwards the updated position from m_PositionalData.GetPosition() to m_pModel->SetPosition(const Vector&).
 * 4. Copies vNewPos into m_vDesiredPosition (+0x4b8) and invokes UpdatePositionTriggers(vOldPos, m_PositionalData.GetPosition(), 1) (0x004c0750) to process trigger entry/exit transitions.
 * 
 * Codegen Notes:
 * Returning Vector by value from inline CPositionalData::GetPosition() forces MSVC 7.1 to materialize a 12-byte temporary on the stack at [esp+0x10..0x18] when binding to const Vector& for the virtual model update, while promoting vOldPos.x into ebp and storing y/z in the upper half of the 0x18-byte frame.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

struct CArea;

struct CPositionalData {
    uint32_t m_pOwner;
    Vector m_vPosition; // +0x04 (owner +0x44)

    Vector GetPosition() const { return m_vPosition; }
    void SetPosition(const Vector& vPos);
    void SetPosition(const Vector& vPos, CArea* pArea);
};

struct CModelInterface {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void SetPosition(const Vector& vPos); // +0x40 (slot 16)
};

class CCreatureObject {
public:
    uint8_t m_pad00[0x40];
    CPositionalData m_PositionalData; // +0x40
    uint8_t m_pad50[0x468];
    Vector m_vDesiredPosition;        // +0x4B8
    uint8_t m_pad4C4[0x5C];
    CModelInterface* m_pModel;        // +0x520

    CArea* GetArea();
    void UpdatePositionTriggers(Vector vOldPos, Vector vNewPos, int bNotify);
    void SetPosition(const Vector& vNewPos, int bUpdateArea);
};

void CCreatureObject::SetPosition(const Vector& vNewPos, int bUpdateArea) {
    Vector vOldPos = m_PositionalData.GetPosition();

    if (bUpdateArea) {
        CArea* pArea = GetArea();
        m_PositionalData.SetPosition(vNewPos, pArea);
    } else {
        m_PositionalData.SetPosition(vNewPos);
    }

    if (m_pModel != 0) {
        m_pModel->SetPosition(m_PositionalData.GetPosition());
    }

    m_vDesiredPosition = vNewPos;
    UpdatePositionTriggers(vOldPos, m_PositionalData.GetPosition(), 1);
}
