// Function: je_game_004b5f10
// Address:  0x004b5f10 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:00:23.808Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b5f10
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall constructor (VA 0x004B5F10, 90 bytes, plain ret, returns `this` in EAX) for a 108-byte (0x6C) structure composed of three consecutive 36-byte (0x24) sub-objects at offsets +0x00, +0x24, and +0x48 (called from `je_game_004ba9f0`). Each 36-byte sub-object holds two 32-bit scalar/pointer/flag fields at local offsets +0x00 and +0x04, followed by a 28-byte transform sub-object at local offset +0x08 (`Vector3` position at +0x08..+0x10 and a 4-float `Quaternion` orientation at +0x14..+0x20). During construction, the embedded transform constructors execute first for all three slots, zeroing each position vector and setting the first quaternion component (+0x14, +0x38, +0x5C) to 1.0f (`0x3f800000`) with the remaining three components zeroed in reverse order (`+0x20/+0x1C/+0x18`, `+0x44/+0x40/+0x3C`, `+0x68/+0x64/+0x60`), sharing `ecx=0` and `edx=0x3f800000` across all three inlined initializations. Afterward, the outer constructor body zeroes the +0x00 fields (`+0x00, +0x24, +0x48`) and then the +0x04 fields (`+0x04, +0x28, +0x4C`). Edge case: assumes `this` in ECX is non-null and leaves no uninitialized padding within the 0x6C span.
 */

#include "je_common.h"

struct Transform {
    Vector3 pos;
    Quaternion rot;
    Transform() {
        pos.x = 0.0f; pos.y = 0.0f; pos.z = 0.0f;
        rot.w = 0.0f; rot.z = 0.0f; rot.y = 0.0f; rot.x = 1.0f;
    }
};

struct SubNode {
    uint32_t f0;
    uint32_t f4;
    Transform xform;
};

struct GameLogicTriple {
    SubNode node0;
    SubNode node1;
    SubNode node2;
    GameLogicTriple();
};

GameLogicTriple::GameLogicTriple() {
    node0.f0 = 0;
    node1.f0 = 0;
    node2.f0 = 0;
    node0.f4 = 0;
    node1.f4 = 0;
    node2.f4 = 0;
}
