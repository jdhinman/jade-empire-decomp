// Function: je_crt_00457d80
// Address:  0x00457d80 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:44:05.063Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457d80
/*
 * Notes:
 * Role & Subsystem:
 * CGameStateGuard::`scalar deleting destructor' is the MSVC compiler-generated deleting destructor thunk (vtable slot 0 at 0x6e7310) for a reference-counted scoped engine state guard class in Engine_Runtime_CRT.cpp. When the last active instance is destroyed, it clears the corresponding global mode/lock flag on the game engine singleton.
 * 
 * Parameters & Global State:
 * - this (ECX): CGameStateGuard* instance being destroyed (vtable pointer at offset 0x00).
 * - nDeleteFlags (uint32_t, stack arg 1 at [esp+0x8] after push esi): MSVC deleting destructor flags bitmask; bit 0 (0x1) indicates the object was allocated with scalar operator new and must be freed via operator delete.
 * - g_nActiveGuardCount (int at global address 0x76c61c): active reference count of live CGameStateGuard instances.
 * - g_pGameEngine (CGameEngine* at global address 0x76c924): global game engine singleton.
 * 
 * Algorithm & Side Effects:
 * 1. Restores the CGameStateGuard vtable pointer into [this] as part of standard C++ virtual destructor semantics.
 * 2. Decrements g_nActiveGuardCount by 1.
 * 3. If the decremented count reaches 0, loads g_pGameEngine and invokes SetCutsceneMode(0, 0) (at 0x40be70) to deactivate the guarded engine state.
 * 4. Tests bit 0 of nDeleteFlags; if set, calls operator delete(this) (at 0x6b2306).
 * 5. Returns this in EAX and cleans the 4-byte flag argument via ret 0x4.
 * 
 * Edge Cases & Invariants:
 * Nested or overlapping guards keep the engine state active until the final guard instance is destroyed. Stack-allocated or embedded instances pass nDeleteFlags == 0 (skipping operator delete), while heap-allocated instances deleted through a base pointer pass 1.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 (/O2 /Oy), defining the virtual destructor inline and instantiating the class causes the compiler to synthesize the exact scalar deleting destructor thunk, using sub DWORD PTR ds:<addr>, 1 / jne for the pre-decrement zero test and test BYTE PTR [esp+8], 1 for the conditional operator delete call.
 */

#include "je_common.h"

class CGameEngine {
public:
    void SetCutsceneMode(int bEnabled, int bImmediate);
};

extern int g_nActiveGuardCount;
extern CGameEngine* g_pGameEngine;

class CGameStateGuard {
public:
    virtual ~CGameStateGuard() {
        if (--g_nActiveGuardCount == 0) {
            g_pGameEngine->SetCutsceneMode(0, 0);
        }
    }
};

CGameStateGuard g_stateGuardInstance;
