// Function: je_game_00408a00
// Address:  0x00408a00 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:59:28.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408a00
/*
 * Notes:
 * CObjectHandle::SetSubType (VA 0x00408A00, 57 bytes, BioWare_GameLogic.cpp) writes an 8-bit subfield (bits 19..26) into a 32-bit packed BioWare game object/identifier handle using externally stored bitfield layout constants.
 * 
 * Parameters & Globals:
 * - `this` (`CObjectHandle*`, ECX): Wrapper around the 32-bit packed identifier `uint32_t m_nValue` at `+0x0`.
 * - `nSubType` (`uint32_t`, `[esp+4]`): New subfield value to insert into bits 19..26.
 * - `g_nInvalidObjectId` (VA 0x006E832C): Sentinel value (`0xFFFFFFFF`) denoting an uninitialized/invalid handle.
 * - `g_nSubTypeMask` (VA 0x006E8340): Bitmask (`0x07F80000`, 8 contiguous bits starting at bit 19).
 * - `g_nSubTypeShift` (VA 0x006E8344): Left-shift count (`0x13` = 19).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_nValue == g_nInvalidObjectId`, resets `m_nValue = 0` so clearing and inserting bits does not leave unrelated sentinel bits set.
 * 2. Clears the target bit range in place via `m_nValue &= ~g_nSubTypeMask`.
 * 3. Shifts `nSubType` left by `g_nSubTypeShift`, masks with `g_nSubTypeMask` to prevent overflow into adjacent bitfields, and ORs the result back into `m_nValue`.
 * 
 * Codegen Notes:
 * Because the bitmask and shift constants are `extern` (non-const) globals in `.rdata`/`.data`, MSVC 7.1 `/O2` reloads `g_nSubTypeMask` across the store to `m_nValue`, using `not edx; and [eax], edx` for the clear step and `shl esi, cl; and esi, ds:<addr>; or esi, edx` for the insert step.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;
extern uint32_t g_nSubTypeMask;
extern uint32_t g_nSubTypeShift;

class CObjectHandle {
public:
    uint32_t m_nValue;
    void SetSubType(uint32_t nSubType);
};

void CObjectHandle::SetSubType(uint32_t nSubType) {
    if (m_nValue == g_nInvalidObjectId) {
        m_nValue = 0;
    }
    m_nValue &= ~g_nSubTypeMask;
    m_nValue |= (nSubType << g_nSubTypeShift) & g_nSubTypeMask;
}
