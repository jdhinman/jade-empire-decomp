// Function: je_game_00499d10
// Address:  0x00499d10 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:32:21.143Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499d10
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandPopStringStub implements a no-op or stripped NWScript command handler that consumes a single string argument from the virtual machine stack. It fetches the active CVirtualMachine pointer from offset +0x9c of g_pApp, default-constructs a 12-byte stack CExoString under an EH guard (state 0), and calls CVirtualMachine::StackPopString(&sVal). It then resets the EH state to -1 and destroys the local CExoString on both return paths, returning -100 (0xffffff9c, stack underflow/pop error) if StackPopString fails or 0 on success. Modders wanting to repurpose a deprecated or stubbed single-string NWScript command can hook this function and inspect sVal right after StackPopString succeeds.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pVal);
};

class CApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVM;
};

extern CApp* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandPopStringStub(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandPopStringStub(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pApp->m_pVM;
    CExoString sVal;
    if (!pVM->StackPopString(&sVal)) {
        return -100;
    }
    return 0;
}
