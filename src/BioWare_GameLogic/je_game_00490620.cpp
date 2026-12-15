// Function: je_game_00490620
// Address:  0x00490620 (401 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:12:35.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490620
/*
 * Notes:
 * Implements CNWVirtualMachineCommands::ExecuteCommandPrintFloat (NWScript built-in PrintFloat command handler in the Aurora virtual machine subsystem).
 * 
 * Parameters & Layout:
 * - __thiscall on CNWVirtualMachineCommands taking (int nCommandId, int nParameters) with callee stack cleanup (ret 0x8); neither parameter is read directly.
 * - Reads the active CVirtualMachine pointer from g_pExoBase at offset +0x9C and accesses the debug log string object via g_pExoDebug at offset +0x08.
 * - Uses a 12-byte CExoString subclass (m_sString at +0x00, m_nBufferLength at +0x04, m_nMemoryPool at +0x08) with a non-trivial destructor, triggering an EH frame (sub esp, 0x1C).
 * 
 * Algorithm & Side Effects:
 * - Pops four arguments off the VM stack in order: float fValue (StackPopFloat), int nWidth (StackPopInteger), int nDecimals (StackPopInteger), and int bPrintPrefix (StackPopInteger). Any pop failure returns -100 (stack underflow error).
 * - Clamps nWidth to [0, 18] and nDecimals to [0, 9] (values >= 10 clamp to 9).
 * - Builds a printf format string into a local CExoDebugString using either "%%%2d.%02df\n" / "%%%1d.%02df\n" (when bPrintPrefix == 0) or "PRINTFLOAT: %%%2d.%02df\n" / "PRINTFLOAT: %%%1d.%02df\n" (when bPrintPrefix != 0), branching on nWidth >= 10.
 * - Formats fValue (promoted to double in varargs) into the global debug log buffer, invokes WriteToLogFile and FlushLog with g_nLogFlags (both compiled to release-build stubs), destroys the local format string, and returns 0.
 * 
 * Compiler Notes:
 * - Inline CExoDebug::GetLog() accessor reproduces the exact ESI callee-saved hoist before sFormat.CStr() and ECX this-register scheduling on WriteToLogFile/FlushLog.
 */

#include "je_common.h"

class CExoDebugString : public CExoString {
public:
    int m_nMemoryPool;

    CExoDebugString();
    ~CExoDebugString();
    void Format(const char* sFormat, ...);
    void FormatMessage(const char* sFormat, ...);
    char* CStr();
    void WriteToLogFile(CExoDebugString* pString, int nLogFlags);
    void FlushLog(int nLogFlags);
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pfValue);
    int StackPopInteger(int* pnValue);
};

struct CExoBase {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
};

struct CExoDebug {
    unsigned char m_pad00[0x08];
    CExoDebugString* m_pLogString;

    CExoDebugString* GetLog() {
        return m_pLogString;
    }
};

extern CExoBase* g_pExoBase;
extern CExoDebug* g_pExoDebug;
extern int g_nLogFlags;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandPrintFloat(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandPrintFloat(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pExoBase->m_pVirtualMachine;
    float fValue;
    if (!pVM->StackPopFloat(&fValue)) {
        return -100;
    }

    int nWidth;
    if (!pVM->StackPopInteger(&nWidth)) {
        return -100;
    }
    if (nWidth >= 18) {
        nWidth = 18;
    } else if (nWidth < 0) {
        nWidth = 0;
    }

    int nDecimals;
    if (!pVM->StackPopInteger(&nDecimals)) {
        return -100;
    }
    if (nDecimals >= 10) {
        nDecimals = 9;
    } else if (nDecimals < 0) {
        nDecimals = 0;
    }

    int bPrintPrefix;
    if (!pVM->StackPopInteger(&bPrintPrefix)) {
        return -100;
    }

    CExoDebugString sFormat;
    if (!bPrintPrefix) {
        if (nWidth >= 10) {
            sFormat.Format("%%%2d.%02df\n", nWidth, nDecimals);
        } else {
            sFormat.Format("%%%1d.%02df\n", nWidth, nDecimals);
        }
    } else {
        if (nWidth >= 10) {
            sFormat.Format("PRINTFLOAT: %%%2d.%02df\n", nWidth, nDecimals);
        } else {
            sFormat.Format("PRINTFLOAT: %%%1d.%02df\n", nWidth, nDecimals);
        }
    }

    g_pExoDebug->GetLog()->FormatMessage(sFormat.CStr(), fValue);
    g_pExoDebug->GetLog()->WriteToLogFile(g_pExoDebug->GetLog(), g_nLogFlags);
    g_pExoDebug->GetLog()->FlushLog(g_nLogFlags);
    return 0;
}
