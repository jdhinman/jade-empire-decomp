// Function: je_crt_00469780
// Address:  0x00469780 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:43:37.740Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469780
/*
 * Notes:
 * CCollisionSpace::TestSegment(Vector3 vStart, Vector3 vEnd, SCollisionQueryResult* pResult) is a thin `__thiscall` forwarding entry point in the collision/spatial query subsystem that delegates a 3D line-segment intersection test to `TestSegmentInternal` (`0x469400`).
 * 
 * Parameters and calling convention:
 * - Implicit `this` (`ECX`): preserved unmodified and passed straight through to `TestSegmentInternal`.
 * - `vStart` (`[esp+0x4..0xc]`): 12-byte `Vector3` passed by value (segment start point).
 * - `vEnd` (`[esp+0x10..0x18]`): 12-byte `Vector3` passed by value (segment end point).
 * - `pResult` (`[esp+0x1c]`): pointer to `SCollisionQueryResult` whose first 32-bit field (`+0x0`) carries collision filter flags populated by callers (`0x467d50`, `0x467e60`).
 * - Callee cleans all 28 bytes (`0x1c`) of stack arguments with `ret 0x1c`, returning the callee's result directly in `EAX`.
 * 
 * Algorithm and codegen details:
 * No local frame or callee-saved registers are needed. MSVC .NET 2003 (`/O2`) pushes `pResult` first, then reserves 12 bytes with `sub esp, 0xc` and performs a 3-dword copy (`mov edx, esp` / `mov [edx+0/4/8], eax`) for `vEnd` followed by an identical 12-byte `sub esp, 0xc` copy for `vStart`, then invokes `TestSegmentInternal` (`0x469400`) and exits via `ret 0x1c`.
 */

#include "je_common.h"

struct SCollisionQueryResult
{
    uint32_t m_nFlags;
};

class CCollisionSpace
{
public:
    int TestSegmentInternal(Vector3 vStart, Vector3 vEnd, SCollisionQueryResult* pResult);
    int TestSegment(Vector3 vStart, Vector3 vEnd, SCollisionQueryResult* pResult);
};

int CCollisionSpace::TestSegment(Vector3 vStart, Vector3 vEnd, SCollisionQueryResult* pResult)
{
    return TestSegmentInternal(vStart, vEnd, pResult);
}
