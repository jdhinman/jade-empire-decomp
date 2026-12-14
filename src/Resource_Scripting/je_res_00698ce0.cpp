// Function: je_res_00698ce0
// Address:  0x00698ce0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:45:49.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00698ce0
/*
 * Notes:
 * Role & Subsystem:
 * Bytecode/debug range lookup helper (`CVirtualMachineDebugInfo::FindSectionForInstruction`) in the Aurora NWScript VM / resource scripting subsystem (`Resource_Scripting.cpp`), called from 0x0069BAF0. Searches parallel start/end offset arrays to find the index of the half-open interval containing a given instruction or code offset.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CVirtualMachineDebugInfo` instance:
 *   - `+0x34` (`int m_nSectionCount`): number of range entries in the parallel arrays.
 *   - `+0x3C` (`int* m_pSectionStartOffsets`): array of inclusive lower bounds (`start[i]`).
 *   - `+0x40` (`int* m_pSectionEndOffsets`): array of exclusive upper bounds (`end[i]`).
 * - nInstructionOffset (`int`, `[esp+4]` at entry): signed offset to locate.
 * 
 * Algorithm & Side Effects:
 * Iterates `i` from `0` while `i < m_nSectionCount`. For each entry, tests `nInstructionOffset >= m_pSectionStartOffsets[i] && nInstructionOffset < m_pSectionEndOffsets[i]`. Returns the first matching index `i`, or `-1` (`0xFFFFFFFF`) if `m_nSectionCount <= 0` or no interval contains `nInstructionOffset`. Pure read-only query.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) hoists `m_nSectionCount` (`esi`), `m_pSectionStartOffsets` (`edi`), and `nInstructionOffset` (`edx`) outside the loop while keeping `m_pSectionEndOffsets` (`ebx = [ecx+0x40]`) inside the short-circuit `&&` branch, returning `eax` directly on hit or `or eax, -1` on miss.
 */

#include "je_common.h"

class CVirtualMachineDebugInfo {
public:
    unsigned char m_pad00[0x34];
    int m_nSectionCount;
    uint32_t m_nReserved38;
    int* m_pSectionStartOffsets;
    int* m_pSectionEndOffsets;

    int FindSectionForInstruction(int nInstructionOffset);
};

int CVirtualMachineDebugInfo::FindSectionForInstruction(int nInstructionOffset) {
    for (int i = 0; i < m_nSectionCount; ++i) {
        if (nInstructionOffset >= m_pSectionStartOffsets[i] && nInstructionOffset < m_pSectionEndOffsets[i]) {
            return i;
        }
    }
    return -1;
}
