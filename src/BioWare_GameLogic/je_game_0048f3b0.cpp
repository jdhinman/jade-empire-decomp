// Function: je_game_0048f3b0
// Address:  0x0048f3b0 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:33:23.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f3b0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandTwoStrings implements a 1-or-2-argument NWScript virtual machine command handler taking one required string and one optional string. It default-constructs sFirst under an EH guard (state 0) and pops it via g_pApp->m_pVM->StackPopString(&sFirst), returning -100 (0xffffff9c, stack underflow error) if the pop fails. It then default-constructs sSecond (advancing EH state to 1) and, when nParameters > 1, pops the optional second string via StackPopString(&sSecond), again returning -100 on failure while unwinding both strings. Finally, it forwards (sFirst, sSecond) by const reference to g_pTargetMgr->HandleStrings, unwinds both strings in reverse order, and returns 0. Modders hooking this script command can inspect or override both string arguments before HandleStrings executes.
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

class CTargetMgr {
public:
    void HandleStrings(const CExoString& s1, const CExoString& s2);
};

extern CApp* g_pApp;
extern CTargetMgr* g_pTargetMgr;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandTwoStrings(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandTwoStrings(int32_t nCommandId, int32_t nParameters) {
    CExoString sFirst;
    CVirtualMachine* pVM1 = g_pApp->m_pVM;
    if (!pVM1->StackPopString(&sFirst)) {
        return -100;
    }
    CExoString sSecond;
    if (nParameters > 1) {
        CVirtualMachine* pVM2 = g_pApp->m_pVM;
        if (!pVM2->StackPopString(&sSecond)) {
            return -100;
        }
    }
    g_pTargetMgr->HandleStrings(sFirst, sSecond);
    return 0;
}
