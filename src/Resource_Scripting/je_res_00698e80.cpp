// Function: je_res_00698e80
// Address:  0x00698e80 (336 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:36:13.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00698e80
/*
 * Notes:
 * CScriptCompilerSymbolTable::GetTypeName (VA 0x00698E80, __thiscall, 336 bytes) translates a compact NWScript internal type-code string into its human-readable type name string (returned by value as a 12-byte CExoString) for compiler diagnostics and symbol reflection.
 * 
 * Parameters & Key Struct Fields:
 * - Hidden return-value pointer (CExoString*): Passed at [esp+0x4] per MSVC UDT-return __thiscall ABI; returned in eax.
 * - sTypeCode (const CExoString&): Encoded type descriptor string (e.g., "v", "i", "f", "o", "s", "e0", "t3").
 * - this+0x00 (CScriptCompilerContext* m_pContext): Compiler context whose field at +0x3B8 points to CScriptEngineInterface* (vtable slot +0x2C: GetEngineTypeName(int)).
 * - this+0x24 (CExoString* m_pStructNames): Contiguous array of 12-byte CExoString struct names indexed by parsed struct ID.
 * 
 * Algorithm & Side Effects:
 * 1. Checks sTypeCode.GetLength() (0x006540A0); if zero, returns CExoString("").
 * 2. Inspects the first character cType = sTypeCode.CStr()[0] (0x00653F10):
 *    - 'v' -> "void", 'i' -> "int", 'f' -> "float", 'o' -> "object", 's' -> "string".
 *    - 'e' -> reads cEngineType = sTypeCode.CStr()[1] and delegates to m_pContext->m_pEngine->GetEngineTypeName(cEngineType - '0').
 *    - 't' -> parses atoi(sTypeCode.CStr() + 1) (0x006B2C72) and returns CExoString("struct ") + m_pStructNames[nStructIndex] via operator+ (0x00653C70).
 *    - Otherwise falls through and returns CExoString("").
 * 
 * Compiler Codegen:
 * MSVC 7.1 allocates a 0x10-byte local frame (4-byte return-object construction flag + 12-byte temporary CExoString for "struct ") with SEH unwinding, shares the CExoString(const char*) tail across all literal branches, and duplicates the epilogue for the 'e' and 't' returns.
 */

extern "C" int __cdecl atoi(const char* szStr);

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocationTag;

    CExoString(const char* szText);
    ~CExoString();
    int GetLength() const;
    const char* CStr() const;
    CExoString operator+(const CExoString& sOther) const;
};

class CScriptEngineInterface {
public:
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    virtual void vfn2() = 0;
    virtual void vfn3() = 0;
    virtual void vfn4() = 0;
    virtual void vfn5() = 0;
    virtual void vfn6() = 0;
    virtual void vfn7() = 0;
    virtual void vfn8() = 0;
    virtual void vfn9() = 0;
    virtual void vfn10() = 0;
    virtual CExoString GetEngineTypeName(int nEngineType) = 0; // +0x2c
};

class CScriptCompilerContext {
public:
    unsigned char m_pad00[0x3b8];
    CScriptEngineInterface* m_pEngine; // 0x3b8
};

class CScriptCompilerSymbolTable {
public:
    CScriptCompilerContext* m_pContext; // 0x00
    unsigned char m_pad04[0x20];
    CExoString* m_pStructNames;         // 0x24

    CExoString GetTypeName(const CExoString& sTypeCode);
};

CExoString CScriptCompilerSymbolTable::GetTypeName(const CExoString& sTypeCode) {
    if (sTypeCode.GetLength() != 0) {
        char cType = sTypeCode.CStr()[0];
        if (cType == 'v') {
            return CExoString("void");
        } else if (cType == 'i') {
            return CExoString("int");
        } else if (cType == 'f') {
            return CExoString("float");
        } else if (cType == 'o') {
            return CExoString("object");
        } else if (cType == 's') {
            return CExoString("string");
        } else if (cType == 'e') {
            char cEngineType = sTypeCode.CStr()[1];
            return m_pContext->m_pEngine->GetEngineTypeName(cEngineType - '0');
        } else if (cType == 't') {
            int nStructIndex = atoi(sTypeCode.CStr() + 1);
            return CExoString("struct ") + m_pStructNames[nStructIndex];
        }
    }
    return CExoString("");
}
