// Function: je_anim_004aaf50
// Address:  0x004aaf50 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:13:18.336Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf50
/*
 * Notes:
 * CAnimEntityInterface::ForwardSkeletonSlot37 (VA 0x004aaf50, 8 bytes, Animation_Skeleton.cpp) is a direct virtual-dispatch thunk / forwarding wrapper in the animation skeleton entity family, sitting directly adjacent to the virtual-slot predicate adapter series je_anim_004aaf00..je_anim_004aaf40 (which query vtable offsets +0x78 through +0x88 and normalize to 0/1).
 * 
 * Calling Convention & Registers: Standard x86 __thiscall member method (this in ECX, 0 stack arguments, 0-byte local stack frame). Preserves ECX unchanged for the target virtual method and forwards its return value in EAX transparently via an unconditional indirect tail jump.
 * 
 * Struct Layout & Vtable Offsets:
 * - CAnimEntityInterface: polymorphic class with its vtable pointer at offset +0x00. Declaring 37 preceding virtual slots (Slot00..Slot36, offsets +0x00..+0x90) places the dispatched virtual method QuerySkeletonSlot37 at vtable slot 37 (byte offset +0x94 = 37 * 4).
 * - Siblings: je_anim_004aaf00 (+0x78), je_anim_004aaf10 (+0x7C), je_anim_004aaf20 (+0x80), je_anim_004aaf30 (+0x84), je_anim_004aaf40 (+0x88), and je_anim_004aaf60..je_anim_004aaff0 form a contiguous block of animation/skeleton entity virtual accessors and adapters.
 * 
 * Edge Cases & Invariants: Assumes ECX points to a valid polymorphic object with an initialized vtable containing at least 38 entries; performs no null check, no boolean normalization, and no local state mutations.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * Returning QuerySkeletonSlot37() directly from a non-virtual __thiscall member function causes MSVC 7.1 to apply tail-call optimization on the virtual dispatch, loading the vtable pointer with mov eax, DWORD PTR [ecx] and tail-jumping via jmp DWORD PTR [eax+0x94] — an exact 2-instruction, 8-byte match with zero stack frame overhead.
 */

#include "je_common.h"

class CAnimEntityInterface {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual int32_t QuerySkeletonSlot37() = 0;

    int32_t ForwardSkeletonSlot37();
};

int32_t CAnimEntityInterface::ForwardSkeletonSlot37() {
    return QuerySkeletonSlot37();
}
