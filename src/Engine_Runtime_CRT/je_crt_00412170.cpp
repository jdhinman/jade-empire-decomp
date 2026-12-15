// Function: je_crt_00412170
// Address:  0x00412170 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:53:54.562Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00412170
/*
 * Notes:
 * CExoTextField::GetTextOrEmpty (VA 0x00412170, 65 bytes) is a __thiscall string-accessor method in Engine_Runtime_CRT.cpp that returns a by-value copy of an embedded CExoString member when non-empty, or a freshly constructed empty CExoString ("") otherwise. It is called from 0x004121C0.
 * 
 * Struct layout and parameters: `this` (ECX) holds an embedded `CExoString m_sText` at offset +0x00 (`char* m_sString` at +0x00, `unsigned int m_nBufferLength` at +0x04). Because `CExoString` is returned by value with non-trivial copy/converting constructors and destructor, MSVC passes a hidden `sret` destination pointer at `[esp+0x04]` and returns that same pointer in EAX (`ret 0x4`).
 * 
 * Algorithm and side effects: Calls `CExoString::operator!=(const char*)` (0x006539E0) with `NULL` (`push 0`) to test whether `m_sText` holds a non-empty string. If non-zero, constructs the return slot via `CExoString::CExoString(const CExoString&)` (0x00653540) from `m_sText`. Otherwise constructs the return slot via `CExoString::CExoString(const char*)` (0x006534B0) with the empty string literal `""` (0x006E1635).
 * 
 * Compiler codegen: Under MSVC .NET 2003 (/O2 /Oy /EHsc), the non-trivial `~CExoString()` destructor causes the compiler to allocate a 4-byte return-UDT tracking slot (`push ecx; mov DWORD PTR [esp+0x8], 0`) without emitting an SEH frame because both return paths construct directly into `sret`, matching all 24 instructions with zero stack delta.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString(const char* sSource);
    CExoString(const CExoString& sOther);
    ~CExoString();

    int operator!=(const char* sOther) const;
};

class CExoTextField {
public:
    CExoString m_sText;

    CExoString GetTextOrEmpty() const;
};

CExoString CExoTextField::GetTextOrEmpty() const
{
    if (m_sText != 0) {
        return m_sText;
    }
    return CExoString("");
}
