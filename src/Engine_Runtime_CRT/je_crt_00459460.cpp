// Function: je_crt_00459460
// Address:  0x00459460 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:10.531Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459460
/*
 * Notes:
 * Purpose: sub_00459460 (je_crt_00459460, 9 bytes at 0x00459460 in Engine_Runtime_CRT.cpp) is a minimal __thiscall default constructor for a polymorphic C++ class with at least one virtual method and no base classes or member initializers, called by je_crt_0040c5c0, je_crt_0040ca50, je_crt_004593a0, and je_crt_00459400. Struct offsets: +0x00 (4 bytes) holds the vftable pointer (vfptr), written with the relocated address of the class's vtable. ABI and codegen rationale: Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), non-static member constructors take `this` in ECX with 0 stack arguments (plain `ret`) and return `this` in EAX. Moving ECX into EAX first and storing the vtable address via `[eax]` emits the exact 3-instruction 9-byte sequence (mov eax, ecx; mov DWORD PTR [eax], <addr>; ret) without a stack frame or /GS cookie. Edge cases: Caller must pass a valid, writable, non-null object pointer in ECX with at least 4 bytes allocated at offset 0x00; no exceptions are thrown and no member fields beyond vfptr are initialized.
 */

#include "je_common.h"

class sub_00459460 {
public:
    sub_00459460();
    virtual void Virt();
};

sub_00459460::sub_00459460() {
}
