// Function: je_game_00490ab0
// Address:  0x00490ab0 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:08:20.999Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490ab0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandPrintString(int nCommandId, int nParameters) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that prints a script-supplied string both to the on-screen debug overlay and to the Aurora Engine debug log.
 * 
 * Key structures and offsets:
 * - CServerExoAppInternal (global g_pServerExoApp): +0x9C CVirtualMachine* m_pVirtualMachine.
 * - CExoBase (global g_pExoBase): +0x08 CExoDebug* m_pExoDebug (accessed via inline getter GetExoDebug()).
 * - CExoDebug: +0x00 CExoString m_sDebugString (12-byte scratch formatting buffer), with release-stubbed WriteToLogFile(const CExoString&, int) and FlushLogFile(int) methods.
 * 
 * Algorithm and side effects:
 * 1. Constructs a local 12-byte CExoString under an MSVC SEH frame and pops a string argument (StackPopString) and integer flag nShowPrefix (StackPopInteger) from the VM stack. If either pop fails, destroys sMessage and returns -100 (VM stack underflow error) via inline early-return epilogues.
 * 2. Calls DebugPrintOnScreen(sMessage.CStr(), 5, 24, 1.0f) to display the message on screen for 1.0 second at coordinates (5, 24).
 * 3. Caches CExoDebug* pDebug = g_pExoBase->GetExoDebug(), formats either "PRINTSTRING: %s\n" (when nShowPrefix == 1) or "%s\n" (otherwise) into pDebug->m_sDebugString via varargs CExoString::Format, then calls WriteToLogFile(m_sDebugString, g_nDefaultLogLevel) and FlushLogFile(g_nDefaultLogLevel).
 * 4. Destroys sMessage and returns 0.
 * 
 * Codegen notes:
 * - Caching pDebug in esi before the prefix check allows MSVC 7.1 (/O2 /EHsc) to tail-merge push esi; call CExoString::Format across both branches, while the inline GetExoDebug() getter ensures eax/ecx receiver loading precedes argument evaluation on FlushLogFile.
 */

#include <stddef.h>

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nStringLength;

    CExoString();
    ~CExoString();
    const char* CStr() const;
    void Format(const char* sFormat, ...);
};

class CExoDebug {
public:
    CExoString m_sDebugString;

    void WriteToLogFile(const CExoString& sMessage, int nLogLevel);
    void FlushLogFile(int nLogLevel);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
    CExoDebug* GetExoDebug() { return m_pExoDebug; }
};

class CVirtualMachine {
public:
    int StackPopString(CExoString* pString);
    int StackPopInteger(int* pValue);
};

class CServerExoAppInternal {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CServerExoAppInternal* g_pServerExoApp;
extern CExoBase* g_pExoBase;
extern int g_nDefaultLogLevel;

void DebugPrintOnScreen(const char* sMessage, int nX, int nY, float fDuration);

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandPrintString(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandPrintString(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pServerExoApp->m_pVirtualMachine;
    CExoString sMessage;
    int nShowPrefix;

    if (!pVM->StackPopString(&sMessage)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nShowPrefix)) {
        return -100;
    }

    DebugPrintOnScreen(sMessage.CStr(), 5, 24, 1.0f);

    CExoDebug* pDebug = g_pExoBase->GetExoDebug();
    if (nShowPrefix == 1) {
        pDebug->m_sDebugString.Format("PRINTSTRING: %s\n", sMessage.CStr());
    } else {
        pDebug->m_sDebugString.Format("%s\n", sMessage.CStr());
    }

    g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sDebugString, g_nDefaultLogLevel);
    g_pExoBase->GetExoDebug()->FlushLogFile(g_nDefaultLogLevel);

    return 0;
}
