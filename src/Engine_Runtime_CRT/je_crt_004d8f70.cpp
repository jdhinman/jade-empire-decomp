// Function: je_crt_004d8f70
// Address:  0x004d8f70 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:29:19.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8f70
/*
 * Notes:
 * CAiActionBuffer::CAiActionBuffer is the default constructor for a fixed-capacity 12-slot AI action/event buffer struct used across the AI subsystem (thiscall, 0 stack parameters, returns this in EAX).
 * 
 * Parameters:
 * - this (ECX): Pointer to the uninitialized CAiActionBuffer instance.
 * 
 * Key struct layout offsets on CAiActionBuffer:
 * - +0x00: m_nHeader (uint32_t, left uninitialized by this constructor).
 * - +0x04..+0x33: m_aEntryIds[12] (array of 12 uint32_t slot identifiers).
 * - +0x34..+0x63: m_aEntryData[12] (parallel array of 12 uint32_t slot payloads/pointers).
 * - +0x64: m_nReserved64 (uint16_t, left uninitialized by this constructor).
 * - +0x66: m_nStateFlags (uint16_t status/count field cleared to 0).
 * 
 * Algorithm & side effects:
 * Iterates i from 0 to 11, zeroing m_aEntryIds[i] and m_aEntryData[i] in lockstep. After the loop completes, zeroes the 16-bit m_nStateFlags field at +0x66 and returns this.
 * 
 * Compiler codegen notes:
 * Under MSVC 7.1 (/O2 /Oy /G7), the compiler strength-reduces the parallel array indexing into a single pointer EDX starting at `this+0x34`, writing `[edx-0x30]` and `[edx]` per iteration, aligns the loop header with `jmp` + `lea ecx, [ecx+0x0]`, and uses `sub esi, 1; jne` for the 12-iteration countdown (14 instructions, 45 bytes).
 */

#include "je_common.h"

class CAiActionBuffer {
public:
    uint32_t m_nHeader;         // +0x00
    uint32_t m_aEntryIds[12];   // +0x04
    uint32_t m_aEntryData[12];  // +0x34
    uint16_t m_nReserved64;     // +0x64
    uint16_t m_nStateFlags;     // +0x66

    CAiActionBuffer();
};

CAiActionBuffer::CAiActionBuffer() {
    for (int32_t i = 0; i < 12; ++i) {
        this->m_aEntryIds[i] = 0;
        this->m_aEntryData[i] = 0;
    }
    this->m_nStateFlags = 0;
}
