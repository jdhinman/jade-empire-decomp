// Function: je_game_004237b0
// Address:  0x004237b0 (260 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:15:15.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004237b0
/*
 * Notes:
 * CPackedActionID::Pack populates all six bitfields of a 32-bit packed identifier/handle in the BioWare game logic subsystem.
 * 
 * Parameters and bitfield layout:
 * - `this` (`CPackedActionID*`): wrapper holding a single 32-bit `m_nPackedValue` at offset `+0x00` (sentinel invalid value `g_nInvalidPackedID = 0xFFFFFFFF`).
 * - `nSubType` (`uint32_t`, `[esp+0x8]`): 8-bit subfield stored in bits 19..26 (`mask = 0x07F80000`, `shift = 19`).
 * - `nCategory` (`uint32_t`, `[esp+0xc]`): 5-bit category field stored in bits 27..31 (`mask = 0xF8000000`, `shift = 27`).
 * - `nIndex` (`uint32_t`, `[esp+0x10]`): index value passed to non-inlined `SetEntryIndex` (`0x423740`), which writes either bits 0..16 (`0x1FFFF`) when extended mode is set or bits 0..13 (`0x3FFF`) otherwise.
 * - `bPrimaryFlag` (`int32_t`, `[esp+0x14]`): boolean flag stored at bit 18 (`mask = 0x00040000`).
 * - `bExtendedMode` (`int32_t`, `[esp+0x18]`): boolean mode flag stored at bit 17 (`mask = 0x00020000`), switching the lower 17 bits between a 17-bit index and a 3-bit variant plus 14-bit index.
 * - `nVariant` (`uint32_t`, `[esp+0x1c]`): 3-bit variant field stored in bits 14..16 (`mask = 0x0001C000`, `shift = 14`), written only when `bExtendedMode` is not set.
 * 
 * Algorithm and invariants:
 * Each of the six individual setter methods begins by normalizing `m_nPackedValue` from the invalid sentinel `g_nInvalidPackedID` (`0xFFFFFFFF`) to `0` before clearing/setting its target bits. `Pack` invokes `SetSubType`, `SetCategory`, `SetEntryIndex`, `SetPrimaryFlag`, `SetExtendedMode`, and `SetVariant` in sequence. Because `SetEntryIndex` runs before `SetExtendedMode`, callers updating an already-initialized handle preserve the active index width during `SetEntryIndex`, whereas `SetVariant` inspects bit 17 immediately after `SetExtendedMode` and skips updating bits 14..16 whenever extended mode is enabled.
 * 
 * Compiler codegen notes:
 * All bitmasks, shifts, and the invalid sentinel are declared as non-const external globals (read from `.rdata`/`.data` via `ds:<addr>` rather than folded as immediates). MSVC 7.1 `/O2` inlines all five compact setters into `Pack` while emitting a direct call to `SetEntryIndex` (`0x423740`), retaining the per-setter sentinel checks and reusing `ecx` across the extended-mode test and variant mask clear.
 */

#include "je_common.h"

extern uint32_t g_nInvalidPackedID;
extern uint32_t g_nCategoryMask;
extern uint32_t g_nCategoryShift;
extern uint32_t g_nSubTypeMask;
extern uint32_t g_nSubTypeShift;
extern uint32_t g_nPrimaryFlagMask;
extern uint32_t g_nExtendedModeMask;
extern uint32_t g_nVariantMask;
extern uint32_t g_nVariantShift;

struct CPackedActionID {
    uint32_t m_nPackedValue;

    inline void SetSubType(uint32_t nSubType) {
        if (m_nPackedValue == g_nInvalidPackedID) {
            m_nPackedValue = 0;
        }
        m_nPackedValue &= ~g_nSubTypeMask;
        m_nPackedValue |= (nSubType << g_nSubTypeShift) & g_nSubTypeMask;
    }

    inline void SetCategory(uint32_t nCategory) {
        if (m_nPackedValue == g_nInvalidPackedID) {
            m_nPackedValue = 0;
        }
        m_nPackedValue &= ~g_nCategoryMask;
        m_nPackedValue |= (nCategory << g_nCategoryShift) & g_nCategoryMask;
    }

    void SetEntryIndex(uint32_t nIndex);

    inline void SetPrimaryFlag(int32_t bEnabled) {
        if (m_nPackedValue == g_nInvalidPackedID) {
            m_nPackedValue = 0;
        }
        if (bEnabled) {
            m_nPackedValue |= g_nPrimaryFlagMask;
        } else {
            m_nPackedValue &= ~g_nPrimaryFlagMask;
        }
    }

    inline void SetExtendedMode(int32_t bExtended) {
        if (m_nPackedValue == g_nInvalidPackedID) {
            m_nPackedValue = 0;
        }
        if (bExtended) {
            m_nPackedValue |= g_nExtendedModeMask;
        } else {
            m_nPackedValue &= ~g_nExtendedModeMask;
        }
    }

    inline void SetVariant(uint32_t nVariant) {
        if (m_nPackedValue == g_nInvalidPackedID) {
            m_nPackedValue = 0;
        }
        if (!(m_nPackedValue & g_nExtendedModeMask)) {
            m_nPackedValue &= ~g_nVariantMask;
            m_nPackedValue |= (nVariant << g_nVariantShift) & g_nVariantMask;
        }
    }

    void Pack(uint32_t nSubType, uint32_t nCategory, uint32_t nIndex, int32_t bPrimaryFlag, int32_t bExtendedMode, uint32_t nVariant);
};

void CPackedActionID::Pack(uint32_t nSubType, uint32_t nCategory, uint32_t nIndex, int32_t bPrimaryFlag, int32_t bExtendedMode, uint32_t nVariant) {
    SetSubType(nSubType);
    SetCategory(nCategory);
    SetEntryIndex(nIndex);
    SetPrimaryFlag(bPrimaryFlag);
    SetExtendedMode(bExtendedMode);
    SetVariant(nVariant);
}
