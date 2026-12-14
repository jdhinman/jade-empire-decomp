// Function: je_game_006818d0
// Address:  0x006818d0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:04.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006818d0
/*
 * Notes:
 * Resource name setter in `BioWare_GameLogic.cpp` (`CSWGameResourceRecord::SetResourceName`) that copies the C-string representation of a by-value 16-byte `CResRef` into an inline 64-byte (`0x40`) character buffer at offset +0x10.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, 16-byte `CResRef` struct passed by value on the stack (`[esp+0x4..0x13]` on entry), cleaned up by callee (`ret 0x10`). Returns `void`.
 * 
 * Algorithm and side effects:
 * 1. Preserves ESI on the stack and caches `this` from ECX in ESI.
 * 2. Evaluates `CopyFixedString(m_szResourceName, cResRef.GetCStr(), 0x40)` right-to-left:
 *    - Pushes `0x40` (64-byte maximum count) onto the stack.
 *    - Computes `&cResRef` (`lea ecx, [esp+0xc]`) and invokes `CResRef::GetCStr()` (`__thiscall`, 0 stack arguments) to obtain a `const char*` in EAX, then pushes EAX.
 *    - Advances ESI by +0x10 to point to `this->m_szResourceName`, pushes ESI, and calls the `__cdecl` 3-argument string-copy helper (`strncpy`), cleaning 12 bytes (`add esp, 0xc`).
 * 3. Restores ESI and returns, cleaning the 16-byte by-value `CResRef` parameter (`ret 0x10`).
 * 
 * Edge cases and codegen notes:
 * - Because `CResRef::GetCStr()` takes zero stack arguments, MSVC 7.1 `/O2` pushes the `0x40` count argument first and keeps it on the stack across the `GetCStr()` call.
 * - Exact 31-byte, 12-instruction match (`stack_delta=0`).
 */

#include <stddef.h>

extern "C" char* __cdecl CopyFixedString(char* pDest, const char* pSrc, size_t nCount);

struct CResRef {
    char m_szResRef[16];
    const char* GetCStr() const;
};

class CSWGameResourceRecord {
public:
    unsigned char m_pad00[0x10];
    char m_szResourceName[0x40];

    void SetResourceName(CResRef cResRef);
};

void CSWGameResourceRecord::SetResourceName(CResRef cResRef) {
    CopyFixedString(m_szResourceName, cResRef.GetCStr(), 0x40);
}
