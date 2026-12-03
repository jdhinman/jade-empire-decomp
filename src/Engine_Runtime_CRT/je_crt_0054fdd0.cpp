// Function: je_crt_0054fdd0
// Address:  0x0054fdd0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:48:55.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054fdd0
/*
 * Notes:
 * Purpose: C++ destructor (sub_0054fdd0 / je_crt_0054fdd0, 143 bytes) for a derived class whose destructor body is empty and whose sole responsibility is tearing down five embedded member subobjects followed by its base subobject in strict reverse construction order.
 * 
 * Struct Layout & Offsets (total size 0xa84 bytes):
 * - +0x000 (size 0xd4): Base subobject (BaseObj) destroyed last via je_crt_0051e490.
 * - +0x0d4 (size 0x1f0): m_slot0 (SubObj), destroyed via je_game_00513df0.
 * - +0x2c4 (size 0x1f0): m_slot1 (SubObj), destroyed via je_game_00513df0.
 * - +0x4b4 (size 0x1f0): m_slot2 (SubObj), destroyed via je_game_00513df0.
 * - +0x6a4 (size 0x1f0): m_slot3 (SubObj), destroyed via je_game_00513df0.
 * - +0x894 (size 0x1f0): m_slot4 (SubObj), destroyed first via je_game_00513df0.
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), this uses the standard __thiscall member-function convention (this in ECX, 0 stack args, plain ret). Under /EHsc with frame-pointer omission (/Oy), the compiler establishes an fs:0 SEH frame, saves this in ESI and spills it to [esp+0x4] for exception-unwinding funclets, and steps the EH try-level state from 4 down to 0 using compact byte writes (mov byte ptr [esp+0x10], N) after the initial dword store of 4, then resets state to -1 (0xffffffff) prior to calling the base destructor. The unrolled sequence with five distinct EH states confirms the five 0x1f0-byte fields are separate member declarations rather than a C array (which would invoke an EH vector destructor helper).
 * 
 * Edge Cases & Modding Notes: Because the destructor installs a full EH frame, any exception thrown by a SubObj destructor will properly unwind all remaining earlier SubObj slots and the BaseObj subobject. Modders extending this class or modifying SubObj size (0x1f0) or BaseObj size (0xd4) must preserve alignment and update any callers expecting the 0xa84-byte object footprint.
 */

#include "je_common.h"

struct BaseObj {
    uint8_t pad[0xd4];
    ~BaseObj();
};

struct SubObj {
    uint8_t pad[0x1f0];
    ~SubObj();
};

struct sub_0054fdd0 : public BaseObj {
    SubObj m_slot0;
    SubObj m_slot1;
    SubObj m_slot2;
    SubObj m_slot3;
    SubObj m_slot4;

    ~sub_0054fdd0();
};

sub_0054fdd0::~sub_0054fdd0() {
}
