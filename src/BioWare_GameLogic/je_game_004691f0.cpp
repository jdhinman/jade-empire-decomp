// Function: je_game_004691f0
// Address:  0x004691f0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:08:55.637Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004691f0
/*
 * Notes:
 * Initializes or resets a 36-byte (0x24) walkmesh/collision line-segment intersection query descriptor (`CCollisionQueryResult::Initialize`) prior to dispatching a spatial intersection query against the area walkmesh.
 * 
 * Parameters & layout (`this` in ECX, `__thiscall`, callee cleans 8 bytes via `ret 0x8`):
 * - `nCollisionMask` (`[esp+0x10]`): 4-bit collision layer/filter bitmask; masked with `& 0xf` and stored at `+0x00` (`m_nCollisionMask`). Callers such as line-of-sight checks pass `0xffffffff` to enable all four filter bits.
 * - `nQueryFlags` (`[esp+0x14]`): query mode/option flags stored directly at `+0x04` (`m_nQueryFlags`).
 * - `+0x08` (`m_nReserved08`), `+0x0C` (`m_nReserved0C`), and `+0x20` (`m_nResultFlags`): cleared to `0`.
 * - `+0x10` (`m_nHitFaceIndex`): initialized to `-1` (`0xffffffff`) to indicate no walkmesh face/object has been hit yet.
 * - `+0x14..+0x1C` (`m_vIntersection`): 3-float intersection point (`CVector3`) reset to `(0.0f, 0.0f, 0.0f)`.
 * 
 * Codegen details: assigning a temporary `CVector3(0.0f, 0.0f, 0.0f)` to `m_vIntersection` causes MSVC 7.1 (`/O2 /Oy`) to allocate a 12-byte stack frame (`sub esp, 0xc`), advance `ecx` by `0x14`, and interleave the three zeroed dword stores to `[ecx+0..8]` (copying `eax` through `edx` for `y`) with the temporary's stack writes at `[esp+0..8]`.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CCollisionQueryResult {
public:
    uint32_t m_nCollisionMask;
    uint32_t m_nQueryFlags;
    uint32_t m_nReserved08;
    uint32_t m_nReserved0C;
    int32_t  m_nHitFaceIndex;
    CVector3 m_vIntersection;
    uint32_t m_nResultFlags;

    void Initialize(uint32_t nCollisionMask, uint32_t nQueryFlags);
};

void CCollisionQueryResult::Initialize(uint32_t nCollisionMask, uint32_t nQueryFlags) {
    m_nCollisionMask = nCollisionMask & 0xf;
    m_nQueryFlags = nQueryFlags;
    m_nHitFaceIndex = -1;
    m_nReserved08 = 0;
    m_nReserved0C = 0;
    m_nResultFlags = 0;
    m_vIntersection = CVector3(0.0f, 0.0f, 0.0f);
}
