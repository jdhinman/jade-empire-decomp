// Function: je_game_004f5580
// Address:  0x004f5580 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:31:36.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5580
/*
 * Notes:
 * sub_004f5580 (VA 0x004f5580, BioWare_GameLogic) is a 4-byte __thiscall accessor that returns a pointer to an embedded sub-object at offset +0x40. The Quaternion orientation interpretation is a guess based on Jade Empire's shared math types (je_common.h defines Quaternion), and nothing in the bytes confirms it: the function only computes this+0x40. Verify by checking whether callers read four floats (x, y, z, w) through it. Its neighbours at 0x004f5590 and 0x004f5650 are probably sibling accessors of the same class and may expose adjacent members. Modding cautions: writing through the pointer changes live object state and bypasses any setter logic (normalization, animation-system notification); a non-normalized quaternion written here can distort rendering. Valid only while the object lives. ABI: __thiscall, this in ECX, no stack arguments, plain ret, pointer in EAX.
 */

#include "je_common.h"

class CJadeCreature {
public:
    Quaternion* GetOrientation();

private:
    uint8_t m_pad00[0x40];
    Quaternion m_orientation;
};

Quaternion* CJadeCreature::GetOrientation()
{
    return &m_orientation;
}
