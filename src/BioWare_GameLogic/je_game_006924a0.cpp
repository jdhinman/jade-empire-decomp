// Function: je_game_006924a0
// Address:  0x006924a0 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-22T13:34:11.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006924a0
/*
 * Notes:
 * sub_006924a0 is a __thiscall constructor (12 bytes, no stack arguments, this in ECX) for a derived object that adds no fields of its own. Its whole body chains to the base-class constructor at 0x00691890, which zeroes the first header fields and initializes a fixed table of 0x190 (400) 0x64-byte entries, filling each entry's state bytes and writing -1 sentinels into ten int fields per entry. The derived constructor keeps this in ESI across the base call because ECX is clobbered, then returns the this pointer in EAX per the C++ constructor ABI. The only caller is sub_006831f0, which constructs this object as a sub-object embedded at offset +0x334 inside a larger BioWare game-logic class. Invariant: the class must be non-virtual so no vtable pointer store is emitted, and the base constructor is declaration-only so codegen is a single call. Writing it as a free helper would add a mov ecx,[esp+4] load instead of passing ECX straight through.
 */

struct CTableBase {
    CTableBase();
};

struct COwnedTable : CTableBase {
    COwnedTable();
};

COwnedTable::COwnedTable() {
}
