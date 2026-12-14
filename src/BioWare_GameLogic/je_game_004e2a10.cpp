// Function: je_game_004e2a10
// Address:  0x004e2a10 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:50.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e2a10
/*
 * Notes:
 * CGameScriptableEntity::SetLockedTargetId (VA 0x004e2a10, 27 bytes) is a guarded `__thiscall` object-ID setter in `BioWare_GameLogic.cpp` that updates a 32-bit Aurora object/slot ID at offset +0x15C only when the current ID is `OBJECT_INVALID` (-1 / 0xFFFFFFFF) or the new ID is `OBJECT_INVALID` (-1).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the game entity instance. Offset +0x15C stores `m_nLockedTargetId` (initialized to -1 / `OBJECT_INVALID` when unlocked).
 * - `nTargetId` (`[esp+0x4]`, `int`): Candidate 32-bit object/target ID to assign, or -1 to release the current lock.
 * 
 * Algorithm and Side Effects:
 * 1. Compares `m_nLockedTargetId` at `this+0x15C` against `-1` (`0xFFFFFFFF`).
 * 2. If currently unlocked (`== -1`), or if the caller is clearing the lock (`nTargetId == -1`), writes `nTargetId` to `this+0x15C`.
 * 3. If both the current ID and `nTargetId` are valid (non-`-1`), refuses to overwrite the existing lock and leaves `this+0x15C` unchanged.
 * 
 * Edge Cases and Compiler Codegen:
 * This enforces a single-owner lock invariant: a valid target ID cannot be replaced by another valid target ID without first clearing it to `-1`. Under MSVC 7.1 `/O2 /Oy`, it compiles to 7 instructions with short-circuit branching and `ret 0x4`.
 */

class CGameScriptableEntity {
public:
    unsigned char m_pad00[0x15c];
    int m_nLockedTargetId; // +0x15c (-1 = OBJECT_INVALID)

    void SetLockedTargetId(int nTargetId);
};

void CGameScriptableEntity::SetLockedTargetId(int nTargetId) {
    if (m_nLockedTargetId == -1 || nTargetId == -1) {
        m_nLockedTargetId = nTargetId;
    }
}
