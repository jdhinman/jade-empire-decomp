// Function: je_game_004f5650
// Address:  0x004f5650 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:39:52.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5650
/*
 * Notes:
 * sub_004f5650 (VA 0x004f5650, BioWare_GameLogic, Jade Empire: Special Edition) is a 4-byte __thiscall accessor that returns a pointer to the member at offset +0x28. It belongs to a cluster of address-of accessors on what is probably one class: this one (+0x28), sub_004f5590 (+0x3C) and sub_004f5580 (+0x40). The space between +0x28 and the next known member at +0x3C is 0x14 (20) bytes, so whatever starts here is at most 20 bytes, which fits a Vector3 (12 bytes) plus something else, or a Vector4/Quaternion (16 bytes) plus a dword. I declared it as a Vector3 facing vector using je_common.h's math types; the type, the name GetFacing and the class name CJadeCreature are inferences, not facts from the bytes. To confirm, check callers for a 3-float read (fld [eax], fld [eax+4], fld [eax+8]) versus a 4-float read through the returned pointer. Modding cautions: this pointer aliases live state. For a direction or orientation vector, writing a non-normalized value can skew movement or rendering math that assumes unit length, and writes bypass any setter that would notify the animation or AI systems. The pointer is valid only while the object lives and must not be freed. If the linker folded identical +0x28 accessors from other classes into this address, hooking it affects them too. ABI: __thiscall, this in ECX, no stack arguments, plain ret, pointer in EAX.
 */

#include "je_common.h"

class CJadeCreature {
public:
    Vector3* GetFacing();

private:
    uint8_t m_pad00[0x28];
    Vector3 m_facing;
};

Vector3* CJadeCreature::GetFacing()
{
    return &m_facing;
}
