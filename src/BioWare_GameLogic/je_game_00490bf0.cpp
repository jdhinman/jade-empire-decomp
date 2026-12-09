// Function: je_game_00490bf0
// Address:  0x00490bf0 (202 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:23:27.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490bf0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandPrintVector (0x00490bf0, 202 bytes) is an NWScript virtual machine diagnostic command handler in BioWare's Aurora Engine that pops a 3D Vector and prepend flag from the script stack and writes the formatted coordinates to the engine's debug log file.
 * 
 * Parameters & Key Offsets:
 * - Standard VM command signature (int nCommandId, int nParameters), unused because operands come from the script stack.
 * - Reads g_pGameApp->m_pVirtualMachine (+0x9c) to pop Vector vValue (StackPopVector, 0x006949f0) and int bPrepend (StackPopInteger, 0x006948f0).
 * - Accesses g_pExoBase->m_pDebug (+0x08), whose offset +0x00 holds CExoLogString m_sLogString with varargs Format(const char*, ...) (0x00654070), alongside CExoDebug::WriteToLogFile(const CExoLogString&, int) (0x0059f580) and FlushLogChannel(int) (0x0059f310) using global log channel g_nScriptLogChannel (0x0070fa14).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs Vector vValue = (0.0f, 0.0f, 0.0f) and pops vValue and bPrepend; returns -100 if either pop fails.
 * 2. If bPrepend == 1, formats `"PRINTVECTOR: %.3f, %.3f, %.3f\n"` with (vValue.x, vValue.y, vValue.z), writes m_sLogString to the script log channel, and flushes; otherwise repeats the same 3-call log sequence with `"%.3f, %.3f, %.3f\n"`. Returns 0.
 * 
 * Codegen Notes:
 * Expanding all three logging calls (`Format`, `WriteToLogFile`, `FlushLogChannel`) inside both `if (bPrepend == 1)` and `else` (matching BioWare's logging macro seen in neighbor `ExecuteCommandPrintObject`) causes MSVC 7.1 to emit the 8-byte aligned frame (`and esp, 0xfffffff8`) and head/tail-merge both branches with exact `ecx`/`eax`/`edx` scratch register assignment.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
    Vector() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CExoLogString {
    char* m_sString;
    uint32_t m_nBufferLength;
    void Format(const char* szFormat, ...);
};

struct CExoDebug {
    CExoLogString m_sLogString;
    void WriteToLogFile(const CExoLogString& sMsg, int nChannel);
    void FlushLogChannel(int nChannel);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;
extern int g_nScriptLogChannel;

struct CVirtualMachine {
    int StackPopVector(Vector* pOut);
    int StackPopInteger(int* pOut);
};

struct CGameApp {
    uint8_t m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine; // +0x9C

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
};

extern CGameApp* g_pGameApp;

struct CNWVirtualMachineCommands {
    int ExecuteCommandPrintVector(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandPrintVector(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;

    Vector vValue;
    int bPrepend;
    CVirtualMachine* pVM = g_pGameApp->GetVirtualMachine();

    if (!pVM->StackPopVector(&vValue)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&bPrepend)) {
        return -100;
    }

    if (bPrepend == 1) {
        g_pExoBase->m_pDebug->m_sLogString.Format("PRINTVECTOR: %.3f, %.3f, %.3f\n", vValue.x, vValue.y, vValue.z);
        g_pExoBase->m_pDebug->WriteToLogFile(g_pExoBase->m_pDebug->m_sLogString, g_nScriptLogChannel);
        g_pExoBase->m_pDebug->FlushLogChannel(g_nScriptLogChannel);
    } else {
        g_pExoBase->m_pDebug->m_sLogString.Format("%.3f, %.3f, %.3f\n", vValue.x, vValue.y, vValue.z);
        g_pExoBase->m_pDebug->WriteToLogFile(g_pExoBase->m_pDebug->m_sLogString, g_nScriptLogChannel);
        g_pExoBase->m_pDebug->FlushLogChannel(g_nScriptLogChannel);
    }

    return 0;
}
