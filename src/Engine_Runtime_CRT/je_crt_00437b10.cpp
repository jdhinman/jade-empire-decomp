// Function: je_crt_00437b10
// Address:  0x00437b10 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:07:32.503Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437b10
/*
 * Notes:
 * CCombatActor::IsFacingTarget (128 bytes) checks whether a combat actor's forward orientation aligns within a 60-degree cone of its current target's facing vector.
 * 
 * Parameters and struct layout:
 * - `this` (`CAurCombatActor` / `CCombatActor`):
 *   - `+0x04`: `m_pTarget` (`CCombatTarget*`), holding a 3D facing vector `m_vFacing` at `+0x50` (`x, y, z`).
 *   - `+0xa8`: `m_vForward` (`CVector3`), the actor's own 3D direction vector.
 * 
 * Algorithm and side effects:
 * 1. Copies `m_pTarget->m_vFacing` into a stack-local `CVector3` (`vTargetDir`) and normalizes it in place via `CVector3::Normalize()` (leaving `m_pTarget->m_vFacing` untouched).
 * 2. Normalizes `this->m_vForward` in place via `CVector3::Normalize()` (mutating the actor's stored forward vector).
 * 3. Computes the 3D dot product `fDot = vTargetDir.y * vFwd.y + vTargetDir.z * vFwd.z + vTargetDir.x * vFwd.x`.
 * 4. Returns `1` if `0.5f <= fDot <= 1.001f` (cos(60 deg) = 0.5, with a small 0.001 tolerance above 1.0 for floating-point rounding), and `0` otherwise.
 * 
 * Edge cases and codegen details:
 * - Initializing `int nRet = 1` before the `Normalize` calls causes MSVC 7.1 to allocate `nRet` in callee-saved `edi` (`mov edi, 1`), emitting `fcom 0.5f; test ah, 0x5; jnp` followed by `fcomp 1.001f; test ah, 0x41; je` with an inline `mov eax, edi` return path.
 * - Assumes `m_pTarget` is non-null prior to invocation.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    void Normalize();
};

struct CCombatTarget {
    unsigned char m_pad00[0x50];
    CVector3 m_vFacing;
};

struct CCombatActor {
    unsigned char m_pad00[0x4];
    CCombatTarget* m_pTarget;
    unsigned char m_pad08[0xa0];
    CVector3 m_vForward;

    int IsFacingTarget();
};

static __forceinline float Dot(const CVector3& a, const CVector3& b) {
    return a.y * b.y + a.z * b.z + a.x * b.x;
}

int CCombatActor::IsFacingTarget() {
    int nRet = 1;
    CVector3 vTargetDir = m_pTarget->m_vFacing;
    vTargetDir.Normalize();
    CVector3& vFwd = m_vForward;
    vFwd.Normalize();
    float fDot = Dot(vTargetDir, vFwd);
    if (fDot < 0.5f || fDot > 1.001f) {
        nRet = 0;
    }
    return nRet;
}
