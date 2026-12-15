// Function: je_game_00499e70
// Address:  0x00499e70 (322 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:10:40.760Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499e70
/*
 * Notes:
 * Implements CNWSVirtualMachineCommands::ExecuteCommandStartAreaTransition(int nCommandId, int nParameters) in BioWare_GameLogic.cpp, an NWScript VM built-in command handler that pops transition parameters and dispatches to CServerExoApp.
 * 
 * Parameters & Key Offsets:
 * - __thiscall method cleaning 8 bytes (ret 0x8) with unused receiver.
 * - Loads CVirtualMachine* from g_pAppManager->m_pVirtualMachine (+0x9c) and CServerExoApp* from g_pAppManager->m_pServerExoApp (+0xa0).
 * - Checks unsigned int CServerExoApp::m_nModuleCount at +0x1ec before forwarding the call.
 * - Uses Jade Empire's 12-byte CExoString layout (m_sString, m_nBufferLength, m_nAllocTag).
 * 
 * Algorithm & Side Effects:
 * - Default-constructs local sModuleName and sWaypoint CExoString objects under C++ EH unwinding (states 0 and 1).
 * - Pops five arguments from the NWScript stack in order: two strings (StackPopString), one float (StackPopFloat), and two integers (StackPopInteger). If any pop fails, destroys both strings and returns -100 (0xFFFFFF9C, VM stack underflow).
 * - When pServer->m_nModuleCount > 0, converts the two integer flags to bool (nFadeOut != 0, nSave != 0) and invokes CServerExoApp::StartAreaTransition(sModuleName, sWaypoint, fFadeTime, bFadeOut, bSave).
 * - Destroys both local strings and returns 0.
 * 
 * Codegen Notes:
 * - Combining all five StackPop checks with || places the -100 error epilogue at the tail, matching all 86 instructions with 0 stack delta.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString();
    ~CExoString();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
    int StackPopFloat(float* pValue);
    int StackPopString(CExoString* pValue);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nModuleCount;

    void StartAreaTransition(const CExoString& sModuleName, const CExoString& sWaypoint, float fFadeTime, bool bFadeOut, bool bSave);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWSVirtualMachineCommands {
public:
    int ExecuteCommandStartAreaTransition(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandStartAreaTransition(int nCommandId, int nParameters) {
    CExoString sModuleName;
    CExoString sWaypoint;
    float fFadeTime;
    int nFadeOut;
    int nSave;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopString(&sModuleName) ||
        !pVM->StackPopString(&sWaypoint) ||
        !pVM->StackPopFloat(&fFadeTime) ||
        !pVM->StackPopInteger(&nFadeOut) ||
        !pVM->StackPopInteger(&nSave)) {
        return -100;
    }

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    if (pServer->m_nModuleCount > 0) {
        pServer->StartAreaTransition(sModuleName, sWaypoint, fFadeTime, nFadeOut != 0, nSave != 0);
    }

    return 0;
}
