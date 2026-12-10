// Function: je_render_005c2a90
// Address:  0x005c2a90 (314 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:21:27.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2a90
/*
 * Notes:
 * BezierQuat evaluates a cubic spherical Bezier (De Casteljau) quaternion curve over four control quaternions (`pqStart`, `pqCtrl1`, `pqCtrl2`, `pqEnd`) at parameter `fT`, writing the interpolated 4-float `CQuat` to `pOut` and returning `pOut`.
 * 
 * Parameters and calling convention:
 * - `__cdecl` returning `CQuat*` (`pOut` in `eax`):
 *   - `pOut` (`CQuat*`, `[esp+0x04]`): destination quaternion pointer.
 *   - `pqStart` (`const CQuat*`, `[esp+0x08]`): start endpoint quaternion.
 *   - `pqEnd` (`const CQuat*`, `[esp+0x0c]`): end endpoint quaternion.
 *   - `pqCtrl1` (`const CQuat*`, `[esp+0x10]`): first cubic control quaternion.
 *   - `pqCtrl2` (`const CQuat*`, `[esp+0x14]`): second cubic control quaternion.
 *   - `fT` (`float`, `[esp+0x18]`): interpolation parameter in `[0, 1]`.
 * - Callee `SlerpQuat(CQuat* pOut, CQuat qA, const CQuat* pqB, float fT)` (`0x5c1180`): `__cdecl` taking `qA` by 16-byte value and `pqB` by pointer (`add esp, 0x1c`).
 * 
 * Algorithm and codegen notes:
 * - Performs three first-level slerps (`qMid0 = Slerp(*pqStart, pqCtrl1, fT)`, `qMid1 = Slerp(*pqCtrl1, pqCtrl2, fT)`, `qMid2 = Slerp(*pqCtrl2, pqEnd, fT)`), two second-level slerps (`qMid0 = Slerp(qMid0, &qMid1, fT)`, `qMid1 = Slerp(qMid1, &qMid2, fT)`), and one final slerp directly into `pOut` (`Slerp(pOut, qMid0, &qMid1, fT)`).
 * - Grouping the three 16-byte intermediates in `CBezierWork` (`m_qMid1` at `-0x30`, `m_qMid0` at `-0x20`, `m_qMid2` at `-0x10`) matches the exact 48-byte (`sub esp, 0x30`) stack layout and all 114 instructions without hidden sret copy temporaries.
 */

#include "je_common.h"

struct CQuat {
    float x;
    float y;
    float z;
    float w;
};

struct CBezierWork {
    CQuat m_qMid1;
    CQuat m_qMid0;
    CQuat m_qMid2;
};

extern "C" CQuat* SlerpQuat(CQuat* pOut, CQuat qA, const CQuat* pqB, float fT);

extern "C" CQuat* BezierQuat(CQuat* pOut, const CQuat* pqStart, const CQuat* pqEnd, const CQuat* pqCtrl1, const CQuat* pqCtrl2, float fT) {
    CBezierWork work;
    SlerpQuat(&work.m_qMid0, *pqStart, pqCtrl1, fT);
    SlerpQuat(&work.m_qMid1, *pqCtrl1, pqCtrl2, fT);
    SlerpQuat(&work.m_qMid2, *pqCtrl2, pqEnd, fT);
    SlerpQuat(&work.m_qMid0, work.m_qMid0, &work.m_qMid1, fT);
    SlerpQuat(&work.m_qMid1, work.m_qMid1, &work.m_qMid2, fT);
    SlerpQuat(pOut, work.m_qMid0, &work.m_qMid1, fT);
    return pOut;
}
