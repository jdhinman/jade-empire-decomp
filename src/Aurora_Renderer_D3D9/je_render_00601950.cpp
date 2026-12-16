// Function: je_render_00601950
// Address:  0x00601950 (1431 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:01:48.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00601950
/*
 * Notes:
 * Subsystem & Purpose:
 * PartDanglyBone::RotateOutOfCollisionCapsule (VA 0x00601950, 1,431 bytes, Aurora Renderer / Dangly-Bone Physics & Collision subsystem) computes the minimum rotation angle along a circular arc (around `pPivot` with axis `pAxis`, starting in unit direction `pStartDir`, up to `fMaxAngle`) required to rotate a dangly-bone collision sphere out of penetration with a `PartCollisionCapsule`. If the capsule is degenerate (segment length < 0.001f), it delegates directly to `PartDanglyBone::RotateOutOfCollisionSphere` (`0x00601090`).
 * 
 * Calling Convention & Registers:
 * Uses MSVC `__thiscall` (`this` = `PartDanglyBone*` in `ECX`, callee-cleaned `ret 0x18` for 6 stack arguments: `pCapsule`, `pPivot`, `pStartDir`, `pAxis`, `fMaxAngle`, `pfHitAngle`, local frame `sub esp, 0x98`, x87 FPU arithmetic with inline `fcos`/`fsin` via `/Oi`). Returns `int` in `EAX`: `0` on finding an escape angle (written to `*pfHitAngle`), `2` if no collision-free angle exists within `[0, fMaxAngle]`, or the forwarded status from `RotateOutOfCollisionSphere`.
 * 
 * Struct Layouts, Callees & Callers:
 * - `PartDanglyBone` (`CCameraCollision` in TU): `+0x04` pointer to bone/sphere descriptor (`+0x3C` `m_fArcRadius`, `+0x44` `m_fRadius`).
 * - `PartCollisionCapsule`: `+0x44` `m_vStart` (`CVector`), `GetEnd2()` (`0x005e3b60`), `GetRadius()` (`0x005e15a0`).
 * - Callees: `PartCollisionCapsule::GetEnd2` (`0x005e3b60`), `VectorLength` (`0x005c09a0`), `RotateOutOfCollisionSphere` (`0x00601090`), `CVector::DivideBy` (`0x005c0cc0`), `PartCollisionCapsule::GetRadius` (`0x005e15a0`), `VectorCross` (`0x005c0c00`), and `ProjectPerp` (`0x00600780`).
 * - Caller: `je_render_00607be0` (dangly-bone collision solver).
 * 
 * Edge Cases & Invariants:
 * - Constructs an orthonormal capsule frame `(vSide, vOrtho, vCapDir)` and projects the arc motion `(pStartDir, pAxis x pStartDir)` and `pPivot - m_vStart` into 8 precomputed dot products (`fDot0..fDot7`).
 * - Performs a coarse sweep in 5-degree steps (`0.08726646f` rad, clamped to `fMaxAngle`) testing point-vs-capsule distance against `(rCapsule + rSphere)^2`. If an exterior point is found, refines the exit angle via binary search until the bracket width drops below 0.1 degrees (`0.0017453292f` rad).
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * Zero-initializing `CVector vSide(0.0f, 0.0f, 0.0f);` alongside the other top-of-function vectors (matching BioWare's default `Vector()` constructor) causes `c1xx` to emit `vSide`'s symbol reference before `vStartDir` and `vRelPivot`; because `&vSide` is never taken, MSVC dead-store-eliminates the zero-init while keeping `sym_id(vSide) < sym_id(vStartDir), sym_id(vRelPivot) < sym_id(vCross1)`, making `c2.dll`'s commutative `fmul` canonicalizer order all 8 dot products (`fDot0..fDot7`) identically to the target binary for a 100% (389/389 instruction, 1,431-byte) match.
 */

#include <math.h>

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    void DivideBy(float fDiv);
};

static inline float Dot(const CVector& a, const CVector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

extern "C" float VectorLength(const CVector* pVec);
extern "C" CVector VectorCross(const CVector* pA, const CVector* pB);
extern "C" void ProjectPerp(CVector* pOut, const CVector* pAxis, const CVector* pVec);

struct CCollisionCapsule {
    unsigned char m_pad00[0x44];
    CVector m_vStart; // +0x44

    const CVector* GetEndPoint();
    float GetRadius();
};

struct CCameraSphere {
    unsigned char m_pad00[0x3c];
    float m_fArcRadius; // +0x3c
    unsigned char m_pad40[0x04];
    float m_fRadius;    // +0x44
};

struct CCameraCollision {
    unsigned char m_pad00[0x04];
    CCameraSphere* m_pSphere; // +0x04

    int SweepArcSphere(
        CCollisionCapsule* pCapsule,
        const CVector* pPivot,
        const CVector* pStartDir,
        const CVector* pAxis,
        float fMaxAngle,
        float* pfHitAngle);

    int SweepArcCapsule(
        CCollisionCapsule* pCapsule,
        const CVector* pPivot,
        const CVector* pStartDir,
        const CVector* pAxis,
        float fMaxAngle,
        float* pfHitAngle);
};

static __forceinline bool IsOutsideCapsule(float fX, float fY, float fZ, float fCapLen, float fRadiusSq) {
    float fY2 = fY * fY;
    float fX2 = fX * fX;
    if (fX2 + fY2 >= fRadiusSq) {
        return true;
    }
    if (fZ < 0.0f) {
        if (fZ * fZ + fX2 + fY2 >= fRadiusSq) {
            return true;
        }
    }
    if (fZ > fCapLen) {
        float fDz = fZ - fCapLen;
        if (fDz * fDz + fX2 + fY2 >= fRadiusSq) {
            return true;
        }
    }
    return false;
}

int CCameraCollision::SweepArcCapsule(
    CCollisionCapsule* pCapsule,
    const CVector* pPivot,
    const CVector* pStartDir,
    const CVector* pAxis,
    float fMaxAngle,
    float* pfHitAngle)
{
    CVector vOrtho(0.0f, 0.0f, 0.0f);
    CVector vCapDir(0.0f, 0.0f, 0.0f);
    CVector vSide(0.0f, 0.0f, 0.0f);
    CVector vStartDir(0.0f, 0.0f, 0.0f);
    CVector vRelPivot(0.0f, 0.0f, 0.0f);

    vCapDir = *pCapsule->GetEndPoint() - pCapsule->m_vStart;
    float fCapLen = VectorLength(&vCapDir);
    if (fCapLen < 0.001f) {
        return SweepArcSphere(pCapsule, pPivot, pStartDir, pAxis, fMaxAngle, pfHitAngle);
    }

    vCapDir.DivideBy(fCapLen);

    float fArcRadius = m_pSphere->m_fArcRadius;
    float fSphereRadius = m_pSphere->m_fRadius;
    float fCombinedRadius = pCapsule->GetRadius() + fSphereRadius;

    vStartDir = *pStartDir;
    CVector vCross1;
    vCross1 = VectorCross(pAxis, &vStartDir);

    vRelPivot = *pPivot - pCapsule->m_vStart;
    ProjectPerp(&vOrtho, &vCapDir, &vRelPivot);
    vSide = VectorCross(&vOrtho, &vCapDir);

    float fDot0 = Dot(vRelPivot, vCapDir);
    float fDot1 = Dot(vRelPivot, vSide);
    float fLow = 0.0f;
    float fDot2 = Dot(vStartDir, vSide);
    float fDot3 = Dot(vStartDir, vOrtho);
    float fDot4 = Dot(vStartDir, vCapDir);
    float fDot5 = Dot(vCross1, vSide);
    float fDot6 = Dot(vCross1, vOrtho);
    float fDot7 = Dot(vCross1, vCapDir);

    float fRadiusSq = fCombinedRadius * fCombinedRadius;

    bool bFound = false;
    bool bDone = false;
    float fAngle = 0.08726646f;

    do {
        if (fAngle >= fMaxAngle) {
            fAngle = fMaxAngle;
            bDone = true;
        }
        float fCos = (float)cos(fAngle);
        float fSin = (float)sin(fAngle);
        float fX = (fSin * fDot5 + fCos * fDot2) * fArcRadius + fDot1;
        float fY = (fSin * fDot6 + fCos * fDot3) * fArcRadius;
        float fZ = (fSin * fDot7 + fCos * fDot4) * fArcRadius + fDot0;

        if (IsOutsideCapsule(fX, fY, fZ, fCapLen, fRadiusSq)) {
            bFound = true;
            bDone = true;
        }
        fAngle += 0.08726646f;
    } while (!bDone);

    if (!bFound) {
        return 2;
    }

    while (fLow + 0.0017453292f < fAngle) {
        float fMid = (fAngle + fLow) * 0.5f;
        float fCos = (float)cos(fMid);
        float fSin = (float)sin(fMid);
        float fX = (fSin * fDot5 + fCos * fDot2) * fArcRadius + fDot1;
        float fY = (fSin * fDot6 + fCos * fDot3) * fArcRadius;
        float fZ = (fSin * fDot7 + fCos * fDot4) * fArcRadius + fDot0;

        if (!IsOutsideCapsule(fX, fY, fZ, fCapLen, fRadiusSq)) {
            fLow = fMid;
        } else {
            fAngle = fMid;
        }
    }

    *pfHitAngle = fAngle;
    return 0;
}
