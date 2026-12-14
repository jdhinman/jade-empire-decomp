// Function: je_res_00656c00
// Address:  0x00656c00 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:17.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00656c00
/*
 * Notes:
 * Subsystem & Role:
 * Converting constructor (`CExoResRef::CExoResRef(const CExoString&)`, adjacent to `exoresman.cpp` in `Resource_Scripting.cpp`) that initializes a 16-byte Aurora resource reference (`CExoResRef`) from a `CExoString` by delegating to `CExoResRef::operator=(const CExoString&)` (`0x00655210`).
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` constructor convention (`this` in `ECX`, `const CExoString& rString` at `[esp+0x4]`, callee-cleaned via `ret 0x4`, returning `this` in `EAX`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `rString` pointer into `EAX`, reserves 16 bytes on the stack (`sub esp, 0x10`) for the discarded by-value `CExoResRef` return temporary of `operator=`, and saves `ESI`.
 * 2. Caches `this` in `ESI`, pushes `rString` and the address of the 16-byte stack temporary (`lea ecx, [esp+0x8]; push ecx`), sets `ECX = ESI`, and invokes `CExoResRef::operator=(const CExoString&)` (`0x00655210`).
 * 3. Returns `this` in `EAX`, restores `ESI` and stack (`add esp, 0x10`), and cleans the 4-byte argument (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * Because `operator=` returns a 16-byte `CExoResRef` by value rather than by reference, `*this = rString;` forces MSVC 7.1 `/O2 /Oy` to allocate a 16-byte hidden return buffer on the stack, reproducing all 13 instructions (32 bytes) with zero stack delta.
 */

struct CExoStringRef {
    char* m_sString;
    unsigned int m_nBufferLength;
};

class CExoResRef {
public:
    char m_resRef[16];

    CExoResRef operator=(const CExoStringRef& rString);
    CExoResRef(const CExoStringRef& rString);
};

CExoResRef::CExoResRef(const CExoStringRef& rString) {
    *this = rString;
}
