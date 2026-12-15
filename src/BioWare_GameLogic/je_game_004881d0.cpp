// Function: je_game_004881d0
// Address:  0x004881d0 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:00:13.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004881d0
/*
 * Notes:
 * Implements CNWSVirtualMachineCommands::ExecuteCommandGetStringLeft (NWScript command slot 63, table offset 0xfc in the Aurora VM command dispatch table), corresponding to the built-in GetStringLeft(string sString, int nCount) script function in BioWare_GameLogic.cpp.
 * 
 * Parameters & Offsets:
 * - __thiscall method taking (int nCommandId, int nParameters) with ret 0x8 (receiver unused).
 * - Loads the active CVirtualMachine* from g_pAppManager->m_pVirtualMachine at +0x9c.
 * - Uses Jade Empire's 12-byte CExoString layout (char* m_sString at +0x0, unsigned int m_nBufferLength at +0x4, int m_nAllocTag at +0x8).
 * 
 * Algorithm & Edge Cases:
 * - Constructs local sString and sResult under C++ EH unwinding, then pops sString via StackPopString and nCount via StackPopInteger. If either pop fails, destroys locals and returns -100 (0xFFFFFF9C, VM stack underflow).
 * - Evaluates sResult = sString.Left(nCount) via a temporary CExoString and copy assignment, then pushes sResult with StackPushString. Returns -99 (0xFFFFFF9D, VM stack overflow) on push failure, or 0 on success.
 * 
 * Codegen Notes:
 * - Separate early-return if statements for the two pops keep the -100 epilogue inline after the second check, matching all 80 instructions with 0 stack delta and exact EH state transitions (0, 1, 2, -1).
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
    CExoString Left(int nCount) const;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopString(CExoString* pValue);
    int StackPushString(CExoString* pValue);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandGetStringLeft(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandGetStringLeft(int nCommandId, int nParameters) {
    CExoString sString;
    CExoString sResult;
    int nCount;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopString(&sString)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nCount)) {
        return -100;
    }

    sResult = sString.Left(nCount);

    if (!pVM->StackPushString(&sResult)) {
        return -99;
    }

    return 0;
}
