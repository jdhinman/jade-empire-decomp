// Function: je_game_00488500
// Address:  0x00488500 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:59:38.153Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488500
/*
 * Notes:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandGetStringLeft`) that extracts a substring of a given character count from an input string on the VM stack.
 * 
 * Signature & Parameters:
 * `__thiscall` member function taking `(int nCommandId, int nParameters)` (`ret 0x8`), both unused in the handler body. Accesses the global application manager pointer (`ds:0x76C924`) and reads the active `CVirtualMachine*` at offset `+0x9C`.
 * 
 * Algorithm & Side Effects:
 * 1. Constructs two local 12-byte `CExoString` objects (`sInput` at `[esp+0x14]` and `sResult` at `[esp+0x08]`, SEH states 0 and 1) and an integer `nCount` (`[esp+0x04]`).
 * 2. Pops the source string via `CVirtualMachine::StackPopString(&sInput)` (`0x694AF0`) and the integer length via `CVirtualMachine::StackPopInteger(&nCount)` (`0x6948F0`). If either pop fails, unwinds both strings and returns `-100` (`0xFFFFFF9C`, VM stack underflow error).
 * 3. Invokes `sInput.Left(nCount)` (`0x654410`, returning a 12-byte temporary `CExoString` at `[esp+0x20]`, SEH state 2), assigns it into `sResult` (`0x653700`), and destroys the temporary.
 * 4. Pushes `sResult` onto the VM stack via `CVirtualMachine::StackPushString(&sResult)` (`0x694B40`). Returns `-99` (`0xFFFFFF9D`, VM stack overflow error) on failure, or `0` on success.
 * 
 * Codegen Details:
 * Splitting the two stack-pop guards into separate `if` statements keeps the merged `-100` early-return epilogue inline right after `StackPopInteger` instead of sinking it to the function tail.
 */

#include "je_common.h"

class CExoString12 {
public:
    char* m_sString;
    int m_nLength;
    int m_nBufferLength;

    CExoString12();
    ~CExoString12();
    CExoString12& operator=(const CExoString12& rhs);
    CExoString12 Left(int nCount);
};

class CVirtualMachine {
public:
    int StackPopString(CExoString12* pOutString);
    int StackPopInteger(int* pOutInt);
    int StackPushString(CExoString12* pInString);
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetStringLeft(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetStringLeft(int nCommandId, int nParameters) {
    CExoString12 sInput;
    CExoString12 sResult;
    int nCount;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopString(&sInput)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nCount)) {
        return -100;
    }

    sResult = sInput.Left(nCount);

    if (!pVM->StackPushString(&sResult)) {
        return -99;
    }

    return 0;
}
