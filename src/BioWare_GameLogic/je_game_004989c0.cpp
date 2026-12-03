// Function: je_game_004989c0
// Address:  0x004989c0 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:35.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004989c0
/*
 * Notes:
 * Purpose: Script VM command handler (BioWare_GameLogic.cpp, __thiscall, 2 unused 4-byte stack arguments: nCommandId and nNumParams, ret 0x8) that pops a 12-byte RAII value/string object from the script stack and conditionally dispatches it to a game subsystem. Struct offsets & layout: Local stack object sValue at [esp+0x0..0xb] (size 0xc, constructed via je_crt_00653480 and destroyed via je_render_005a1a50). Global application singleton pointer g_pGameApp holds a script stack/VM interface pointer at offset +0x9c (callee je_crt_00694af0 returns int32_t nonzero on success) and a game subsystem pointer at offset +0xa0. The subsystem contains an unsigned 32-bit counter/array length at offset +0x1ec and processes the value via je_ai_00425960. ABI & codegen rationale: Compiled under MSVC .NET 2003 (/O2 /Ob2 /Oy /GS /EHsc), the 12-byte local object with a non-trivial destructor generates a standard fs:0x0 SEH frame with 0xc bytes of locals (total cleanup add esp, 0x18) and EH state transitions -1 -> 0 -> -1 around the potentially throwing calls. Accessing g_pGameApp->m_pScriptStack and g_pGameApp->m_pSubsystem through inline singleton/getter methods (GetApp(), GetScriptStack(), GetSubsystem()) causes MSVC 2003 to load the global pointer into eax first and allocate the local object address into edx in both call sites, matching the binary 100%. Testing m_nCount > 0 as uint32_t emits cmp DWORD PTR [ecx+0x1ec], 0x0 followed by jbe. Edge cases: If PopString returns 0, the function resets EH state to -1, invokes the local destructor, and returns -100 (0xffffff9c, standard BioWare VM stack-pop error code). If PopString succeeds but subsystem m_nCount is 0, ProcessString is skipped, the local object is cleanly destroyed, and the handler returns 0 (success).
 */

#include "je_common.h"

struct CScriptString {
    uint32_t m_nData0;
    uint32_t m_nData1;
    uint32_t m_nData2;
    CScriptString();
    ~CScriptString();
};

struct CScriptStack {
    int32_t PopString(CScriptString* pOut);
};

struct CGameSubsystem {
    uint8_t m_pad0[0x1ec];
    uint32_t m_nCount;
    void ProcessString(CScriptString* pStr);
};

struct CGameApp {
    uint8_t m_pad0[0x9c];
    CScriptStack* m_pScriptStack;
    CGameSubsystem* m_pSubsystem;
    CScriptStack* GetScriptStack() { return m_pScriptStack; }
    CGameSubsystem* GetSubsystem() { return m_pSubsystem; }
    static CGameApp* GetApp();
};

extern CGameApp* g_pGameApp;
inline CGameApp* CGameApp::GetApp() { return g_pGameApp; }

class CScriptCommands {
public:
    int32_t sub_004989c0(int32_t nCommandId, int32_t nNumParams);
};

int32_t CScriptCommands::sub_004989c0(int32_t nCommandId, int32_t nNumParams) {
    CScriptString sValue;
    if (!CGameApp::GetApp()->GetScriptStack()->PopString(&sValue)) {
        return -100;
    }
    if (CGameApp::GetApp()->GetSubsystem()->m_nCount > 0) {
        CGameApp::GetApp()->GetSubsystem()->ProcessString(&sValue);
    }
    return 0;
}
