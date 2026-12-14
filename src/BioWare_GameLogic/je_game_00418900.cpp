// Function: je_game_00418900
// Address:  0x00418900 (502 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:59:13.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00418900
/*
 * Notes:
 * CCameraController::ComputeFocusMidpoint (0x00418900, 502 B) in BioWare_GameLogic.cpp computes the 3D camera look-at target point between two game objects (typically the player and a combat/dialogue target), applying a +1.5f vertical eye-height offset for creatures and an additional caller-supplied Z offset, returning the result Vector3 by value (hidden sret pointer at [esp+0x44], ret 0x10).
 * 
 * Parameters & Key Structures:
 * - this (ecx): CCameraController instance (unused in body).
 * - pObjA (CGameObject*): primary focus object; virtual IsCreature() at vtable +0x18 (slot 6) and virtual GetPositionNode() at vtable +0x74 (slot 29, returning a CPositionNode with Vector3 m_vPos at +0x04).
 * - pObjB (CGameObject*): optional secondary focus object.
 * - fZOffset (float): final Z-axis adjustment added to vResult.z before returning.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes vResult to (0, 0, 0).
 * 2. If pObjA, pObjA->GetPositionNode(), pObjB, and pObjB->GetPositionNode() are all non-null: copies both world positions, adds 1.5f to each object's Z coordinate if IsCreature() is true, and computes vResult = (VectorNormalize(vPosB - vPosA) * VectorLength(vPosB - vPosA)) * 0.5f + vPosA via VectorLength (0x005c09a0) and VectorNormalize (0x005c0b50).
 * 3. Otherwise, if pObjA and pObjA->GetPositionNode() are non-null: sets vResult.z = 1.5f if pObjA->IsCreature(), copies X/Y from pObjA->GetPositionNode()->m_vPos, and adds Z.
 * 4. Adds fZOffset to vResult.z and returns vResult by value.
 * 
 * Compiler Codegen Notes:
 * Writing VectorNormalize(vPosB - vPosA) * VectorLength(vPosB - vPosA) inside a single full expression causes MSVC 7.1 to evaluate VectorLength first (right-to-left), CSE-double-store (vPosB - vPosA) into both temporaries, and allocate the exact 0x3c-byte stack frame across all 148 instructions.
 */

struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    Vector3 operator-(const Vector3& rhs) const {
        return Vector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    Vector3 operator+(const Vector3& rhs) const {
        return Vector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    Vector3 operator*(float fScale) const {
        return Vector3(fScale * x, fScale * y, fScale * z);
    }
};

static inline Vector3 operator*(float fScale, const Vector3& v) {
    return Vector3(fScale * v.x, fScale * v.y, fScale * v.z);
}

extern float VectorLength(const Vector3& v);
extern Vector3 VectorNormalize(const Vector3& v);

struct CPositionNode {
    unsigned char m_pad00[0x04];
    Vector3 m_vPos;
};

struct CGameObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05();
    virtual int IsCreature();
    virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual void V27(); virtual void V28();
    virtual CPositionNode* GetPositionNode();
};

struct CCameraController {
    Vector3 ComputeFocusMidpoint(CGameObject* pObjA, CGameObject* pObjB, float fZOffset);
};

Vector3 CCameraController::ComputeFocusMidpoint(CGameObject* pObjA, CGameObject* pObjB, float fZOffset) {
    Vector3 vResult;
    if (pObjA != 0) {
        if (pObjA->GetPositionNode() != 0 && pObjB != 0 && pObjB->GetPositionNode() != 0) {
            Vector3 vPosA = pObjA->GetPositionNode()->m_vPos;
            Vector3 vPosB = pObjB->GetPositionNode()->m_vPos;
            if (pObjA->IsCreature()) {
                vPosA.z += 1.5f;
            }
            if (pObjB->IsCreature()) {
                vPosB.z += 1.5f;
            }
            vResult = (VectorNormalize(vPosB - vPosA) * VectorLength(vPosB - vPosA)) * 0.5f + vPosA;
        } else if (pObjA->GetPositionNode() != 0) {
            if (pObjA->IsCreature()) {
                vResult.z = 1.5f;
            }
            const Vector3& vPos = pObjA->GetPositionNode()->m_vPos;
            vResult.x = vPos.x;
            vResult.y = vPos.y;
            vResult.z += vPos.z;
        }
    }
    vResult.z += fZOffset;
    return vResult;
}
