// Function: je_game_00412410
// Address:  0x00412410 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:27:40.256Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00412410
/*
 * Notes:
 * Subsystem & Role: BioWare game object spatial accessor (`CGameObject::GetPosition`, declared in `c:\backup\bioware\jadepc\warriors\cgameobject.h`, line 229). Returns a mutable reference (`Vector3&`) to the world-space position of a game object via its spatial/transform sub-component.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, 0 stack arguments): Pointer to a `CGameObject` instance.
 * - Vtable slot 29 (`+0x74`): `virtual CGameObjectSpatial* GetSpatialComponent()` — retrieves the object's spatial/transform component (or `NULL` for non-spatial objects).
 * - `CGameObjectSpatial` layout:
 *   - `+0x10`: `Vector3 m_vPosition` (3D world coordinates).
 * - Global `g_pExoBase` (`0x0076c588`): Holds `CExoDebug* m_pExoDebug` at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual `GetSpatialComponent()` (`[vtable+0x74]`).
 * 2. If the returned pointer is null, invokes `g_pExoBase->m_pExoDebug->Assert(229, "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h", "CGameObject::GetPosition() Object does not have ...")` (`0x006531f0`).
 * 3. Calls `GetSpatialComponent()` a second time and returns `&component->m_vPosition` (`add eax, 0x10`).
 * 
 * Edge Cases & Codegen:
 * Because the original source invokes the virtual getter directly inside the `if` assertion and again in the `return` statement rather than caching it in a local, MSVC 7.1 (`/O2`) emits two virtual dispatches through `[esi]`, matching all 18 instructions identically.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CGameObjectSpatial {
    uint8_t m_pad00[0x10];
    Vector3 m_vPosition;
};

class CGameObject {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual void VSlot07() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot09() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot11() = 0;
    virtual void VSlot12() = 0;
    virtual void VSlot13() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot15() = 0;
    virtual void VSlot16() = 0;
    virtual void VSlot17() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot19() = 0;
    virtual void VSlot20() = 0;
    virtual void VSlot21() = 0;
    virtual void VSlot22() = 0;
    virtual void VSlot23() = 0;
    virtual void VSlot24() = 0;
    virtual void VSlot25() = 0;
    virtual void VSlot26() = 0;
    virtual void VSlot27() = 0;
    virtual void VSlot28() = 0;
    virtual CGameObjectSpatial* GetSpatialComponent() = 0;

    Vector3& GetPosition();
};

Vector3& CGameObject::GetPosition() {
    if (!GetSpatialComponent()) {
        g_pExoBase->m_pExoDebug->Assert(
            229,
            "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
            "CGameObject::GetPosition() Object does not have a spatial component."
        );
    }
    return GetSpatialComponent()->m_vPosition;
}
