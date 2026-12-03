// Function: je_game_00490d30
// Address:  0x00490d30 (189 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:45:22.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490d30
/*
 * Notes:
 * Implements an NWScript virtual machine query command handler in CNWVirtualMachineCommands that returns a formatted string from a 0x24-byte stack-allocated info/context object. It constructs CInfoObj on the stack (whose internal char buffer enables /GS stack cookie protection, entering SEH state 0), fetches the global VM pointer from g_pGameApp+0x9c, and calls CInfoObj::GetString(0, 2) returning a 12-byte CExoString via hidden sret into a named local variable (entering SEH state 1). It then pushes sVal onto the script stack via CVirtualMachine::StackPushString. Regardless of success or overflow, both sVal and info are destroyed in reverse order (SEH states 0 then -1) and the security cookie is validated; it returns -99 (0xffffff9d, stack overflow) on push failure or 0 on success.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CExoString {
public:
    ~CExoString();
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nCapacity;
};

class CInfoObj {
public:
    CInfoObj();
    ~CInfoObj();
    CExoString GetString(int32_t a1, int32_t a2);

    char m_szData[0x24];
};

class CVirtualMachine {
public:
    int32_t StackPushString(const CExoString& sVal);
};

struct CGameApp {
    uint32_t m_pad00[39];
    CVirtualMachine* m_pVM;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetInfo(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetInfo(int32_t nCommandId, int32_t nParameters) {
    CInfoObj info;
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    CExoString sVal = info.GetString(0, 2);
    if (!pVM->StackPushString(sVal)) {
        return -99;
    }
    return 0;
}
