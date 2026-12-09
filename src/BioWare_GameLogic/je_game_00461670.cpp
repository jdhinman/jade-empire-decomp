// Function: je_game_00461670
// Address:  0x00461670 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:31:11.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00461670
/*
 * Notes:
 * Role / Subsystem:
 * `CGameObjectArray::GetObjectCountByType` is the typed pool-count accessor on the game-object registry (`CGameObjectArray`), complementing sibling dispatcher `CGameObjectArray::DispatchByObjectType` (at 0x00461740). It queries the active entry count of whichever per-type object pool corresponds to a requested Aurora object type ID.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CGameObjectArray`.
 * - `nReserved` (`[esp+0x4]`): unused 32-bit parameter kept for uniform `ret 8` ABI across `CGameObjectArray` query methods.
 * - `nObjectType` (`[esp+0x8]`): 32-bit Aurora object type discriminator.
 * - Nine contiguous 0x18-byte `CObjectTypePool` subobjects start at `this + 0x34`:
 *   - `this + 0x34`: type 2 (`m_pool2`)
 *   - `this + 0x4C`: type 4 (`m_pool4`)
 *   - `this + 0x64`: type 9 (`m_pool9`)
 *   - `this + 0x7C`: type 11 (`m_pool11`)
 *   - `this + 0x94`: type 12 (`m_pool12`)
 *   - `this + 0xAC`: type 13 (`m_pool13`)
 *   - `this + 0xC4`: type 8 (`m_pool8`)
 *   - `this + 0xDC`: type 14 (`m_pool14`)
 *   - `this + 0xF4`: type 15 (`m_pool15`)
 * 
 * Algorithm & Edge Cases:
 * Subtracts 2 from `nObjectType`, checks unsigned range `<= 13` (covering types 2 through 15), and jumps through a 14-entry direct jump table at 0x004616FC. Each active case adjusts `ecx` to the corresponding `CObjectTypePool` member and invokes `CObjectTypePool::GetPoolCount()` (0x00460DF0, 0-argument `__thiscall`) before returning with `ret 8`. Unbacked types (3, 5, 6, 7, 10) and out-of-range values fall through to the default branch returning 0.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` emits a dense 14-entry jump table and preserves source case declaration order (`2, 4, 12, 13, 9, 11, 8, 14, 15`), choosing `add ecx, imm8` for offsets `< 0x80` (`+0x34..+0x7C`) and `add ecx, imm32` for offsets `>= 0x80` (`+0x94..+0xF4`), matching all 34 instructions with zero stack delta.
 */

#include "je_common.h"

struct CObjectTypePool {
    uint8_t m_pad00[0x18];
    uint32_t GetPoolCount();
};

struct CGameObjectArray {
    uint8_t m_pad00[0x34];
    CObjectTypePool m_pool2;
    CObjectTypePool m_pool4;
    CObjectTypePool m_pool9;
    CObjectTypePool m_pool11;
    CObjectTypePool m_pool12;
    CObjectTypePool m_pool13;
    CObjectTypePool m_pool8;
    CObjectTypePool m_pool14;
    CObjectTypePool m_pool15;

    uint32_t GetObjectCountByType(uint32_t nReserved, uint32_t nObjectType);
};

uint32_t CGameObjectArray::GetObjectCountByType(uint32_t nReserved, uint32_t nObjectType) {
    switch (nObjectType) {
    case 2:
        return m_pool2.GetPoolCount();
    case 4:
        return m_pool4.GetPoolCount();
    case 12:
        return m_pool12.GetPoolCount();
    case 13:
        return m_pool13.GetPoolCount();
    case 9:
        return m_pool9.GetPoolCount();
    case 11:
        return m_pool11.GetPoolCount();
    case 8:
        return m_pool8.GetPoolCount();
    case 14:
        return m_pool14.GetPoolCount();
    case 15:
        return m_pool15.GetPoolCount();
    default:
        return 0;
    }
}
