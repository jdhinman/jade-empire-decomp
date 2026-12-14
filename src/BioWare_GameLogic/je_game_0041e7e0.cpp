// Function: je_game_0041e7e0
// Address:  0x0041e7e0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:40:34.573Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041e7e0
/*
 * Notes:
 * CGameEntity::ForwardStateToSubComponent (BioWare_GameLogic.cpp, VA 0x0041e7e0, 35 bytes) guards a forwarding call to a sub-component obtained via virtual slot 29 (+0x74), invoking `ApplyState(nParam)` (`0x00418670`) only if the sub-component is non-null.
 * 
 * Role & Subsystem:
 * Belongs to the BioWare game entity hierarchy (`BioWare_GameLogic.cpp`). Provides a safe null-checked wrapper so callers can update an entity's optional sub-component (such as a creature/object visual or AI sub-object returned by vtable offset +0x74) without checking for null at every call site.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CGameEntity` instance, saved in `esi` across the virtual dispatches.
 * - `nParam` (`[esp+0x4]`, accessed at `[esp+0x8]` after `push esi`, callee-cleaned via `ret 0x4`): 32-bit parameter forwarded to `CGameSubComponent::ApplyState`.
 * - `+0x00`: vtable pointer; slot 29 (`+0x74`) is `virtual CGameSubComponent* GetSubComponent()`.
 * 
 * Algorithm & Side Effects:
 * 1. Saves `esi` and moves `this` (`ecx`) into `esi`.
 * 2. Calls `this->GetSubComponent()` via `[vtable + 0x74]` and checks `eax != NULL`.
 * 3. If non-null, pushes `nParam`, invokes `this->GetSubComponent()` a second time, moves the returned pointer into `ecx`, and calls `CGameSubComponent::ApplyState` (`0x00418670`).
 * 4. Restores `esi` and cleans the 4-byte stack argument (`ret 0x4`).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Because the source writes `if (GetSubComponent() != 0) GetSubComponent()->ApplyState(nParam);` without caching the returned pointer in a local variable, MSVC emits two separate virtual dispatches to `[vtable + 0x74]`.
 */

class CGameSubComponent {
public:
    void ApplyState(int nParam);
};

class CGameEntity {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual CGameSubComponent* GetSubComponent();

    void ForwardStateToSubComponent(int nParam);
};

void CGameEntity::ForwardStateToSubComponent(int nParam) {
    if (GetSubComponent() != 0) {
        GetSubComponent()->ApplyState(nParam);
    }
}
