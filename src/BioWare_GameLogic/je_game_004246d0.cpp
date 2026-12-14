// Function: je_game_004246d0
// Address:  0x004246d0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:58:43.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004246d0
/*
 * Notes:
 * CGameObjectArray::GetActiveTargetCreature (BioWare_GameLogic.cpp, 0x004246D0, 43B) resolves the object ID stored at `+0x11C` into a `CGameObject*` and dynamically downcasts it via its virtual `AsCreature()` slot at `[vtable+0x2C]`.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): object manager / array holder (`__thiscall`, 0 stack arguments).
 *   - `+0x11C`: `uint32_t m_oidActiveTarget` — object ID passed by pointer (`lea edx, [ecx+0x11C]`) to `GetGameObject` (0x004610B0).
 * - `CGameObject`: polymorphic game object base class whose vtable slot 11 (`+0x2C`) returns a typed subclass pointer (e.g., `AsCreature()`) or `NULL` if the object is not of that type.
 * 
 * Algorithm & Callers:
 * 1. Initializes local `CGameObject* pObject = NULL` on the stack (`push ecx` reserves the 4-byte slot; `mov DWORD PTR [esp+0x8], 0` zeroes it after pushing both arguments).
 * 2. Calls `GetGameObject(&m_oidActiveTarget, &pObject)` (0x004610B0, `__thiscall`, `ret 8`).
 * 3. If `pObject == NULL`, returns `NULL`.
 * 4. Otherwise calls `pObject->AsCreature()` (`call DWORD PTR [eax+0x2C]`) and returns the result.
 * Called from six client/game-loop update functions (0x0040B640, 0x0040B710, 0x0040B870, 0x0040BBC0, 0x0040BE70, 0x0040C140).
 * 
 * Edge Cases & Codegen:
 * Return code of `GetGameObject` is ignored; null-checking `pObject` directly handles failed lookups cleanly. MSVC 7.1 `/O2` allocates the 4-byte local via `push ecx` and tears it down via `pop ecx` on both return paths.
 */

#include "je_common.h"

class CGameObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void* AsCreature();
};

class CGameObjectArray {
public:
    uint8_t m_pad00[0x11C];
    uint32_t m_oidActiveTarget;

    int32_t GetGameObject(const uint32_t* pObjectId, CGameObject** ppObject);
    void* GetActiveTargetCreature();
};

void* CGameObjectArray::GetActiveTargetCreature() {
    CGameObject* pObject = 0;
    GetGameObject(&m_oidActiveTarget, &pObject);
    if (!pObject) {
        return 0;
    }
    return pObject->AsCreature();
}
