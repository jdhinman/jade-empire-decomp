// Function: je_res_00665c60
// Address:  0x00665c60 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:06.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665c60
/*
 * Notes:
 * Purpose: In Resource_Scripting.cpp, sub_00665c60 is an 8-byte forwarding method that delegates directly to a zero-argument member function on an embedded subobject (CSubObject m_sub). Struct layout & offsets: m_sub resides at byte offset 0x58 (88 bytes) relative to the enclosing object's this pointer (preceded by 0x58 bytes of base/member fields). ABI & codegen rationale: Non-static C++ member functions use __thiscall (this in ECX, zero stack parameters here, yielding 0 callee-popped stack bytes). Under /O2 /Ob2 /Oy, MSVC applies sibling/tail-call optimization by adjusting ECX in place (add ecx, 0x58) to point to &this->m_sub and emitting an unconditional relative jump (jmp <rel>) to CSubObject::Helper without creating a stack frame. Edge cases: This assumes a valid non-null this pointer on entry, since 0x58 is added unconditionally prior to the jump; a multiple-inheritance secondary base class starting at +0x58 produces identical machine code.
 */

#include "je_common.h"

struct CSubObject {
    void Helper();
};

struct CResourceScripting {
    uint8_t pad[0x58];
    CSubObject m_sub;
    void sub_00665c60();
};

void CResourceScripting::sub_00665c60() {
    m_sub.Helper();
}
