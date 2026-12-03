// Function: je_game_00491f40
// Address:  0x00491f40 (277 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:09:42.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491f40
/*
 * Notes:
 * ### Overview
 * `sub_00491f40` (`CNWVirtualMachineCommands::ExecuteCommandStub`) is a stubbed/deprecated NWScript VM command handler taking two string arguments and returning an engine structure (type `0`, e.g., an effect). Rather than constructing an object, it logs two diagnostic assertions (`0x51F4` and `0x51F5`) and pushes a `NULL` engine structure.
 * 
 * ### Execution Flow
 * 1. Constructs two 12-byte `CString0C` locals (`s1`, `s2`, EH `trylevel 0` and `1`) and pops `s2` then `s1` via `g_pApp->m_p9C->StackPopString` (`sub_00694af0`). If either pop fails, destroys both strings and returns `-100` (`0xFFFFFF9C`).
 * 2. Calls `g_pApp->m_p08->Log` (`sub_006531f0`) twice with codes `0x51F4` and `0x51F5`.
 * 3. Pushes `(0, NULL)` via `StackPushEngineStructure` (`sub_00694c40`), destroys `s2` and `s1`, and returns `0` on success or `-99` (`0xFFFFFF9D`) on stack overflow.
 * 
 * ### Modding Notes
 * - Any NWScript calling this command receives an empty/invalid engine structure handle regardless of the two string parameters passed.
 */

#include "je_common.h"

struct CString0C {
    char* m_sString;
    int32_t m_nLen;
    int32_t m_nAlloc;

    CString0C();
    ~CString0C();
};

struct CLogger {
    void Log(int32_t nCode, const char* sFile, const char* sMsg);
};

struct CVirtualMachine {
    int32_t StackPopString(CString0C* pOut);
    int32_t StackPushEngineStructure(int32_t nType, void* pStruct);
};

struct CAppManager {
    uint8_t m_pad00[0x08];
    CLogger* m_p08;
    uint8_t m_pad0C[0x90];
    CVirtualMachine* m_p9C;
};

extern CAppManager* g_pApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandStub(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandStub(int32_t nCmdId, int32_t nNumParams) {
    CVirtualMachine* pVM = g_pApp->m_p9C;
    CString0C s1;
    CString0C s2;
    if (!pVM->StackPopString(&s2)) {
        return -100;
    }
    if (!pVM->StackPopString(&s1)) {
        return -100;
    }
    g_pApp->m_p08->Log(0x51f4, "file.cpp", "msg");
    g_pApp->m_p08->Log(0x51f5, "file.cpp", 0);
    return pVM->StackPushEngineStructure(0, 0) ? 0 : -99;
}
