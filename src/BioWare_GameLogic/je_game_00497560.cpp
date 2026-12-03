// Function: je_game_00497560
// Address:  0x00497560 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:55:22.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00497560
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandStringToNumber implements both the StringToInt (command ID 0xe8 / 232) and StringToFloat NWScript built-in commands. It default-constructs a 12-byte CExoString under an EH guard (state 0), fetches CVirtualMachine from g_pApp->m_pVM (+0x9c), and pops the input string via StackPopString(&sVal), returning -100 (0xffffff9c) on failure. It then calls sVal.CStr() and branches on nCommandId == 0xe8: for StringToInt it calls CRT atoi(szStr) and pushes the result with StackPushInteger; otherwise it calls CRT atof(szStr), narrows the x87 result to 32-bit float via fstp DWORD PTR [esp], and pushes it with StackPushFloat. Finally, it destroys sVal on both exit paths, returning -99 (0xffffff9d) if the stack push fails or 0 on success.
 */

#include <stdlib.h>

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    const char* CStr();
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pVal);
    int32_t StackPushInteger(int32_t nVal);
    int32_t StackPushFloat(float fVal);
};

class CApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

extern CApp* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandStringToNumber(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandStringToNumber(int32_t nCommandId, int32_t nParameters) {
    CExoString sVal;
    CVirtualMachine* pVM = g_pApp->m_pVM;
    if (!pVM->StackPopString(&sVal)) {
        return -100;
    }
    const char* szStr = sVal.CStr();
    int32_t bOk;
    if (nCommandId == 0xe8) {
        bOk = pVM->StackPushInteger(atoi(szStr));
    } else {
        bOk = pVM->StackPushFloat((float)atof(szStr));
    }
    if (!bOk) {
        return -99;
    }
    return 0;
}
