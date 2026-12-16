// Function: je_ai_00401280
// Address:  0x00401280 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:10:29.064Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401280
/*
 * Notes:
 * CWalkMeshOwner::ForwardDelegateSlot4 (VA 0x00401280, 8 bytes, AI_Pathing_WalkMesh.cpp) is the third consecutive virtual-dispatch forwarding wrapper in Jade Empire's AI/pathing delegation triplet (0x00401260 dispatches vtable +0x08, 0x00401270 dispatches vtable +0x0C, and 0x00401280 dispatches vtable +0x10 on the same +0x5C delegate pointer), invoked by je_crt_004e13e0.
 * 
 * Calling Convention & Registers: Standard x86 __thiscall member method (this in ECX, 0 stack arguments, 0-byte local stack frame). Returns the callee's 32-bit result (or pointer/void status in EAX) transparently via an indirect tail jump without touching the stack frame.
 * 
 * Struct Layout & Offsets:
 * - CWalkMeshOwner: 0x5C-byte opaque prefix (m_pad00[0x5c]) followed by CWalkMeshDelegate* m_pDelegate at offset +0x5C.
 * - CWalkMeshDelegate: polymorphic interface with vtable pointer at +0x00 and the forwarded zero-argument virtual method at vtable slot 4 (offset +0x10).
 * - Caller: je_crt_004e13e0; sibling wrappers je_ai_00401260 (+0x08) and je_ai_00401270 (+0x0C) forward adjacent virtual slots on the same m_pDelegate member.
 * 
 * Edge Cases & Invariants: Assumes this->m_pDelegate (+0x5C) is non-null with a valid vtable pointer; performs no null validation or state mutation. Because ESP is untouched before the tail jump, any return value semantics of the virtual target pass straight through to the caller.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale:
 * Directly returning m_pDelegate->InvokeDelegateSlot4() from a non-virtual __thiscall method enables MSVC 7.1 tail-call optimization: mov ecx, DWORD PTR [ecx+0x5c]; mov eax, DWORD PTR [ecx]; jmp DWORD PTR [eax+0x10], matching all 3/3 instructions and 8/8 bytes at 100%.
 */

#include "je_common.h"

class CWalkMeshDelegate {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual int32_t InvokeDelegateSlot4() = 0;
};

class CWalkMeshOwner {
public:
    uint8_t m_pad00[0x5c];
    CWalkMeshDelegate* m_pDelegate;

    int32_t ForwardDelegateSlot4();
};

int32_t CWalkMeshOwner::ForwardDelegateSlot4() {
    return m_pDelegate->InvokeDelegateSlot4();
}
