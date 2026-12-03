// Function: je_game_004adf80
// Address:  0x004adf80 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:37.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004adf80
/*
 * Notes:
 * Purpose: Iterates through all active objects registered in the global application subsystem map and invokes the zero-argument reset/update method (`je_game_00450310`) on each object's sub-component when present.
 * 
 * Struct Offsets:
 * - `AppManager + 0xa0`: `SubSystem* m_pSubSystem` (subsystem manager pointer loaded from global pointer `g_pAppManager`).
 * - `SubSystem + 0x34`: Embedded `ObjMap` container (`m_map`) providing `__thiscall` `GetFirst(uint32_t&)` (`je_game_00461090`) and `GetNext(uint32_t&)` (`je_game_0045faf0`).
 * - `GameObj + 0x524`: `SubObj* m_pSub` (nullable sub-object pointer whose `__thiscall` method `je_game_00450310` is called).
 * 
 * ABI & Codegen Rationale:
 * - `sub_004adf80` uses `__cdecl` with a single 4-byte stack iterator (`uint32_t iter` at `[esp]`) passed by reference/pointer to `GetFirst`/`GetNext`.
 * - Wrapping field accesses in inline accessors (`GetSubSystem()`, `GetFirstObj()`, `GetNextObj()`, `GetSub()`) under `/O2 /Ob2` matches MSVC .NET 2003 register allocation exactly: `GetSubSystem()` lands in `EAX`, `&iter` is pushed via `ECX`, and `this` for `ObjMap` is formed with `lea ecx, [eax+0x34]` (rather than `add ecx, 0x34`). The resulting 5-byte `mov eax, ds:<addr>` aligns the loop header with `lea esp, [esp+0x0]`.
 * 
 * Edge Cases:
 * - If `GetFirstObj` returns `NULL` (empty container), the loop exits immediately without touching `+0x524`.
 * - If `GameObj->m_pSub` (`+0x524`) is `NULL`, the call to `je_game_00450310` is skipped and iteration continues.
 * - `g_pAppManager->GetSubSystem()` is intentionally re-loaded on every loop iteration rather than hoisted, preserving correctness if `je_game_00450310` mutates global state.
 */

#include "je_common.h"

struct SubObj {
    void Reset();
};

struct GameObj {
    uint8_t pad0[0x524];
    SubObj* m_pSub;
    SubObj* GetSub() { return m_pSub; }
};

struct ObjMap {
    GameObj* GetFirst(uint32_t& iter);
    GameObj* GetNext(uint32_t& iter);
};

struct SubSystem {
    uint8_t pad0[0x34];
    ObjMap m_map;
    GameObj* GetFirstObj(uint32_t& iter) { return m_map.GetFirst(iter); }
    GameObj* GetNextObj(uint32_t& iter) { return m_map.GetNext(iter); }
};

struct AppManager {
    uint8_t pad0[0xa0];
    SubSystem* m_pSubSystem;
    SubSystem* GetSubSystem() { return m_pSubSystem; }
};

extern AppManager* g_pAppManager;

void __cdecl sub_004adf80() {
    uint32_t iter;
    GameObj* pObj = g_pAppManager->GetSubSystem()->GetFirstObj(iter);
    while (pObj) {
        if (pObj->GetSub()) {
            pObj->GetSub()->Reset();
        }
        pObj = g_pAppManager->GetSubSystem()->GetNextObj(iter);
    }
}
