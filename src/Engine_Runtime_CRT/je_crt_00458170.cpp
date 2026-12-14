// Function: je_crt_00458170
// Address:  0x00458170 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:36.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00458170
/*
 * Notes:
 * Subsystem & Role:
 * World-object position setter CGameAreaObject::SetPosition. Copies a 12-byte 3D position vector from the const reference parameter into the object's embedded Vector3 member at offset +0x60.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGameAreaObject* with Vector3 m_vPosition at +0x60.
 * - vPos ([esp+0x04]): const Vector3& source 3D coordinates.
 * 
 * Algorithm & Side Effects:
 * 1. Advances ECX by 0x60 to point to m_vPosition.
 * 2. Copies all three 32-bit float components (x, y, z) using integer mov instructions through EDX and EAX, then returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 expands the 12-byte POD Vector3 struct assignment into three dword loads/stores with add ecx, 0x60, matching all 9 instructions identically.
 */

#include "je_common.h"

class CGameAreaObject {
public:
    unsigned char m_pad00[0x60];
    Vector3 m_vPosition;

    void SetPosition(const Vector3& vPos);
};

void CGameAreaObject::SetPosition(const Vector3& vPos) {
    m_vPosition = vPos;
}
