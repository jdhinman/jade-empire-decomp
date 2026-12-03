// Function: je_game_00485520
// Address:  0x00485520 (153 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:17:41.284Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485520
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetString implements a zero-input NWScript virtual machine command handler that returns a string value onto the script stack. It retrieves the active CVirtualMachine pointer from offset +0x9c of the global application object, default-constructs a 12-byte stack CExoString under an EH guard (state 0), and assigns into it the string returned by a global manager query (GetString). It then pushes the string onto the VM stack via CVirtualMachine::StackPushString. Before returning, it steps the EH state back to -1 and destroys the local CExoString on both return paths, returning -99 (0xffffff9d, stack push error) if StackPushString fails or 0 on success. Modders hooking NWScript command dispatch can intercept this handler to override the returned string value.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CVirtualMachine {
public:
    int32_t StackPushString(const CExoString& sVal);
};

class CApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

class CSourceMgr {
public:
    const CExoString& GetString();
};

extern CApp* g_pApp;
extern CSourceMgr* g_pSourceMgr;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetString(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetString(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pApp->m_pVM;
    CExoString sVal;
    sVal = g_pSourceMgr->GetString();
    if (!pVM->StackPushString(sVal)) {
        return -99;
    }
    return 0;
}
