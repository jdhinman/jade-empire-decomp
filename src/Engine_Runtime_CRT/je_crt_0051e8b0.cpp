// Function: je_crt_0051e8b0
// Address:  0x0051e8b0 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:59.110Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051e8b0
/*
 * Notes:
 * Purpose: Virtual dispatch thunk (vcall thunk / tail-call wrapper) in Engine_Runtime_CRT.cpp (VA 0x0051e8b0, 5 bytes) that loads the vtable pointer from the object in ECX and tail-jumps to vtable slot 12 (offset +0x30). Struct offsets: +0x00 holds the polymorphic vftable pointer (`RuntimeInterface**`), and vtable offset +0x30 (slot index 12) holds the target virtual method pointer. Calling convention: 32-bit x86 __thiscall / __fastcall with `this` in ECX and zero stack arguments; because the tail jump preserves ECX and the return address on the stack, this thunk transparently forwards any register or stack arguments to the underlying virtual function. VC7.1 codegen idioms: Under MSVC .NET 2003 (/O2 /Oy), tail-calling a virtual member function through a pointer in ECX produces the canonical 5-byte sequence `mov eax, [ecx]; jmp [eax+0x30]`.
 */

#include "je_common.h"

class RuntimeInterface {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void DispatchSlot12() = 0;
};

void __fastcall sub_0051e8b0(RuntimeInterface* instance) {
    instance->DispatchSlot12();
}
