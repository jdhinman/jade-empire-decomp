// Function: je_crt_0040aad0
// Address:  0x0040aad0 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:25:38.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040aad0
/*
 * Notes:
 * Packed resource identifier index extractor CExoPackedResourceId::GetResourceIndex() const in Engine_Runtime_CRT.cpp at VA 0x0040AAD0 (40 bytes).
 * 
 * Role & Subsystem:
 * Decodes the variable-width index field from a 32-bit packed Aurora Engine resource/handle ID (used by resource table and game-logic callers at 0x0040C140, 0x0040CA50, 0x004351B0, and 0x0046F790), supporting both standard 14-bit and extended 17-bit ID encodings controlled by global bitfield descriptor words.
 * 
 * Parameters & Data Layout:
 * - `this` (ECX, __thiscall, 0 stack arguments): pointer to a 4-byte CExoPackedResourceId wrapper:
 *   - `+0x00` (uint32_t m_nPackedId): raw 32-bit packed identifier.
 * - Global bitfield descriptors in `.rdata` / `.data`:
 *   - `g_nExtendedIdFlagMask` (0x006E8350 = 0x00020000): flag bit selecting extended encoding.
 *   - `g_nExtendedIdValueMask` (0x006E8368 = 0x0001FFFF): 17-bit mask for extended IDs.
 *   - `g_nExtendedIdShift` (0x006E836C = 0): right-shift count for extended IDs.
 *   - `g_nStandardIdValueMask` (0x006E8360 = 0x00003FFF): 14-bit mask for standard IDs.
 *   - `g_nStandardIdShift` (0x006E8364 = 0): right-shift count for standard IDs.
 * 
 * Algorithm & Side Effects:
 * Pure read-only accessor. Loads `m_nPackedId` from `[ecx]` into EAX and tests it against `g_nExtendedIdFlagMask`. If non-zero, masks EAX with `g_nExtendedIdValueMask`, loads `g_nExtendedIdShift` into ECX, performs a logical right shift (`shr eax, cl`), and returns the extracted index in EAX. Otherwise, masks EAX with `g_nStandardIdValueMask`, shifts right by `g_nStandardIdShift`, and returns.
 * 
 * Edge Cases & Codegen Notes:
 * - Unsigned arithmetic guarantees logical right shift (`shr`) rather than arithmetic shift (`sar`).
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), using zero stack frame and emitting memory-operand `test` and `and` directly against the external global descriptors.
 */

#include "je_common.h"

extern uint32_t g_nExtendedIdFlagMask;
extern uint32_t g_nExtendedIdValueMask;
extern uint32_t g_nExtendedIdShift;
extern uint32_t g_nStandardIdValueMask;
extern uint32_t g_nStandardIdShift;

class CExoPackedResourceId {
public:
    uint32_t m_nPackedId;

    uint32_t GetResourceIndex() const;
};

uint32_t CExoPackedResourceId::GetResourceIndex() const {
    if ((m_nPackedId & g_nExtendedIdFlagMask) != 0) {
        return (m_nPackedId & g_nExtendedIdValueMask) >> g_nExtendedIdShift;
    }
    return (m_nPackedId & g_nStandardIdValueMask) >> g_nStandardIdShift;
}
