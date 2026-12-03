// Function: je_game_00480600
// Address:  0x00480600 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:07:02.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00480600
/*
 * Notes:
 * Implements the NWScript ExecuteScript VM command handler inside CNWVirtualMachineCommands. It retrieves the global virtual machine pointer from the game application singleton at offset +0x9c, then pops two arguments off the script stack in reverse push order: first the target object ID via StackPopObject, then the script resource name as a CExoString via StackPopString. If either stack pop fails due to stack underflow or type mismatch, the handler cleans up the local CExoString and returns error code -100 (0xffffff9c, VM stack underflow). Otherwise, it checks the command dispatcher mode flag at this+0x04: when mode equals 1 (normal execution), it invokes CVirtualMachine::RunScript(&sScript, nObjId, 1) to execute the named script with the specified target object as OBJECT_SELF; otherwise it invokes RunScript(&sScript, 0xffffffff, 0) with INVALID_OBJECT_ID. Finally, it destroys sScript and returns 0 for success. Modders can hook this handler to intercept, log, or redirect dynamic ExecuteScript calls at runtime.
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

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pObjId);
    int32_t StackPopString(CExoString* pString);
    int32_t RunScript(CExoString* pScript, uint32_t nObjId, int32_t bValid);
};

struct CGameApp {
    uint32_t m_pad00[39];
    CVirtualMachine* m_pVM;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    uint32_t m_pad00;
    int32_t m_nMode04;

    int32_t ExecuteCommandExecuteScript(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandExecuteScript(int32_t nCommandId, int32_t nParameters) {
    CExoString sScript;
    uint32_t nObjId;
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    if (!pVM->StackPopObject(&nObjId)) {
        return -100;
    }
    if (!pVM->StackPopString(&sScript)) {
        return -100;
    }
    if (m_nMode04 == 1) {
        pVM->RunScript(&sScript, nObjId, 1);
    } else {
        pVM->RunScript(&sScript, 0xffffffff, 0);
    }
    return 0;
}
