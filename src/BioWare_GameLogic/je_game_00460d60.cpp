// Function: je_game_00460d60
// Address:  0x00460d60 (130 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:59:19.798Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00460d60
/*
 * Notes:
 * BioWare game logic animation-entry lookup method at VA 0x00460d60 (BioWare_GameLogic.cpp). Uses 32-bit x86 __thiscall ABI (this in ECX, 5 stack arguments totaling 0x14 bytes, callee cleans stack via ret 0x14). Allocates a 0x7c-byte local array of 31 (0x1f) 4-byte AnimEntry objects on the stack. If the 8-bit index parameter (arg4, passed in BL) exceeds 30 (0x1e), it writes the global default value to *outEntry and returns outEntry in EAX immediately without initializing the local array. Otherwise, it default-constructs all 31 entries in a loop (initializing each to the global default value while keeping this live in ECX), calls this->FetchAnimEntries(arg2, arg3, entries, 31, arg5) (je_anim_0045f290), assigns entries[index] to *outEntry via an inlined self-assignment-checked operator= (cmp eax, ecx), and returns outEntry in EAX. Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), returning outEntry pins it in EAX across both return paths and matches the exact register allocation and instruction sequence.
 */

#include "je_common.h"

extern uint32_t g_defaultValue;

struct AnimEntry {
    uint32_t m_value;

    AnimEntry() {
        m_value = g_defaultValue;
    }

    AnimEntry& operator=(const AnimEntry& other) {
        if (this != &other) {
            m_value = other.m_value;
        }
        return *this;
    }
};

struct AnimSystem {
    void FetchAnimEntries(uint32_t arg2, uint32_t arg3, AnimEntry* entries, uint32_t count, uint32_t arg5);
    AnimEntry* sub_00460d60(AnimEntry* outEntry, uint32_t arg2, uint32_t arg3, uint8_t index, uint32_t arg5);
};

AnimEntry* AnimSystem::sub_00460d60(AnimEntry* outEntry, uint32_t arg2, uint32_t arg3, uint8_t index, uint32_t arg5) {
    if (index > 30) {
        outEntry->m_value = g_defaultValue;
        return outEntry;
    }
    AnimEntry entries[31];
    FetchAnimEntries(arg2, arg3, entries, 31, arg5);
    *outEntry = entries[index];
    return outEntry;
}
