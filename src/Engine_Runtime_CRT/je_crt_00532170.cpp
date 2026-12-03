// Function: je_crt_00532170
// Address:  0x00532170 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:35.282Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532170
/*
 * Notes:
 * Virtual call thunk / tail-call wrapper in Engine_Runtime_CRT.cpp at VA 0x00532170 (5 bytes). Accepts an object pointer in ECX (__thiscall or __fastcall with zero stack arguments), loads the vtable pointer from offset 0x00 ([ecx]), and tail-jumps directly to vtable slot 22 at offset 0x58 (jmp DWORD PTR [eax+0x58]). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oy, a direct virtual method invocation on the ECX object as the sole statement compiles into a sibling/tail indirect jump with no prologue or epilogue. Commonly generated for pointer-to-member vcall thunks (e.g. `vcall{88}`) or forwarding wrappers in the runtime/CRT layer.
 */

#include "je_common.h"

struct RuntimeInterface {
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
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
};

void __fastcall sub_00532170(RuntimeInterface* instance) {
    instance->Slot22();
}
