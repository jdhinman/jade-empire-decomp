// Function: je_game_00423b20
// Address:  0x00423b20 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:37:42.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423b20
/*
 * Notes:
 * CGameEntityProxy::ResetSubObjectState (VA 0x00423b20, 29 bytes) is a zero-argument `__thiscall` forwarding helper in `BioWare_GameLogic.cpp` (sibling to `GetSubObjectId` at 0x004186e0) that queries an attached subobject via virtual slot 31 (+0x7C) and, if non-NULL, tail-calls `CGameSubObject::ResetState()` (0x004daa30) on it.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the polymorphic game entity/proxy instance. Vtable offset +0x7C (`GetSubObject()`) returns a `CGameSubObject*` (or NULL).
 * 
 * Algorithm and Side Effects:
 * 1. Preserves `this` in `esi` and calls virtual `GetSubObject()` (`vtable+0x7C`).
 * 2. If the returned pointer is NULL, restores `esi` and returns immediately.
 * 3. Otherwise invokes `GetSubObject()` (`vtable+0x7C`) again, moves the returned pointer into `ecx`, restores `esi`, and tail-jumps to `CGameSubObject::ResetState()` (0x004daa30).
 * 
 * Compiler Codegen:
 * Because `GetSubObject()` is called directly in both the null test and the delegation statement without caching, MSVC 7.1 `/O2 /Oy` emits two virtual dispatches through `[esi]` and optimizes the final non-virtual `__thiscall` into `pop esi; jmp 0x4daa30`.
 */

struct CGameSubObject {
    void ResetState();
};

class CGameEntityProxy {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CGameSubObject* GetSubObject() = 0; // +0x7c

    void ResetSubObjectState();
};

void CGameEntityProxy::ResetSubObjectState() {
    if (GetSubObject() != 0) {
        GetSubObject()->ResetState();
    }
}
