// Function: je_game_0058f070
// Address:  0x0058f070 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:12:18.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0058f070
/*
 * Notes:
 * Subsystem & Role:
 * Scalar deleting destructor (`??_GCWorldMap@@UAEPAXI@Z`) occupying vtable slot 0 (`0x00701998`) for the Jade Empire world map controller (`CWorldMap` from `cworldmap.cpp`, which loads `worldmapinfo.2DA` and manages area travel state transitions).
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x8]` after saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI` and caches `this` (`ECX`) in `ESI`.
 * 2. Invokes the class destructor `CWorldMap::~CWorldMap()` (`0x0058eb00`), which releases owned resources, member sub-objects, and base GUI/game state.
 * 3. Tests bit 0 (`nFlags & 1`) of the deletion flags parameter. When set (indicating a heap `delete` expression rather than an explicit destructor call or embedded destruction), invokes global `::operator delete(this)` (`0x006b2306`) using `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 generates this exact 30-byte thunk for virtual destructors under `/O2 /Oy`. Writing the explicit `this->~CWorldMap()` followed by `if (nFlags & 1) ::operator delete(this); return this;` reproduces all 11 instructions with zero stack delta.
 */

class CWorldMap {
public:
    ~CWorldMap();
    void* ScalarDeletingDestructor(unsigned int nFlags);
};

void* CWorldMap::ScalarDeletingDestructor(unsigned int nFlags) {
    this->~CWorldMap();
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
