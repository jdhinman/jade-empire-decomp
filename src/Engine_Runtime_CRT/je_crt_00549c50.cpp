// Function: je_crt_00549c50
// Address:  0x00549c50 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:22.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00549c50
/*
 * Notes:
 * Purpose: Non-virtual C++ composite class destructor in Engine_Runtime_CRT.cpp (159 bytes, 35 instructions) that tears down six non-trivial member subobjects in reverse declaration order before invoking its base class destructor at offset 0x0.
 * 
 * Struct Layout and Callee Mapping:
 * - +0x000 (size 0xd4 / 212 B): RuntimeBase base subobject (destroyed last via je_crt_0051e490 at EH state -1).
 * - +0x0d4 (size 0x1f0 / 496 B): m_gameSub0 (GameSubObject, destroyed via je_game_00513df0 at EH state 0).
 * - +0x2c4 (size 0x1f0 / 496 B): m_gameSub1 (GameSubObject, destroyed via je_game_00513df0 at EH state 1).
 * - +0x4b4 (size 0x1f0 / 496 B): m_gameSub2 (GameSubObject, destroyed via je_game_00513df0 at EH state 2).
 * - +0x6a4 (size 0x22c / 556 B): m_midSub0 (RuntimeMidObject, destroyed via je_crt_00522120 at EH state 3).
 * - +0x8d0 (size 0x22c / 556 B): m_midSub1 (RuntimeMidObject, destroyed via je_crt_00522120 at EH state 4).
 * - +0xafc (size >= 4 B): m_tailSub (RuntimeTailObject, destroyed first via je_crt_00523870 at EH state 5).
 * 
 * ABI and Codegen Rationale: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), this __thiscall destructor takes `this` in ECX (preserved in ESI and spilled to [esp+0x4] for C++ EH unwind funclets) with 0 stack arguments. Because the destructor body itself has no throwing statements, the compiler enters EH state 5 directly via a 32-bit store to [esp+0x10], then uses compact 8-bit `mov byte ptr [esp+0x10]` stores for states 4 down to 0 before writing 0xffffffff prior to the base destructor call. There is no vftable pointer reset, confirming no virtual functions are declared on this class, and the repeated 0x1f0 and 0x22c subobjects are individual fields rather than C arrays (which would call the EH vector destructor iterator).
 * 
 * Edge Cases for Modding: If any member destructor throws an exception, the registered fs:0x0 EH handler unwinds all remaining earlier subobjects and the base class cleanly according to the state slot at [esp+0x10]. Any structural mod changing the size of RuntimeBase, GameSubObject, or RuntimeMidObject will shift all subsequent offsets and must be kept consistent with the corresponding constructor and every field accessor.
 */

#include "je_common.h"

struct RuntimeBase {
    uint8_t m_data[0xd4];
    ~RuntimeBase();
};

struct GameSubObject {
    uint8_t m_data[0x1f0];
    ~GameSubObject();
};

struct RuntimeMidObject {
    uint8_t m_data[0x22c];
    ~RuntimeMidObject();
};

struct RuntimeTailObject {
    uint8_t m_data[4];
    ~RuntimeTailObject();
};

struct sub_00549c50 : public RuntimeBase {
    GameSubObject m_gameSub0;
    GameSubObject m_gameSub1;
    GameSubObject m_gameSub2;
    RuntimeMidObject m_midSub0;
    RuntimeMidObject m_midSub1;
    RuntimeTailObject m_tailSub;
    ~sub_00549c50();
};

sub_00549c50::~sub_00549c50() {}
