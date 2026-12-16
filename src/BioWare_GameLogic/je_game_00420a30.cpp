// Function: je_game_00420a30
// Address:  0x00420a30 (1322 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:30:15.158Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00420a30
/*
 * Notes:
 * Subsystem & Purpose: BioWare_GameLogic.cpp — CCameraKingdom::GetCameraPosition(CVector vPos, int bUseDefaultDir) (VA 0x00420a30, 1322 bytes, 359 instructions). Computes and wall-clips the overworld/exploration kingdom camera position relative to the player target anchor, blending area default camera orientation, horizontal follow distance, zoom factor, terrain ground height, and optional wall-slide adjustment.
 * 
 * Calling Convention & Register Mapping: MSVC x86 __thiscall (this in ECX saved in ESI; 5 stack dwords / ret 0x14: hidden sret CVector* at [esp+0x54], by-value CVector vPos at [esp+0x58..0x60], int bUseDefaultDir at [esp+0x64]; returns sret pointer in EAX). Local frame is 0x40 bytes (5 slots: vCamPos [esp+0x10..0x18], vTargetPos [esp+0x1c..0x24] overlapped with the 16-byte CQuaternion temporary from GetOrientation() at [esp+0x1c..0x2b], vDelta [esp+0x2c..0x34], vDefaultDir [esp+0x38..0x40], and temporary CVector [esp+0x44..0x4c]). vClipped is scalar-replaced into EDI/EBX/EBP.
 * 
 * Struct Layouts, Offsets & Callees: CCameraKingdom stores m_pTarget (+0x38, CTargetObject* with virtual GetPosition at vtable +0xac and GetOrientation at +0xb0), m_vTargetAnchor (+0x48), m_vOffset54 (+0x54), m_vOverrideAnchor (+0x60), m_vPrevPos (+0x6c), m_vCurPos (+0x78), m_fHeightDiff (+0x90), m_fDesiredDist (+0x94), m_fActualDist (+0x98), m_fZoomFactor (+0xa8), m_fBaseHeight (+0xc4), m_bHitWall (+0xe8), m_bAllowWallSlide (+0xec), and m_bResetFlag (+0xf0). Reads g_pAppManager->m_pServerInternal (+0xa0) -> GetCurrentArea() (0x00424700) -> CArea::m_vDefaultCameraDir (+0x50) and CArea::HasFlag(0x3c) (0x004b81f0). Calls Vector::Normalize (0x005c0a70), VectorMagnitude (0x005c0960), operator==(CVector,CVector) (0x005c2930), CQuaternion::GetYAxis (0x00412330), GetDesiredCameraHeight (0x00420910), ClipCamera (0x00420730), and GetCameraGroundHeight (0x0041eae0). Called by 0x00420f60, 0x00421cb0, and 0x004efcc0.
 * 
 * Edge Cases & Invariants: If GetCurrentArea() returns null or lacks flag 0x3c, or if m_vOverrideAnchor equals (0,0,0), m_vTargetAnchor is retained. Horizontal distance m_fActualDist is clamped to 2*m_fDesiredDist. When bUseDefaultDir is 0, an unused VectorMagnitude(m_vOffset54 - vTargetPos) call is preserved (result discarded) and excess distance past m_fDesiredDist is re-projected onto the sphere. Wall-slide nudges vCamPos back along normalized target forward Y-axis only when m_bHitWall && m_bAllowWallSlide && m_fDesiredDist - margin < m_fActualDist && |m_vCurPos - m_vPrevPos| > thresh.
 * 
 * MSVC .NET 2003 Codegen Rationale: Declaring CTargetObject::GetOrientation() to return a 16-byte CQuaternion by value causes MSVC 7.1 stack-slot coloring to overlap it with dead vTargetPos, extending that slot from 12B to 16B and producing the exact 0x40 frame with 4 extra bytes at -0x28. Default-constructing then assigning vDelta and vClipped prevents NRVO, forcing vDelta through the temp slot and scalar-replacing vClipped into EDI/EBX/EBP. Clamping via ternary (m_fActualDist < fMax) ? m_fActualDist : fMax produces exact fst/fcom/test ah,0x5/jnp/fstp, and splitting vCamPos.z = GetCameraGroundHeight(...); vCamPos.z += 1.0f; reproduces the exact L329-L334 lea/fadd/push/fstp schedule.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    void Normalize();
};

extern int __cdecl operator==(const CVector& lhs, const CVector& rhs);
extern float __cdecl VectorMagnitude(const CVector& v);

inline CVector operator-(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline CVector operator+(const CVector& a, const CVector& b) {
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline CVector operator*(const CVector& v, float s) {
    return CVector(v.x * s, v.y * s, v.z * s);
}

struct CQuaternion {
    float w, x, y, z;
    CVector GetYAxis() const;
};

struct CArea {
    unsigned char m_pad00[0x50];
    CVector m_vDefaultCameraDir;
    int HasFlag(int nFlag);
};

class CServerExoAppInternal {
public:
    CArea* GetCurrentArea();
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CServerExoAppInternal* m_pServerInternal;
};

extern CAppManager* g_pAppManager;

class CTargetObject {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42();
    virtual CVector GetPosition();
    virtual CQuaternion GetOrientation();
};

class CCameraKingdom {
public:
    unsigned char m_pad00[0x38];
    CTargetObject* m_pTarget;
    unsigned char m_pad3c[0x0c];
    CVector m_vTargetAnchor;
    CVector m_vOffset54;
    CVector m_vOverrideAnchor;
    CVector m_vPrevPos;
    CVector m_vCurPos;
    unsigned char m_pad84[0x0c];
    float m_fHeightDiff;
    float m_fDesiredDist;
    float m_fActualDist;
    unsigned char m_pad9c[0x0c];
    float m_fZoomFactor;
    unsigned char m_padac[0x18];
    float m_fBaseHeight;
    unsigned char m_padc8[0x20];
    int m_bHitWall;
    int m_bAllowWallSlide;
    int m_bResetFlag;

    float GetDesiredCameraHeight(CVector vCamPos, int bSmooth);
    CVector ClipCamera(const CVector& vPos);
    float GetCameraGroundHeight(const CVector& vPos);
    CVector GetCameraPosition(CVector vPos, int bUseDefaultDir);
};

CVector CCameraKingdom::GetCameraPosition(CVector vPos, int bUseDefaultDir) {
    CVector vCamPos(0.0f, 0.0f, 0.0f);

    CVector vDefaultDir = g_pAppManager->m_pServerInternal->GetCurrentArea()->m_vDefaultCameraDir;
    vDefaultDir.Normalize();

    CVector vTargetPos = m_vTargetAnchor;
    CArea* pArea = g_pAppManager->m_pServerInternal->GetCurrentArea();
    if (pArea && pArea->HasFlag(0x3c)) {
        if (!(m_vOverrideAnchor == CVector(0.0f, 0.0f, 0.0f))) {
            vTargetPos = m_vOverrideAnchor;
        }
    }

    CVector vDelta;
    vDelta = vTargetPos - vPos;
    vDelta.z = 0.0f;
    m_fActualDist = VectorMagnitude(vDelta);
    float fMax = m_fDesiredDist * 2.0f;
    m_fActualDist = (m_fActualDist < fMax) ? m_fActualDist : fMax;

    if (bUseDefaultDir) {
        vCamPos = vTargetPos - vDefaultDir * m_fDesiredDist;
    } else {
        vDelta.Normalize();
        vCamPos = vTargetPos - vDelta * m_fDesiredDist;
        VectorMagnitude(m_vOffset54 - vTargetPos);
        vCamPos = vCamPos - vDefaultDir * (1.0f - m_fZoomFactor);
        vDelta = vCamPos - vTargetPos;
        if (VectorMagnitude(vDelta) > m_fDesiredDist) {
            vDelta.Normalize();
            vCamPos = vTargetPos + vDelta * m_fDesiredDist;
        }
    }

    m_bHitWall = 0;
    vCamPos.z = GetDesiredCameraHeight(vCamPos, 1);
    CVector vClipped;
    vClipped = ClipCamera(vCamPos);

    if (m_bHitWall && m_bAllowWallSlide && (m_fDesiredDist - 0.5f) < m_fActualDist && VectorMagnitude(m_vCurPos - m_vPrevPos) > 0.05f) {
        CVector vForward = m_pTarget->GetOrientation().GetYAxis();
        vForward.Normalize();
        vCamPos = vCamPos - vForward;
        vCamPos = ClipCamera(vCamPos);
    } else {
        vCamPos = vClipped;
    }

    vCamPos.z = GetCameraGroundHeight(m_pTarget->GetPosition());
    vCamPos.z += 1.0f;
    m_bResetFlag = 0;
    vCamPos = ClipCamera(vCamPos);
    m_fHeightDiff = m_fBaseHeight - vCamPos.z;
    return vCamPos;
}
