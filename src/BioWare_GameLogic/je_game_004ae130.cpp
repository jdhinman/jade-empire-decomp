// Function: je_game_004ae130
// Address:  0x004ae130 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:42.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ae130
/*
 * Notes:
 * Subsystem & Role:
 * Grass state reset method (`CArea::ResetGrassState`, adjacent to grass configuration keys `grassambient`, `grasssize`, `grassdensity`, `grassprobability`, `grassfalloff`, and `GrasssParselevel`) in `BioWare_GameLogic.cpp`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`):
 * - `this + 0x19c` (`m_bGrassEnabled`): 32-bit flag set to `1`.
 * - `this + 0x1a0` (`m_bGrassDirty`): 32-bit flag set to `1`.
 * - `this + 0x1a4` (`m_nGrassCount`): 32-bit counter/state cleared to `0`.
 * - `this + 0x1a8` (`m_nGrassBatchIndex`): 32-bit counter/state cleared to `0`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `1` into `EAX` and stores it into `[ecx+0x19c]` and `[ecx+0x1a0]`.
 * 2. Clears `EAX` via `xor eax, eax` and stores `0` into `[ecx+0x1a4]` and `[ecx+0x1a8]`.
 * 3. Returns directly.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, assigning two fields to `1` followed by two fields to `0` caches `1` then `0` in `EAX`, emitting this exact 7-instruction, 32-byte frameless function with zero stack delta.
 */

class CArea {
public:
    unsigned char m_pad00[0x19c];
    int m_bGrassEnabled;
    int m_bGrassDirty;
    int m_nGrassCount;
    int m_nGrassBatchIndex;

    void ResetGrassState();
};

void CArea::ResetGrassState() {
    m_bGrassEnabled = 1;
    m_bGrassDirty = 1;
    m_nGrassCount = 0;
    m_nGrassBatchIndex = 0;
}
