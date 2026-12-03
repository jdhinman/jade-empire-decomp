// Function: je_game_004b2c70
// Address:  0x004b2c70 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:31:35.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2c70
/*
 * Notes:
 * sub_004b2c70 (VA 0x004b2c70, BioWare_GameLogic) is a 4-byte __thiscall accessor that returns a pointer to an embedded sub-object at offset +0x58 of its object. It does not load anything; it computes this+0x58. The member is written as a Vector3 position on a game object, which is a guess: Aurora game objects expose position/orientation vectors through pointer-returning accessors like this, but any struct at +0x58 gives the same bytes. Confirm it by checking whether callers read three floats through the result. Modding cautions: the pointer aliases live object state. Writing through it moves the object without the engine's usual bookkeeping (area/collision updates, network or save dirty flags), so prefer the engine's setter if one exists. The pointer is valid only while the object lives. ABI: __thiscall, this in ECX, no stack arguments, plain ret, pointer in EAX.
 */

#include "je_common.h"

class CJadeGameObject {
public:
    Vector3* GetPosition();

private:
    uint8_t m_pad00[0x58];
    Vector3 m_position;
};

Vector3* CJadeGameObject::GetPosition()
{
    return &m_position;
}
