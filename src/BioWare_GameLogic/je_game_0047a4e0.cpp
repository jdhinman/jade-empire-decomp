// Function: je_game_0047a4e0
// Address:  0x0047a4e0 (266 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:31:10.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a4e0
/*
 * Notes:
 * This is the central NWScript command dispatch table router (CScriptCmds::ExecuteCommand) for all 1,059 (0x423) script engine commands in Jade Empire. It validates that nCmd is in [0, 0x422] and checks the 4-byte member-function-pointer table at m_pHandlers10 (+0x10). If a command slot is null, it formats an error string by concatenating a prefix with CExoString(nCmd) and reports an assertion at line 0x3e5 via g_pAssert->m_pLog08->AssertFail. If the handler pointer is non-null, it invokes (this->*m_pHandlers10[nCmd])(nCmd, nParams) and returns its status code; otherwise it returns VM error -103 (0xffffff99). Modders adding custom NWScript commands can expand or patch m_pHandlers10 and the 0x423 upper bound.
 */

typedef int int32_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString(const char* szStr);
    CExoString(int32_t nVal);
    ~CExoString();

    CExoString operator+(const CExoString& rhs) const;
    const char* CStr() const;
};

struct CAssertLog {
    void AssertFail(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertMgr {
    char m_pad0[8];
    CAssertLog* m_pLog08;
};

extern CAssertMgr* g_pAssert;

static inline void LogAssert(int32_t nLine, const char* szFile, const CExoString& sMsg) {
    CAssertLog* pLog = g_pAssert->m_pLog08;
    pLog->AssertFail(nLine, szFile, sMsg.CStr());
}

struct CScriptCmds {
    typedef int32_t (CScriptCmds::*CmdHandler)(int32_t nCmd, int32_t nParams);

    char m_pad0[0x10];
    CmdHandler* m_pHandlers10;

    int32_t ExecuteCommand(int32_t nCmd, int32_t nParams);
};

int32_t CScriptCmds::ExecuteCommand(int32_t nCmd, int32_t nParams) {
    if (nCmd < 0 || nCmd >= 0x423) {
        return -103;
    }
    if (m_pHandlers10[nCmd] == 0) {
        LogAssert(0x3e5, "NWVirtualMachineCommands.cpp", CExoString("Invalid command: ") + CExoString(nCmd));
    }
    if (m_pHandlers10[nCmd] != 0) {
        return (this->*m_pHandlers10[nCmd])(nCmd, nParams);
    }
    return -103;
}
