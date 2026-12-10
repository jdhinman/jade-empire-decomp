// Function: je_crt_00451800
// Address:  0x00451800 (353 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:44:02.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451800
/*
 * Notes:
 * SetupCreatureStrafe initializes a creature's lateral combat strafe movement by computing a perpendicular destination at the creature's distance from a reference origin and recording the strafe direction and normalized facing in SStrafeData.
 * 
 * Signature & Parameters:
 * - Calling convention: __stdcall (20 bytes of stack args, ret 0x14).
 * - pCreature (esp+0x04): CCreature* with CVector m_vPosition (+0x44), CVector m_vFacing (+0x50), and SStrafeData* m_pStrafeData (+0x620).
 * - nDirection (esp+0x08): int strafe direction enum (2 = left, 3 = right, other = zero destination).
 * - vOrigin (esp+0x0c): CVector passed by value representing the reference point used to determine strafe step distance.
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes vDest, copies and normalizes pCreature->m_vFacing in place via CVector::Normalize().
 * 2. Computes vDelta = (vPos.x - vOrigin.x, vPos.y - vOrigin.y, -vOrigin.z) and measures fDist = AurVectorLength(&vDelta).
 * 3. Switches on nDirection:
 *    - Case 2 (left): vDest = CVector(-vFacing.y, vFacing.x, 0.0f) * fDist + pCreature->m_vPosition.
 *    - Case 3 (right): vDest = CVector(vFacing.y, -vFacing.x, 0.0f) * fDist + pCreature->m_vPosition.
 *    - Default: leaves vDest = (0, 0, 0).
 * 4. Writes pStrafe->m_vDestination (+0xb4), pStrafe->m_nStrafeDirection (+0xc0), and pStrafe->m_vFacing (+0xa8).
 * 
 * Codegen Details:
 * Declaring vDest before vFacing reproduces the interleaved zero-init of [esp+0x18..0x20] before finishing vFacing stores, and passing vFacing by value to inline SStrafeData::SetFacing(CVector) loads eax/ecx/edx prior to add edi, 0xa8 for a 100% match.
 */

struct CVector {
    float x, y, z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();

    CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }

    CVector operator+(const CVector& o) const {
        return CVector(x + o.x, y + o.y, z + o.z);
    }

    CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }
};

extern "C" float AurVectorLength(const CVector* pVec);

struct SStrafeData {
    int m_nPad0[42];
    CVector m_vFacing;
    CVector m_vDestination;
    int m_nStrafeDirection;

    void SetFacing(CVector v) {
        m_vFacing = v;
    }
};

class CCreature {
public:
    int m_nPad0[17];
    CVector m_vPosition;
    CVector m_vFacing;
    int m_nPad5c[369];
    SStrafeData* m_pStrafeData;
};

void __stdcall SetupCreatureStrafe(CCreature* pCreature, int nDirection, CVector vOrigin) {
    CVector vDest(0.0f, 0.0f, 0.0f);
    CVector vFacing = pCreature->m_vFacing;
    vFacing.Normalize();

    SStrafeData* pStrafe = pCreature->m_pStrafeData;
    CVector vPos = pCreature->m_vPosition;
    CVector vDelta(vPos.x - vOrigin.x, vPos.y - vOrigin.y, -vOrigin.z);
    float fDist = AurVectorLength(&vDelta);

    switch (nDirection) {
    case 2:
        vDest = CVector(-vFacing.y, vFacing.x, 0.0f) * fDist + pCreature->m_vPosition;
        break;
    case 3:
        vDest = CVector(vFacing.y, -vFacing.x, 0.0f) * fDist + pCreature->m_vPosition;
        break;
    }

    pStrafe->m_vDestination = vDest;
    pStrafe->m_nStrafeDirection = nDirection;
    pStrafe->SetFacing(vFacing);
}
