// Function: je_game_004f5450
// Address:  0x004f5450 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:38.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5450
/*
 * Notes:
 * Subsystem & Role:
 * Spatial trigger/bounding-volume setter CTriggerBounds::SetOrigin in BioWare_GameLogic.cpp. Copies a 12-byte Vector3 coordinate into the object's m_vOrigin member at offset +0x08.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CTriggerBounds* with Vector3 m_vOrigin at +0x08.
 * - vOrigin ([esp+0x04]): const Vector3& new origin vector.
 * 
 * Algorithm & Side Effects:
 * 1. Offsets ECX by +0x08 to point to m_vOrigin.
 * 2. Transfers all three 32-bit float components from vOrigin via EDX/EAX and returns (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 generates the exact 9-instruction 3-dword copy with add ecx, 0x8 and ret 0x4.
 */

#include "je_common.h"

class CTriggerBounds {
public:
    unsigned char m_pad00[0x8];
    Vector3 m_vOrigin;

    void SetOrigin(const Vector3& vOrigin);
};

void CTriggerBounds::SetOrigin(const Vector3& vOrigin) {
    m_vOrigin = vOrigin;
}
