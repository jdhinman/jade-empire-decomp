// Function: je_game_0041e870
// Address:  0x0041e870 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:09:41.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e870
/*
 * Notes:
 * CGameTransformNode::SetPosition copies a 3D CVector passed by value into the node's position vector member at offset +0x14.
 * 
 * Subsystem & Parameters:
 * - Part of the game object / spatial transform subsystem (__thiscall, cleans 0x0C bytes via ret 0xC).
 * - Takes CVector vPosition (three 32-bit floats at [esp+0x4], [esp+0x8], [esp+0xC]); returns void.
 * 
 * Key Struct Layout & Offsets:
 * - +0x14..+0x1F: m_vPosition (12-byte CVector: x at +0x14, y at +0x18, z at +0x1C).
 * 
 * Algorithm & Side Effects:
 * - Copies the three 32-bit components from the stack argument into [ecx+0x14], [ecx+0x18], and [ecx+0x1C] using integer mov instructions and returns via ret 0xC.
 * - No validation, normalization, or dirty-flag updates are performed.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), trivial 12-byte struct assignment m_vPosition = vPosition schedules loads in eax/edx/eax interleaved with stores to [ecx+0x14], [ecx+0x18], [ecx+0x1C], matching all 7 instructions identically.
 */

class CGameTransformNode {
public:
    unsigned char m_pad00[0x14];
    float m_fX;
    float m_fY;
    float m_fZ;

    void SetPosition(float fX, float fY, float fZ);
};

void CGameTransformNode::SetPosition(float fX, float fY, float fZ)
{
    m_fX = fX;
    m_fY = fY;
    m_fZ = fZ;
}
