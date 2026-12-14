// Function: je_render_005bea10
// Address:  0x005bea10 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:39:38.136Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bea10
/*
 * Notes:
 * Role & Subsystem:
 * ASCII MDL / model definition directive dispatcher (`CAuroraModelAsciiParser::ParseNodeDirective`) in the Aurora renderer (`Aurora_Renderer_D3D9.cpp`), called from 0x0059CFB0. Matches the `"node"` keyword prefix on an incoming ASCII model line and delegates parsing of the node header and properties to the node-section handler.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CAuroraModelAsciiParser` parser state instance, forwarded as the second argument to the node-section parser.
 * - pszLine (`const char*`, `[esp+4]` at entry): null-terminated ASCII line buffer from the model file.
 * 
 * Algorithm & Side Effects:
 * Compares the first 4 bytes of `pszLine` against the literal `"node"` via `strncmp` (0x006B2C80). If the prefix does not match (non-zero return), returns immediately without modifying parser state (`ret 4`). If it matches, advances `pszLine` past the 4-character `"node"` prefix (`pszLine + 4`) and invokes the `__cdecl` helper `ParseModelNodeSection(pszLine + 4, this)` (0x005BDF90).
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves `this` in `esi` and `pszLine` in `edi` across the `strncmp` call, cleans the 12-byte `__cdecl` argument frame (`add esp, 0xC`), increments `edi` in place (`add edi, 4`) before pushing `(pszLine + 4, this)` for the second `__cdecl` call, and restores `edi`/`esi` before `ret 4`.
 */

#include "je_common.h"

extern "C" int strncmp(const char* pszA, const char* pszB, unsigned int nCount);

class CAuroraModelAsciiParser;
extern "C" void ParseModelNodeSection(const char* pszArgs, CAuroraModelAsciiParser* pParser);

class CAuroraModelAsciiParser {
public:
    void ParseNodeDirective(const char* pszLine);
};

void CAuroraModelAsciiParser::ParseNodeDirective(const char* pszLine) {
    if (strncmp(pszLine, "node", 4) == 0) {
        ParseModelNodeSection(pszLine + 4, this);
    }
}
