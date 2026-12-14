// Function: je_crt_0045bf70
// Address:  0x0045bf70 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:37.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0045bf70
/*
 * Notes:
 * Subsystem & Role:
 * Entity position setter CWaypoint::SetPosition. Stores a 12-byte 3D Vector3 passed by const reference into the object's position field at offset +0x3C while ignoring two additional 4-byte interface parameters.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CWaypoint* with Vector3 m_vPosition at +0x3C.
 * - vPos ([esp+0x04]): const Vector3& source coordinates.
 * - nUnused1, nUnused2: Unused 4-byte parameters (12 total bytes cleaned via ret 0xC).
 * 
 * Algorithm & Side Effects:
 * 1. Advances ECX by 0x3C to address m_vPosition.
 * 2. Copies x, y, and z dwords from vPos into m_vPosition and cleans 12 bytes of stack arguments via ret 0xC.
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 12-byte POD copy with ret 0xC and zero stack delta.
 */

#include "je_common.h"

class CWaypoint {
public:
    unsigned char m_pad00[0x3c];
    Vector3 m_vPosition;

    void SetPosition(const Vector3& vPos, int nUnused1, int nUnused2);
};

void CWaypoint::SetPosition(const Vector3& vPos, int nUnused1, int nUnused2) {
    m_vPosition = vPos;
}
