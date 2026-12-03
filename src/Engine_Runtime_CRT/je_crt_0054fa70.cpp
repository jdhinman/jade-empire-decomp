// Function: je_crt_0054fa70
// Address:  0x0054fa70 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:49:11.634Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fa70
/*
 * Notes:
 * Purpose: Class destructor for a 0xa84-byte composite/derived object in Engine_Runtime_CRT.cpp, invoked by its scalar deleting destructor thunk (je_crt_0054fa50). It tears down five distinct member subobjects in reverse declaration order followed by the base subobject.
 * 
 * Struct Layout & Offsets:
 * - +0x000 (0xd4 / 212 bytes): Base subobject (or base + trailing POD fields up to 0xd4), destroyed last via je_crt_0051e490.
 * - +0x0d4 (0x1f0 / 496 bytes): m_slot0, destroyed via je_game_00513df0.
 * - +0x2c4 (0x1f0 / 496 bytes): m_slot1, destroyed via je_game_00513df0.
 * - +0x4b4 (0x1f0 / 496 bytes): m_slot2, destroyed via je_game_00513df0.
 * - +0x6a4 (0x1f0 / 496 bytes): m_slot3, destroyed via je_game_00513df0.
 * - +0x894 (0x1f0 / 496 bytes): m_slot4, destroyed via je_game_00513df0.
 * 
 * ABI & Codegen Rationale: Uses standard MSVC .NET 2003 __thiscall (this in ECX, 0 stack args, plain ret) compiled with /EHsc. Because the five 0x1f0-byte subobjects are declared as separate member fields rather than a C-style array [5], the compiler emits five explicit reverse-order destructor calls with individual SEH state transitions (dword 4, then byte stores 3, 2, 1, 0, then dword -1 before calling je_crt_0051e490) instead of calling __ehvec_dtor. The prologue allocates one stack slot (push ecx) and spills this (ESI) to [esp+0x4] for the SEH unwind thunks. No vtable store is emitted, indicating a non-polymorphic destructor.
 * 
 * Edge Cases: Under /EHsc, if any member destructor throws an exception, the registered fs:0x0 unwind handler destroys only the earlier remaining subobjects and the base class based on the current EH state at [esp+0x10]. Modders inspecting or patching instances of this object must preserve the 0x1f0 stride starting at +0x0d4 and the base layout at +0x000.
 */

#include "je_common.h"

struct BaseObject {
    uint8_t m_data[0xd4];
    ~BaseObject();
};

struct MemberObject {
    uint8_t m_data[0x1f0];
    ~MemberObject();
};

struct sub_0054fa70 : public BaseObject {
    MemberObject m_slot0;
    MemberObject m_slot1;
    MemberObject m_slot2;
    MemberObject m_slot3;
    MemberObject m_slot4;

    ~sub_0054fa70();
};

sub_0054fa70::~sub_0054fa70() {
}
