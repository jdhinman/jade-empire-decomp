// Function: je_game_004186e0
// Address:  0x004186e0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:36:57.017Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004186e0
/*
 * Notes:
 * CGameEntityProxy::GetSubObjectId (VA 0x004186e0, 29 bytes) is a zero-argument `__thiscall` virtual accessor in `BioWare_GameLogic.cpp` that queries an associated subobject via vtable slot 31 (+0x7C) and returns the 32-bit identifier at offset +0x78 of that subobject, or `-1` (`OBJECT_INVALID`) if no subobject is attached.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the polymorphic game entity/proxy instance. Vtable offset +0x7C (`GetSubObject()`) returns a `CGameSubObject*` (or NULL).
 * - `CGameSubObject`: Stores a 32-bit identifier (`m_nObjectId`) at offset +0x78.
 * 
 * Algorithm and Side Effects:
 * 1. Saves `this` in `esi` and calls virtual `GetSubObject()` (`vtable+0x7C`).
 * 2. If the returned pointer is NULL, returns `-1` (`or eax, 0xffffffff`).
 * 3. Otherwise invokes `GetSubObject()` (`vtable+0x7C`) a second time and reads `[eax+0x78]` as the return value.
 * 
 * Compiler Codegen:
 * Because the source calls `GetSubObject()` directly in both the null guard and the return expression without caching the pointer in a local, MSVC 7.1 `/O2 /Oy` emits two virtual calls through `[esi]`, preserving `this` in `esi` across both calls.
 */

struct CGameSubObject {
    unsigned char m_pad00[0x78];
    int m_nObjectId; // +0x78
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

    int GetSubObjectId();
};

int CGameEntityProxy::GetSubObjectId() {
    if (GetSubObject() != 0) {
        return GetSubObject()->m_nObjectId;
    }
    return -1;
}
