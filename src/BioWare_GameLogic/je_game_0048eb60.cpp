// Function: je_game_0048eb60
// Address:  0x0048eb60 (201 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:23:33.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048eb60
/*
 * Notes:
 * Implements an NWScript virtual machine command handler in CNWVirtualMachineCommands that resolves a string resource name to an integer ID or lookup result. It constructs a local 12-byte CExoString (guarded by SEH state 0) and pops the script argument via CVirtualMachine::StackPopString on g_pGameApp+0x9c, returning -100 (0xffffff9c) on stack underflow. Next, it constructs a 16-byte stack-allocated CResRef from the CExoString (whose 16-byte char buffer triggers /GS stack cookie protection) and passes its pointer along with flag 0 to the cdecl resource lookup helper. The returned integer is pushed onto the VM stack via StackPushInteger; if pushing fails, it destroys the string and returns -99 (0xffffff9d, stack overflow), otherwise it destroys the string, validates the security cookie, and returns 0. Modders can hook this command to intercept or override script-driven resource lookups.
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

class CResRef {
public:
    CResRef(const CExoString& sName);
    char m_szResRef[16];
};

extern int32_t __cdecl LookupResourceId(const CResRef* pResRef, int32_t nFlags);

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pString);
    int32_t StackPushInteger(int32_t nValue);
};

struct CGameApp {
    uint32_t m_pad00[39];
    CVirtualMachine* m_pVM;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandLookupResRef(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandLookupResRef(int32_t nCommandId, int32_t nParameters) {
    CExoString sName;
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    if (!pVM->StackPopString(&sName)) {
        return -100;
    }
    CResRef resRef(sName);
    int32_t nVal = LookupResourceId(&resRef, 0);
    if (!pVM->StackPushInteger(nVal)) {
        return -99;
    }
    return 0;
}
