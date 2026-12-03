// Function: je_game_004987b0
// Address:  0x004987b0 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:03:01.203Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004987b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandNoopTwoStrings (VA 0x004987b0, BioWare_GameLogic.cpp) is a NWScript virtual machine command handler that consumes two string arguments from the script stack and performs no runtime side effect in retail builds (typically a stripped debug/logging script intrinsic).
 * 
 * Stack argument popping: default-constructs two 12-byte CExoString locals (sArg1 at [esp+0x10] and sArg2 at [esp+0x04]) under SEH unwinding (states 0 and 1), fetches CVirtualMachine* from g_pGameApp->m_pVM (+0x9c), and pops sArg1 then sArg2 via StackPopString().
 * 
 * Return convention: if either StackPopString() call returns 0, unwinds both CExoString locals and returns -100 (0xffffff9c, standard NWScript VM stack-underflow error code). Otherwise destroys both strings and returns 0 (success).
 * 
 * Modding relevance: confirms this script command safely consumes two string arguments without altering game state, making it a clean hook point if custom script logging is desired.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nUnknown;

    CExoString();
    ~CExoString();
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pOut);
};

class CGameApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandNoopTwoStrings(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandNoopTwoStrings(int32_t nCommandId, int32_t nParameters) {
    CExoString sArg1;
    CExoString sArg2;
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    if (!pVM->StackPopString(&sArg1) || !pVM->StackPopString(&sArg2)) {
        return -100;
    }
    return 0;
}
