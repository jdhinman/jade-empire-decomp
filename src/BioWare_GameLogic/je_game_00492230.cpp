// Function: je_game_00492230
// Address:  0x00492230 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:03:30.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492230
/*
 * Notes:
 * Implements an unimplemented or deprecated NWScript virtual machine command stub in CNWVirtualMachineCommands that consumes one string argument. It retrieves the global VM pointer from g_pGameApp+0x9c, constructs a local 12-byte CExoString (guarded by SEH state 0), and pops the string argument via CVirtualMachine::StackPopString. If the stack pop fails, it destroys sParam and returns -100 (0xffffff9c, stack underflow). Otherwise, it logs an assertion at source line 0x527e (21118) through g_pEngineApp+0x08, destroys sParam (SEH state -1), and returns 0. Modders can hook this stub to repurpose the command opcode for custom NWScript extensions taking a string argument.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    CExoString();
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CAssertLogger {
public:
    void LogAssert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CEngineApp {
    uint32_t m_pad00[2];
    CAssertLogger* m_pLogger;
};

extern CEngineApp* g_pEngineApp;

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pString);
};

struct CGameApp {
    uint32_t m_pad00[39];
    CVirtualMachine* m_pVM;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandStubString(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandStubString(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    CExoString sParam;
    if (!pVM->StackPopString(&sParam)) {
        return -100;
    }
    g_pEngineApp->m_pLogger->LogAssert(0x527e, "NWVirtualMachineCommands.cpp", "Unimplemented");
    return 0;
}
