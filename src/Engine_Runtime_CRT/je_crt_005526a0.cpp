// Function: je_crt_005526a0
// Address:  0x005526a0 (175 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:45.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005526a0
/*
 * Notes:
 * Non-virtual destructor for a composite runtime/game object (`sub_005526a0`, 175 bytes) inheriting from a 0xd4-byte base subobject and containing seven non-trivial member subobjects destroyed in exact reverse declaration order under MSVC .NET 2003 `/EHsc` synchronous exception handling. Layout and destructor call order: `+0xde4` (`SlotSubObj m_slot4`, size `0x1f0`, callee `je_game_00513df0`, EH state 6), `+0xbf4` (`m_slot3`, `je_game_00513df0`, state 5), `+0xa04` (`m_slot2`, `je_game_00513df0`, state 4), `+0x814` (`m_slot1`, `je_game_00513df0`, state 3), `+0x624` (`m_slot0`, `je_game_00513df0`, state 2), `+0xd8` (`MidSubObj m_mid`, size `0x54c`, callee `je_crt_00523870`, state 1), `+0xd4` (`SmallSubObj m_small`, size `0x04`, callee `je_crt_00457d60`, state 0), and finally `+0x000` (`BaseSubObj`, size `0xd4`, callee `je_crt_0051e490`, state -1). ABI & codegen rationale: uses implicit `__thiscall` (`this` in `ecx`, preserved in `esi` and spilled to `[esp+0x4]` for SEH frame unwinding). Because the destructor body is empty, MSVC omits state 7 and starts directly at EH state 6 (`mov dword ptr [esp+0x10], 6`), narrowing subsequent decrements (`5..0`) to 1-byte `mov byte ptr [esp+0x10], imm8` writes before restoring `-1` and unlinking `fs:0x0`. The five `0x1f0`-byte slots are distinct member fields rather than a C array, since an array would emit an `eh vector destructor iterator` call instead of five separate EH states. Edge cases: no vtable pointer is written, confirming this destructor belongs to a non-polymorphic class or intermediate base whose vtable is managed elsewhere; if any member destructor throws, the SEH unwind table cleanly tears down all remaining lower-offset members and the base subobject.
 */

#include "je_common.h"

struct BaseSubObj {
    uint8_t m_data[0xd4];
    ~BaseSubObj();
};

struct SmallSubObj {
    uint32_t m_value;
    ~SmallSubObj();
};

struct MidSubObj {
    uint8_t m_data[0x54c];
    ~MidSubObj();
};

struct SlotSubObj {
    uint8_t m_data[0x1f0];
    ~SlotSubObj();
};

struct sub_005526a0 : BaseSubObj {
    SmallSubObj m_small;
    MidSubObj m_mid;
    SlotSubObj m_slot0;
    SlotSubObj m_slot1;
    SlotSubObj m_slot2;
    SlotSubObj m_slot3;
    SlotSubObj m_slot4;

    ~sub_005526a0();
};

sub_005526a0::~sub_005526a0() {
}
