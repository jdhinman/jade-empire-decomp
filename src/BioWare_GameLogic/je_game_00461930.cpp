// Function: je_game_00461930
// Address:  0x00461930 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:18:40.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461930
/*
 * Notes:
 * AllocProjectileObject (VA 0x00461930, 22 bytes, BioWare_GameLogic.cpp / cobjectstorage.cpp) is a __cdecl free-function / static allocator wrapper that fetches the global server application's object storage manager and allocates a new projectile slot from its embedded CObjectStorageList pool. Callers include projectile spawning in 0x004aa580 (referencing "Projectile") and 0x0050a3f0.
 * 
 * Parameters & Layout:
 * - Zero arguments, returns `void*` (newly allocated projectile object pointer, or `NULL` if the dynamic pool is empty) in EAX.
 * - `g_pServerExoApp` (`ds:0x0076c924`): global `CServerExoApp*` holding `CObjectStorage* m_pObjectStorage` at offset `+0xA0`.
 * - `CObjectStorage::m_ProjectileList` at offset `+0xC4`: embedded `CObjectStorageList` pool whose `AllocObject()` method resides at VA `0x00460df0` (asserting `"m_nDynamicList size == 0 on a CObjectStorageList"` in `".\cobjectstorage.cpp"`).
 * 
 * Algorithm & Codegen:
 * Delegates through an inlined `CObjectStorage::AllocProjectile()` helper (`return m_ProjectileList.AllocObject();`). That inlined member-method boundary causes MSVC 7.1 `/O2` to keep the `CObjectStorage*` pointer in `eax` (`mov eax, [eax+0xa0]`) and compute the subobject `this` pointer via `lea ecx, [eax+0xc4]` rather than `mov ecx, [eax+0xa0]; add ecx, 0xc4`, followed by a tail-call `jmp CObjectStorageList::AllocObject`.
 */

#include "je_common.h"

class CObjectStorageList {
public:
    void* AllocObject();
};

class CObjectStorage {
public:
    unsigned char m_pad00[0xC4];
    CObjectStorageList m_ProjectileList;

    void* AllocProjectile() {
        return m_ProjectileList.AllocObject();
    }
};

class CServerExoApp {
public:
    unsigned char m_pad00[0xA0];
    CObjectStorage* m_pObjectStorage;
};

extern CServerExoApp* g_pServerExoApp;

void* AllocProjectileObject() {
    return g_pServerExoApp->m_pObjectStorage->AllocProjectile();
}
