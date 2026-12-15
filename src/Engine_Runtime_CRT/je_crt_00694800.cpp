// Function: je_crt_00694800
// Address:  0x00694800 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:29:01.191Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694800
/*
 * Notes:
 * Role & Subsystem:
 * Initializes a CVirtualMachineScript execution context for BioWare's Aurora NWScript virtual machine (Engine_Runtime_CRT.cpp). Invoked during script loading (caller checks recursion depth < 8 and loads an NCS script resource) to prepare a fresh bytecode execution frame.
 * 
 * Parameters & Struct Layout:
 * - pScript ([ESP+0x04], CVirtualMachineScript*): destination script state structure:
 *   - +0x00: int m_nStackPointer (reset to 0)
 *   - +0x04: int m_nBasePointer (reset to 0)
 *   - +0x08: int m_nInstructionPointer (initialized to 13, skipping the 13-byte NCS v1.0 header)
 *   - +0x0C: int m_nSecondaryPointer (reset to 0)
 *   - +0x10: unsigned char* m_pCode (newly allocated bytecode buffer)
 *   - +0x14: int m_nCodeSize (size in bytes of the copied bytecode)
 *   - +0x24: int m_nField24 (reset to 0)
 * - pCodeData ([ESP+0x08], const void*): pointer to raw compiled NCS bytecode from the loaded resource.
 * - nCodeSize ([ESP+0x0C], int): length in bytes of the NCS bytecode buffer.
 * 
 * Algorithm & Side Effects:
 * 1. Clears fields at +0x24, +0x00, +0x04, and +0x0C to 0 and sets the instruction pointer at +0x08 to 13 (0x0D, immediately past the 13-byte NCS file header).
 * 2. Allocates nCodeSize bytes via global operator new[] (0x6b27aa), storing the buffer pointer at +0x10 and length at +0x14.
 * 3. Copies nCodeSize bytes from pCodeData into the newly allocated m_pCode buffer via inline memcpy.
 * 
 * Edge Cases & Codegen Details:
 * - Does not check for null return from operator new[] or free any previously owned m_pCode buffer; callers must initialize a clean or previously freed CVirtualMachineScript.
 * - Compiled with MSVC 7.1 (/O2 /Oi) using __stdcall (ret 0xC): preserves EBX/ESI/EDI, emits `xor eax, eax` to zero four fields, allocates via `__cdecl` operator new[], and expands memcpy inline as `shr ecx, 2; rep movsd` followed by `and ecx, 3; rep movsb` with the `add esp, 4` stack cleanup scheduled between the two copy loops.
 */

#include "je_common.h"
#include <string.h>

struct CVirtualMachineScript {
    int m_nStackPointer;
    int m_nBasePointer;
    int m_nInstructionPointer;
    int m_nSecondaryPointer;
    unsigned char* m_pCode;
    int m_nCodeSize;
    int m_nField18;
    int m_nField1C;
    int m_nField20;
    int m_nField24;
};

void __stdcall InitializeVirtualMachineScript(CVirtualMachineScript* pScript, const void* pCodeData, int nCodeSize) {
    pScript->m_nField24 = 0;
    pScript->m_nStackPointer = 0;
    pScript->m_nBasePointer = 0;
    pScript->m_nInstructionPointer = 13;
    pScript->m_nSecondaryPointer = 0;
    pScript->m_pCode = new unsigned char[nCodeSize];
    pScript->m_nCodeSize = nCodeSize;
    memcpy(pScript->m_pCode, pCodeData, nCodeSize);
}
