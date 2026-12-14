// Function: je_game_004ae480
// Address:  0x004ae480 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:14:21.853Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae480
/*
 * Notes:
 * Iterates over all active scene actor slots and resets each slot's animation state in `CGameSceneActorManager::ResetAllActorAnimations()` (`BioWare_GameLogic.cpp`).
 * 
 * Parameters and object layout:
 * - `this` (`ECX`): pointer to the scene actor manager (`__thiscall`, 0 stack arguments).
 *   - Offset `+0x1C4`: `CGameAnimatedActorSlot* m_pActorSlots` — pointer to a contiguous array of `0x1B4`-byte (436-byte) actor slot structures.
 *   - Offset `+0x20C`: `int m_nActorSlotCount` — signed count of active actor slots in `m_pActorSlots`.
 * 
 * Algorithm and side effects:
 * 1. Guards the loop with `m_nActorSlotCount > 0` (`cmp DWORD PTR [esi+0x20c], edi; jle`). If zero or negative, returns immediately without touching `m_pActorSlots`.
 * 2. Loops `i` from `0` to `m_nActorSlotCount - 1`, invoking `m_pActorSlots[i].ResetAnimation()` (`__thiscall` with `&m_pActorSlots[i]` in `ECX`), which checks the slot's model pointer (`+0x30`) and resets its animation to `"null"` (`1.0f, 0, 0, -1.0f`) when present.
 * 3. Re-reads both `this->m_pActorSlots` and `this->m_nActorSlotCount` on every iteration because the non-inlined callee could theoretically alias or mutate manager state.
 * 
 * Compiler codegen notes:
 * Compiled under MSVC .NET 2003 (`/O2 /Oy /G7`), the compiler strength-reduces `&m_pActorSlots[i]` into a byte-offset induction variable in `EBX` (initialized to `0` inside the guarded loop header after a delayed `push ebx`, stepped by `add ebx, 0x1b4` alongside `add edi, 1`).
 */

class CGameAnimatedActorSlot {
public:
    unsigned char m_pad00[0x1B4];

    void ResetAnimation();
};

class CGameSceneActorManager {
public:
    unsigned char m_pad00[0x1C4];
    CGameAnimatedActorSlot* m_pActorSlots;
    unsigned char m_pad1C8[0x44];
    int m_nActorSlotCount;

    void ResetAllActorAnimations();
};

void CGameSceneActorManager::ResetAllActorAnimations() {
    for (int i = 0; i < m_nActorSlotCount; ++i) {
        m_pActorSlots[i].ResetAnimation();
    }
}
