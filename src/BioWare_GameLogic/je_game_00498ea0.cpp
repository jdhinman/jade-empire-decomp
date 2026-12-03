// Function: je_game_00498ea0
// Address:  0x00498ea0 (166 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:02:30.824Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498ea0
/*
 * Notes:
 * Purpose: CGameLogic::sub_00498ea0 is a BioWare script VM command handler (BioWare_GameLogic.cpp) taking standard script command parameters (nCommandId, nParameters). It default-constructs a 12-byte RAII local parameter object (ctor je_crt_00653480, dtor je_render_005a1a50), pops a value into it from the script virtual machine (je_crt_00694af0), and if the target subsystem has at least one active entry, forwards the popped object to the subsystem handler (je_ai_00425940) before returning 0.
 * 
 * Struct Offsets: Global engine pointer g_pGameEngine stores CVirtualMachine* at +0x9c and CGameSubsystem* at +0xa0. Within CGameSubsystem, offset +0x1ec holds an unsigned 32-bit count (m_nActiveCount). The local CScriptParam object occupies 12 bytes (0x0c) at [esp+0x00..0x0b].
 * 
 * ABI & Codegen Rationale: Implemented as a non-static member function (__thiscall, 2 unused 32-bit stack arguments, ret 0x8). Under MSVC .NET 2003 (/O2 /EHsc /GS), the 12-byte scalar-field local object with a non-trivial destructor installs a standard fs:0x0 EH frame (saved link at [esp+0xc], EH state at [esp+0x14], adjusted to [esp+0x18] after argument push) without triggering a /GS security cookie. Using inline accessors (GetGameEngine, GetVirtualMachine, GetSubsystem, GetActiveCount) reproduces MSVC 7.1's exact register selection (mov eax, ds:<addr>; lea edx, [esp]). Comparing unsigned m_nActiveCount > 0 emits cmp DWORD PTR [ecx+0x1ec], 0 followed by jbe.
 * 
 * Edge Cases: If StackPopParam returns 0 (stack underflow or type mismatch), the function sets EH state to -1, invokes the local destructor, and returns error code -100 (0xffffff9c) without accessing CGameSubsystem. If m_nActiveCount is 0, ProcessParam is skipped, the local object is cleanly destroyed, and 0 is returned. The global engine pointer is reloaded after StackPopParam because the external call may alias global state.
 */

#include "je_common.h"

struct CScriptParam {
    uint32_t m_nField0;
    uint32_t m_nField4;
    uint32_t m_nField8;

    CScriptParam();
    ~CScriptParam();
};

struct CVirtualMachine {
    int32_t StackPopParam(CScriptParam* pOutParam);
};

struct CGameSubsystem {
    uint8_t m_pad[0x1ec];
    uint32_t m_nActiveCount;

    uint32_t GetActiveCount() const { return m_nActiveCount; }
    void ProcessParam(CScriptParam* pParam);
};

struct CGameEngine {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameSubsystem* m_pSubsystem;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameSubsystem* GetSubsystem() { return m_pSubsystem; }
};

extern CGameEngine* g_pGameEngine;
inline CGameEngine* GetGameEngine() { return g_pGameEngine; }

class CGameLogic {
public:
    int32_t sub_00498ea0(int32_t nCommandId, int32_t nParameters);
};

int32_t CGameLogic::sub_00498ea0(int32_t nCommandId, int32_t nParameters) {
    CScriptParam param;
    if (!GetGameEngine()->GetVirtualMachine()->StackPopParam(&param)) {
        return -100;
    }
    if (GetGameEngine()->GetSubsystem()->GetActiveCount() > 0) {
        GetGameEngine()->GetSubsystem()->ProcessParam(&param);
    }
    return 0;
}
