// Function: je_game_004ace20
// Address:  0x004ace20 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:46.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ace20
/*
 * Notes:
 * MSVC compiler-generated scalar deleting destructor for a BioWare game-logic base interface class with an empty inline virtual destructor (`CSWGameInterface::~CSWGameInterface`, vtable slot 0 in `BioWare_GameLogic.cpp`).
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, single 32-bit unsigned flags parameter (`nFlags`) passed on the stack at `[esp+0x4]` on entry, cleaned up by callee (`ret 0x4`).
 * - Returns the original `this` pointer in EAX.
 * 
 * Algorithm and side effects:
 * 1. Tests bit 0 of `nFlags` (`test byte ptr [esp+0x4], 1`) immediately on entry before modifying the stack, preserving the zero flag across the register setup.
 * 2. Saves ESI on the stack, copies `this` from ECX into ESI, and writes the class's vtable pointer into `[esi]` (inlined trivial destructor body).
 * 3. Branches on the previously computed zero flag (`je`): if bit 0 of `nFlags` is set (`delete` call site), passes `this` to global `operator delete` and pops the 4-byte `__cdecl` argument; otherwise skips heap deallocation.
 * 4. Moves `this` into EAX, restores ESI, and returns via `ret 0x4`.
 * 
 * Edge cases and codegen notes:
 * - Because the class destructor is inline and empty (`virtual ~CSWGameInterface() {}`), MSVC 7.1 `/O2` inlines the vtable store directly into the scalar deleting destructor thunk and schedules the `test byte ptr [esp+4], 1` before `push esi`, yielding an exact 31-byte, 11-instruction match (`stack_delta=0`).
 */

class CSWGameInterface {
public:
    CSWGameInterface();
    virtual ~CSWGameInterface() {}
};

CSWGameInterface::CSWGameInterface() {}
