// Function: je_render_005b6730
// Address:  0x005b6730 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:51:31.198Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6730
/*
 * Notes:
 * Role & Subsystem:
 * Text-to-16-bit-integer parsing helper (`ParseInt16FromText`) in `Aurora_Renderer_D3D9.cpp` used by the ASCII/config parser (`0x0059C070`) to parse a decimal integer string into a 16-bit output field via `sscanf`.
 * 
 * Parameters & Layout:
 * - `sText` (`[esp+0x4]` at entry, `const char*`, `__cdecl`): null-terminated ASCII string containing a signed decimal integer.
 * - `pOutValue` (`[esp+0x8]` at entry, `int16_t*`, `__cdecl`): output pointer receiving the low 16 bits of the parsed integer.
 * - Local stack frame: 4 bytes (`int nParsed` allocated via `push ecx`).
 * - Return: `void` (caller cleans 8 bytes, plain `ret`).
 * 
 * Algorithm & Side Effects:
 * Allocates a 32-bit stack temporary `nParsed`, calls CRT `sscanf(sText, "%d", &nParsed)` (`0x006B29DB`, format string `"%d"` at `0x006E28FC`), and writes the truncated 16-bit value `(int16_t)nParsed` to `*pOutValue`. No other global or heap state is modified.
 * 
 * Edge Cases & Invariants:
 * Does not check the return value of `sscanf`; if `sText` does not begin with a valid decimal integer, `nParsed` remains uninitialized (containing whatever `ECX` held at entry) and its low 16 bits are still written to `*pOutValue`. Values outside `[-32768, 32767]` are silently truncated to 16 bits.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `push ecx` allocates the 4-byte local `nParsed` without `sub esp, 4`, `lea eax, [esp]` takes `&nParsed`, and after `call sscanf` the 3 pushed arguments (`0xC` bytes) plus the 4-byte local (`0x4` bytes) are released together in one `add esp, 0x10` right before `ret`.
 */

#include "je_common.h"
#include <stdio.h>

void ParseInt16FromText(const char* sText, int16_t* pOutValue) {
    int nParsed;
    sscanf(sText, "%d", &nParsed);
    *pOutValue = (int16_t)nParsed;
}
