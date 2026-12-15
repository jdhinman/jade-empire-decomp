// Function: je_game_00488920
// Address:  0x00488920 (334 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:34:18.722Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488920
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetSubString implements the NWScript GetSubString(string sString, int nStart, int nCount) virtual machine built-in action handler.
 * 
 * Parameters & Layout:
 * - `__thiscall` method taking `(int nCommandId, int nParameters)` (`ret 0x8`); both parameters are unused by the body.
 * - `CClientExoApp` (`g_pClientExoApp`) stores `CVirtualMachine* m_pVirtualMachine` at offset +0x9C.
 * - `CExoString` is 12 bytes (`char* m_sString`, `unsigned int m_nBufferLength`, `int m_nMemoryTag`) with default constructor, non-trivial destructor, copy-assignment `operator=`, and value-returning `SubString(int, int)`.
 * - Local stack frame (`sub esp, 0x2C`, 44 bytes) holds `sSource` (+0x18), `sResult` (+0x0C), `nStart` (+0x08), `nCount` (+0x04), plus the temporary `CExoString` returned by `SubString` (+0x24).
 * 
 * Algorithm & Error Codes:
 * - Default-constructs `sSource` (EH state 0) and `sResult` (EH state 1).
 * - Pops three arguments from the script VM stack in order: `StackPopString(&sSource)`, `StackPopInteger(&nStart)`, `StackPopInteger(&nCount)`.
 * - If any pop fails, cleans up both `CExoString` locals and returns `-100` (`0xFFFFFF9C`, VM stack underflow error).
 * - Computes `sResult = sSource.SubString(nStart, nCount)` (temporary constructed at EH state 2 and destroyed immediately after assignment).
 * - Pushes `sResult` onto the VM stack via `StackPushString(sResult)`. If push fails, cleans up and returns `-99` (`0xFFFFFF9D`, VM stack overflow error); otherwise returns `0` (success).
 * 
 * Compiler Codegen Notes:
 * - Splitting the three `StackPop*` checks into separate `if (!...) return -100;` statements keeps the `-100` cleanup epilogue inline immediately after the third check rather than sinking it to the function tail.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemoryTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString SubString(int nStart, int nCount) const;
};

class CVirtualMachine {
public:
    int StackPopString(CExoString* pString);
    int StackPopInteger(int* pValue);
    int StackPushString(const CExoString& sString);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CClientExoApp* g_pClientExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetSubString(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetSubString(int nCommandId, int nParameters) {
    CExoString sSource;
    CExoString sResult;
    int nStart;
    int nCount;

    CVirtualMachine* pVM = g_pClientExoApp->m_pVirtualMachine;
    if (!pVM->StackPopString(&sSource)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nStart)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nCount)) {
        return -100;
    }

    sResult = sSource.SubString(nStart, nCount);

    if (!pVM->StackPushString(sResult)) {
        return -99;
    }

    return 0;
}
