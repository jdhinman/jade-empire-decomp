// Function: je_game_00467d50
// Address:  0x00467d50 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:40:45.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00467d50
/*
 * Notes:
 * Purpose: Performs a guarded 3D raycast / segment collision query through an area collision interface (`BioWare_GameLogic.cpp`, VA 0x00467d50, 137 bytes), returning 1 on hit and 0 on miss or inactive state.
 * 
 * Struct Offsets & Vtable Layout:
 * - `CAreaCollision` (`this` in ECX): `+0x30` (`uint32_t m_nField30`, baseline/sentinel state), `+0x34` (`CCollisionInterface* m_pCollision`, collision subsystem object), `+0x44` (`uint32_t m_nField44`, active state compared against `+0x30`).
 * - `CCollisionInterface` (pointed to by `this+0x34`): vtable `+0x4c` (slot 19, `GetMaskB`) and vtable `+0x58` (slot 22, `GetMaskA`) return collision layer bitmasks; non-virtual `__thiscall` method `RayCast` (`je_crt_00469780`) takes `(Vector3 vStart, Vector3 vEnd, RayHitInfo* pHit)` and returns non-zero on intersection.
 * - `RayHitInfo` (`pHit`, stack arg 6): `+0x00` (`uint32_t m_nFlags`) receives the OR-combined mask, and `+0x04` (`int m_nType`) is initialized to `1` before the raycast call.
 * 
 * ABI & Codegen Rationale:
 * - `__thiscall` member function taking 9 DWORDs (`ret 0x24`): `Vector3 vStart` (12 B, by value), `Vector3 vEnd` (12 B, by value), `RayHitInfo* pHit` (4 B), `int bFlagA` (4 B), and `int bFlagB` (4 B). Passing both `Vector3` parameters by value reproduces the exact two `sub esp, 0xc` 3-DWORD copy sequences before calling `je_crt_00469780`.
 * - Declaring `int bHit = 0;` prior to the `if (m_nField44 != m_nField30)` guard causes MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-`) to allocate `ebx` for `bHit` (`push ebx; xor ebx, ebx`) and emit `test eax, eax; mov eax, 1; jne ...; mov eax, ebx`, matching all callee-saved pushes and `[esp+...]` offsets verbatim.
 * 
 * Edge Cases:
 * - When `m_nField44 == m_nField30`, the function returns 0 immediately without dereferencing `m_pCollision` or writing to `pHit`.
 * - When both `bFlagA` and `bFlagB` are 0, neither virtual getter is invoked and `pHit->m_nFlags` is written as 0 before `RayCast` is called.
 * - Caller must provide a valid non-null `pHit` whenever `m_nField44 != m_nField30`.
 */

#include "je_common.h"

struct RayHitInfo {
    uint32_t m_nFlags;
    int m_nType;
};

class CCollisionInterface {
public:
    virtual void vfn_00() = 0;
    virtual void vfn_04() = 0;
    virtual void vfn_08() = 0;
    virtual void vfn_0c() = 0;
    virtual void vfn_10() = 0;
    virtual void vfn_14() = 0;
    virtual void vfn_18() = 0;
    virtual void vfn_1c() = 0;
    virtual void vfn_20() = 0;
    virtual void vfn_24() = 0;
    virtual void vfn_28() = 0;
    virtual void vfn_2c() = 0;
    virtual void vfn_30() = 0;
    virtual void vfn_34() = 0;
    virtual void vfn_38() = 0;
    virtual void vfn_3c() = 0;
    virtual void vfn_40() = 0;
    virtual void vfn_44() = 0;
    virtual void vfn_48() = 0;
    virtual uint32_t GetMaskB() = 0;
    virtual void vfn_50() = 0;
    virtual void vfn_54() = 0;
    virtual uint32_t GetMaskA() = 0;

    int RayCast(Vector3 vStart, Vector3 vEnd, RayHitInfo* pHit);
};

class CAreaCollision {
public:
    uint8_t m_pad00[0x30];
    uint32_t m_nField30;
    CCollisionInterface* m_pCollision;
    uint8_t m_pad38[0x0c];
    uint32_t m_nField44;

    int sub_00467d50(Vector3 vStart, Vector3 vEnd, RayHitInfo* pHit, int bFlagA, int bFlagB);
};

int CAreaCollision::sub_00467d50(Vector3 vStart, Vector3 vEnd, RayHitInfo* pHit, int bFlagA, int bFlagB) {
    int bHit = 0;
    if (m_nField44 != m_nField30) {
        CCollisionInterface* pCollision = m_pCollision;
        uint32_t nFlags = 0;
        if (bFlagA) {
            nFlags |= pCollision->GetMaskA();
        }
        if (bFlagB) {
            nFlags |= pCollision->GetMaskB();
        }
        pHit->m_nFlags = nFlags;
        pHit->m_nType = 1;
        if (pCollision->RayCast(vStart, vEnd, pHit)) {
            bHit = 1;
        }
    }
    return bHit;
}
