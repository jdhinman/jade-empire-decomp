// Function: je_res_00697e10
// Address:  0x00697e10 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:36:45.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697e10
/*
 * Notes:
 * Purpose: Line-advancement helper in Resource_Scripting.cpp (called by je_res_00697e60) that scans forward from text + offset until a newline character ('\n' or '\r') or end-of-buffer (length), then consumes any consecutive '\n' and '\r' line-ending bytes, writes the resulting byte index to *outOffset, and returns the updated pointer text + offset. ABI & Stack Layout: __stdcall with 4 stack arguments (ret 0x10): [esp+0x4] const char* text, [esp+0x8] uint32_t length, [esp+0xc] uint32_t offset, [esp+0x10] uint32_t* outOffset (shifted by +4 after push esi). Codegen Rationale: Returning const char* p locks p into EAX (return register), assigning ECX to offset and ESI to length; because EAX remains live at both loop-exit epilogues, MSVC selects EDX for *outOffset in both paths. Edge Cases: If offset >= length on entry, both loops are skipped safely without dereferencing text, *outOffset receives the unchanged offset, and text + offset is returned; assumes outOffset is non-null.
 */

#include "je_common.h"

const char* __stdcall sub_00697e10(const char* text, uint32_t length, uint32_t offset, uint32_t* outOffset)
{
    const char* p = text + offset;
    while (offset < length && *p != '\n' && *p != '\r')
    {
        ++p;
        ++offset;
    }
    while (offset < length && (*p == '\n' || *p == '\r'))
    {
        ++p;
        ++offset;
    }
    *outOffset = offset;
    return p;
}
