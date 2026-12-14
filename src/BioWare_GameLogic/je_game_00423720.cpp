// Function: je_game_00423720
// Address:  0x00423720 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:51:14.055Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423720
/*
 * Notes:
 * CGameQuestJournalState::ScalarDeletingDestructor (VA 0x00423720, 30 bytes) is an MSVC 7.1 compiler-synthesized scalar deleting destructor (`??_GCGameQuestJournalState@@UAEPAXI@Z`) in `BioWare_GameLogic.cpp` that invokes the class destructor (0x00423240) and conditionally frees the object memory via global `operator delete` (0x006b2306) when bit 0 of the deletion flags is set.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the `CGameQuestJournalState` instance being destroyed.
 * - `nFlags` (`[esp+0x4]`, `unsigned int`): MSVC deleting-destructor bitmask. Bit 0 (`0x1`) indicates heap deallocation (`delete pObj`), whereas `0` indicates in-place destruction only.
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi` and calls the non-deleting destructor `CGameQuestJournalState::Destroy()` (0x00423240).
 * 2. Tests bit 0 of `nFlags` (`test BYTE PTR [esp+0x8], 0x1`).
 * 3. If set, calls global `operator delete(this)` (0x006b2306) and cleans the 4-byte `__cdecl` argument (`add esp, 4`).
 * 4. Returns `this` in `eax`, restores `esi`, and exits via `ret 0x4`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, this compiles to the canonical 11-instruction 30-byte scalar deleting destructor stub.
 */

void __cdecl operator delete(void* pMem);

class CGameQuestJournalState {
public:
    void Destroy();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CGameQuestJournalState::ScalarDeletingDestructor(unsigned int nFlags) {
    Destroy();
    if (nFlags & 1) {
        operator delete(this);
    }
    return this;
}
