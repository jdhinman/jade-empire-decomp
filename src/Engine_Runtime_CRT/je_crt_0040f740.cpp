// Function: je_crt_0040f740
// Address:  0x0040f740 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:08:14.807Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040f740
/*
 * Notes:
 * Role & Subsystem: Const bitfield-decoding accessor in Engine_Runtime_CRT.cpp used across AI, game logic, and animation subsystems (callers 0x44b9e0, 0x45c980, 0x45e300) to extract a packed entity/slot index from an object's 32-bit handle word.
 * 
 * Parameters & Struct Layout: Standard __thiscall (object pointer in ECX, zero stack arguments, returns uint32_t in EAX via plain ret). Reads m_nPackedEntityId (uint32_t) at offset +0x11C and references five global bitfield-descriptor words in .rdata/.data: g_nExtendedIdFlagMask (0x6e8350 = 0x20000), g_nExtendedIdIndexMask (0x6e8368 = 0x1FFFF), g_nExtendedIdIndexShift (0x6e836c = 0), g_nStandardIdIndexMask (0x6e8360 = 0x3FFF), and g_nStandardIdIndexShift (0x6e8364 = 0).
 * 
 * Algorithm & Side Effects: Loads m_nPackedEntityId and tests it against g_nExtendedIdFlagMask (bit 17, 0x20000). If set, masks with g_nExtendedIdIndexMask (17-bit index) and shifts right logically by g_nExtendedIdIndexShift. Otherwise, masks with g_nStandardIdIndexMask (14-bit index) and shifts right logically by g_nStandardIdIndexShift. Pure read-only accessor with no side effects.
 * 
 * Edge Cases & Invariants: Unsigned right-shift (shr) guarantees zero-extension regardless of bit 31. Shift counts are truncated modulo 32 by the x86 CL shift instruction; both runtime shift globals default to 0.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) loads [ecx+0x11c] once into EAX, tests directly against the global memory operand (test ds:<addr>, eax), branches via je to the standard mask/shift path, and keeps both return paths compact with no stack frame or callee-saved pushes.
 */

#include "je_common.h"

extern uint32_t g_nExtendedIdFlagMask;
extern uint32_t g_nExtendedIdIndexMask;
extern uint32_t g_nExtendedIdIndexShift;
extern uint32_t g_nStandardIdIndexMask;
extern uint32_t g_nStandardIdIndexShift;

class CGameEntityHandleOwner {
public:
    unsigned char m_pad00[0x11C];
    uint32_t m_nPackedEntityId;  // +0x11C

    uint32_t GetEntitySlotIndex() const;
};

uint32_t CGameEntityHandleOwner::GetEntitySlotIndex() const {
    if (m_nPackedEntityId & g_nExtendedIdFlagMask) {
        return (m_nPackedEntityId & g_nExtendedIdIndexMask) >> g_nExtendedIdIndexShift;
    }
    return (m_nPackedEntityId & g_nStandardIdIndexMask) >> g_nStandardIdIndexShift;
}
