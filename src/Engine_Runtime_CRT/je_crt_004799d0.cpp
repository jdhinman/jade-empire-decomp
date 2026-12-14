// Function: je_crt_004799d0
// Address:  0x004799d0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:27:52.633Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004799d0
/*
 * Notes:
 * CParentEntry::GetDisplayName (0x004799d0, 53 bytes, Engine_Runtime_CRT.cpp) is a __thiscall accessor that returns a `CExoString` (`CAuroraString`) by value via hidden structure-return (sret) pointer, delegating to an optional child object at offset `+0x74` or falling back to an empty string.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CParentEntry*` object holding `CSubEntry* m_pSubEntry` at `+0x74`.
 * - Hidden sret pointer (`[esp+0x4]` on entry, shifted to `[esp+0xc]` after `push ecx; push esi`): caller-allocated `CAuroraString*` buffer constructed in place and returned in EAX.
 * 
 * Algorithm & Side Effects:
 * - Loads `m_pSubEntry` from `[this+0x74]` and checks for null.
 * - If non-null, forwards the hidden sret pointer directly to `CSubEntry::GetDisplayName()` (`0x00479930`), constructing the return string directly into the caller's slot.
 * - If null, invokes `CExoString::CExoString(const char*)` (`0x006534b0`) on the sret pointer with the static empty string literal `""` (`0x006e1635`).
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy /EHsc`), returning a class with a non-trivial destructor (`~CAuroraString()`) by value across two return paths causes the compiler to allocate a 4-byte hidden return-constructed flag (`push ecx; mov DWORD PTR [esp+0x4], 0x0`) while omitting the `fs:[0]` SEH frame because no local objects require unwinding before return, and to emit identical `mov eax, esi; pop esi; pop ecx; ret 0x4` epilogues on both branches.
 */

#include "je_common.h"

class CAuroraString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    CAuroraString(const char* szText);
    ~CAuroraString();
};

class CSubEntry {
public:
    CAuroraString GetDisplayName();
};

class CParentEntry {
public:
    unsigned char m_pad00[0x74];
    CSubEntry* m_pSubEntry;

    CAuroraString GetDisplayName();
};

CAuroraString CParentEntry::GetDisplayName() {
    if (m_pSubEntry != 0) {
        return m_pSubEntry->GetDisplayName();
    }
    return CAuroraString("");
}
