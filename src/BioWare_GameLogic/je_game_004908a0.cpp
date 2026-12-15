// Function: je_game_004908a0
// Address:  0x004908a0 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:40:16.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004908a0
/*
 * Notes:
 * NWScript VM command handler `CVirtualMachineCmds::ExecuteCommandWriteTimestampedLogEntry(int32_t nCommandId, int32_t nParameters)` in `BioWare_GameLogic.cpp`.
 * 
 * Algorithm & behavior:
 * 1. Default-constructs a local 12-byte `CExoString sMessage` (EH unwind state 0) and pops the script string argument via `g_pServerExoApp->GetVirtualMachine()->StackPopString(&sMessage)` (`0x0076C924` + `0x9C`, `0x00694AF0`). If the pop fails, destroys `sMessage` and returns `-100` (`0xFFFFFF9C`, VM stack underflow error).
 * 2. Obtains a formatted timestamp string via `g_pExoBase->GetExoDebug()->GetCurrentTimestamp(": ")` (`0x0076C588` + `0x08`, `0x00653290`), passing an implicit temporary `CExoString(": ")` (EH state 1 -> 3).
 * 3. Formats `"%s %s\n"` with `sTimestamp.CStr()` and `sMessage.CStr()` into `CExoDebug::m_sLogBuffer` (at offset `+0x00` of `CExoDebug`, `0x00654070`).
 * 4. Invokes `CExoDebug::WriteToLogFile(m_sLogBuffer, g_nDefaultLogChannel)` (`0x0059F580`) and `CExoDebug::FlushLogFile(g_nDefaultLogChannel)` (`0x0059F310`), both release-build stubs (`ret 8` / `ret 4`), using channel global `0x0070FA14`, then destroys `sTimestamp` and `sMessage` and returns `0`.
 * 
 * Codegen note: Accessing `m_pVirtualMachine` and `m_pExoDebug` through inline getters (`GetVirtualMachine()`, `GetExoDebug()`) matches the shrink-wrapped `push esi`, scratch register phase, and `0x24`-byte frame layout exactly.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString();
    CExoString(const char* szSource);
    ~CExoString();

    const char* CStr() const;
    void __cdecl Format(const char* szFormat, ...);
};

class CVirtualMachine {
public:
    int32_t StackPopString(CExoString* pOutString);
};

class CServerExoApp {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }
};

class CExoDebug {
public:
    CExoString m_sLogBuffer;

    CExoString GetCurrentTimestamp(const CExoString& sSeparator);
    void WriteToLogFile(const CExoString& sMessage, int32_t nChannel);
    void FlushLogFile(int32_t nChannel);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pExoDebug;

    CExoDebug* GetExoDebug() {
        return m_pExoDebug;
    }
};

extern CServerExoApp* g_pServerExoApp;
extern CExoBase* g_pExoBase;
extern int32_t g_nDefaultLogChannel;

class CVirtualMachineCmds {
public:
    int32_t ExecuteCommandWriteTimestampedLogEntry(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCmds::ExecuteCommandWriteTimestampedLogEntry(int32_t nCommandId, int32_t nParameters) {
    CExoString sMessage;
    if (!g_pServerExoApp->GetVirtualMachine()->StackPopString(&sMessage)) {
        return -100;
    }
    CExoString sTimestamp = g_pExoBase->GetExoDebug()->GetCurrentTimestamp(": ");
    g_pExoBase->GetExoDebug()->m_sLogBuffer.Format("%s %s\n", sTimestamp.CStr(), sMessage.CStr());
    g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogBuffer, g_nDefaultLogChannel);
    g_pExoBase->GetExoDebug()->FlushLogFile(g_nDefaultLogChannel);
    return 0;
}
