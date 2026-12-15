// Function: je_res_006993d0
// Address:  0x006993d0 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:09:57.040Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006993d0
/*
 * Notes:
 * CScriptFormatter::FormatVariable (0x006993d0, Resource_Scripting.cpp) formats a script/debug variable into a human-readable `"%s %s = %s"` string representing `<type> <name> = <value>`, returning the resulting `CExoString` by value.
 * 
 * ABI & Parameters:
 * - `__thiscall` (`ret 0x10`) with hidden return-value pointer (`CExoString*` at `[esp+0x44]`) followed by three explicit arguments: `void* pValue` (`[esp+0x48]`), `const CExoString& sName` (`[esp+0x4c]`), and `void* pType` (`[esp+0x50]`).
 * - `CExoString` is 12 bytes (`char* m_sString`, `unsigned int m_nBufferLength`, `int m_nPoolId`) with default constructor (`0x653480`), copy constructor (`0x653540`), destructor (`0x5a1a50`), `CStr()` (`0x653f10`), and `__cdecl` variadic `Format(const char*, ...)` (`0x653fc0`).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs local `CExoString sResult` on the stack (`[esp+0x10]`).
 * 2. Evaluates `FormatValue(pValue, pType)` (`0x698fd0`) and `FormatType(pType)` (`0x698e80`) into stack temporaries, retrieves C-string pointers via `CStr()` for the type, `sName`, and value, and calls `sResult.Format("%s %s = %s", ...)`.
 * 3. Destroys both temporary `CExoString`s in reverse construction order, copy-constructs `sResult` into the hidden return slot, marks the return-slot bitmask at `[esp+0xc] = 1`, destroys `sResult`, and returns the hidden slot pointer in `EAX`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/EHsc` emits a 3-state SEH unwind table (`0x6df351`) tracking `sResult` and both `CExoString` temporaries across `Format`, with a `0x28`-byte local frame (`3 * 12` bytes for three `CExoString`s + 4 bytes for the return-slot construction flag).
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nPoolId;

    CExoString();
    CExoString(const CExoString& sOther);
    ~CExoString();

    const char* CStr() const;
    void __cdecl Format(const char* sFormat, ...);
};

struct CScriptFormatter {
    CExoString FormatType(void* pType);
    CExoString FormatValue(void* pValue, void* pType);
    CExoString FormatVariable(void* pValue, const CExoString& sName, void* pType);
};

CExoString CScriptFormatter::FormatVariable(void* pValue, const CExoString& sName, void* pType) {
    CExoString sResult;
    sResult.Format("%s %s = %s",
        FormatType(pType).CStr(),
        sName.CStr(),
        FormatValue(pValue, pType).CStr());
    return sResult;
}
