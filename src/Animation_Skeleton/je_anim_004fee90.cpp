// Function: je_anim_004fee90
// Address:  0x004fee90 (6 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:09:14.941Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fee90
/*
 * Notes:
 * Simple 32-bit field getter in Animation_Skeleton.cpp (VA 0x004fee90, 6 bytes). Uses MSVC .NET 2003 (cl.exe 13.10.3077) __thiscall calling convention with `this` in ECX and one 4-byte stack argument cleaned by the callee (`ret 0x4`). The stack parameter is unused in this implementation (typical of a virtual method override in a skeleton/animation controller hierarchy where a base class or sibling override inspects the argument). Returns the 32-bit member at offset +0x40 directly in EAX via `mov eax, DWORD PTR [ecx+0x40]`. Modders inspecting skeleton node structures can read offset +0x40 as a cached 4-byte handle or field.
 */

#include "je_common.h"

class AnimationSkeletonNode {
public:
    uint8_t m_pad00[0x40];
    uint32_t m_boneData;

    uint32_t sub_004fee90(uint32_t unusedArg) const;
};

uint32_t AnimationSkeletonNode::sub_004fee90(uint32_t unusedArg) const {
    (void)unusedArg;
    return m_boneData;
}
