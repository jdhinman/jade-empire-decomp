// Function: je_crt_004784e0
// Address:  0x004784e0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:14:15.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004784e0
/*
 * Notes:
 * Null-guarded copy helper CWaypointTransform::CopyFrom in Engine_Runtime_CRT.cpp (called by game logic at 0x0047a5f0) that copies a 28-byte (0x1c) spatial transform record consisting of two 3D vectors and a trailing 32-bit state/flags word.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CWaypointTransform*`): destination transform structure:
 *   - `+0x00..+0x08`: `m_vPosition` (`Vector3`, 12 bytes).
 *   - `+0x0c..+0x14`: `m_vOrientation` (`Vector3`, 12 bytes).
 *   - `+0x18`: `m_nFlags` (`uint32_t`, 4 bytes).
 * - `pSource` (stack arg `[esp+4]`, callee-cleaned `ret 0x4`): pointer to source `CWaypointTransform`, safely checked for `NULL`.
 * 
 * Algorithm & Side Effects:
 * 1. If `pSource == NULL`, returns immediately without modifying `this` or saving callee-saved registers.
 * 2. Copies `m_nFlags` (`+0x18`), then assigns `m_vOrientation` (`+0x0c..+0x14`), and finally assigns `m_vPosition` (`+0x00..+0x08`).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2` performs the null check and `+0x18` dword copy before lazily pushing `ESI`/`EDI` for the `+0x0c` 12-byte struct copy (`lea edx, [eax+0xc]; lea esi, [ecx+0xc]`), then unrolls the `+0x00` 12-byte copy using `EDX`/`EAX` and interleaves `pop edi` before the final store `[ecx+0x8]`.
 */

#include "je_common.h"

class CWaypointTransform {
public:
    Vector3 m_vPosition;
    Vector3 m_vOrientation;
    uint32_t m_nFlags;

    void CopyFrom(const CWaypointTransform* pSource);
};

void CWaypointTransform::CopyFrom(const CWaypointTransform* pSource) {
    if (pSource) {
        m_nFlags = pSource->m_nFlags;
        m_vOrientation = pSource->m_vOrientation;
        m_vPosition = pSource->m_vPosition;
    }
}
