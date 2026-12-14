// Function: je_game_00408ce0
// Address:  0x00408ce0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:21:58.588Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408ce0
/*
 * Notes:
 * Subsystem & Role:
 * Compiler-generated scalar deleting destructor (`??_GCAnimationSystemObject@@UAEPAXI@Z`) occupying vtable slot 0 (`0x006e2878`) for a polymorphic base class with an empty inline virtual destructor in the Jade Empire animation/game-object subsystem (`canimationsystem.cpp`, `BioWare_GameLogic.cpp`).
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` passed in `ECX`, single 32-bit `nFlags` parameter on the stack at `[esp+0x4]` prior to saving `ESI`, callee-cleaned via `ret 0x4`). Returns the `this` pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests bit 0 (`nFlags & 1`) directly at `[esp+0x4]` before pushing `ESI`.
 * 2. Preserves `ESI`, caches `this` (`ECX`) in `ESI`, and resets the object's vtable pointer (`[esi]`) to `0x006e2878` (the inlined empty virtual destructor body).
 * 3. If bit 0 of `nFlags` was set (heap `delete`), invokes global `::operator delete(this)` (`0x006b2306`) with `__cdecl` cleanup (`add esp, 0x4`).
 * 4. Restores `ESI`, returns `this` in `EAX`, and pops the 4-byte stack argument.
 * 
 * Compiler Codegen Notes:
 * When a class defines an empty inline `virtual ~CAnimationSystemObject() {}`, MSVC 7.1 `/O2 /Oy` inlines the vtable store directly into the scalar deleting destructor and hoists `test BYTE PTR [esp+0x4], 0x1` ahead of `push esi`, producing this exact 11-instruction, 31-byte function with zero stack delta.
 */

class CAnimationSystemObject {
public:
    virtual ~CAnimationSystemObject() {}
};

CAnimationSystemObject* CreateAnimationSystemObject() {
    return new CAnimationSystemObject();
}
