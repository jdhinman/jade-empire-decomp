// Function: je_game_00482630
// Address:  0x00482630 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:46.167Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482630
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler in BioWare_GameLogic.cpp that queries the active game clock/time subsystem (subsystem ID 0x27 = 39), computes an integer elapsed time value, and pushes it onto the script VM stack. Struct layout & offsets: The global application singleton pointer g_pApp holds the script virtual machine pointer ScriptVM* at offset +0x9c and the subsystem manager pointer SubsystemManager* at offset +0xb4. SubsystemManager::GetSubsystem(int32_t) (je_crt_0055d9f0, __thiscall) returns a pointer to the clock subsystem object (GameClock*), which stores a coarse integer time counter m_nDays at offset +0x190c and a fractional/sub-unit double m_dSeconds at offset +0x1910. The global int32_t multiplier g_nTimeScale scales the +0x190c counter before adding the truncated integer portion of +0x1910. ABI & codegen rationale: Uses __stdcall with two unused 32-bit stack arguments (commandId, numParams; ret 0x8) and a 12-byte local frame (sub esp, 0xc) solely for MSVC .NET 2003 (/O2 /Oi) inline x87 double-to-int32 truncation (fnstcw [esp+0x6], setting RC=11 via or ah,0xc, fldcw, fistp qword ptr [esp+0x8], fldcw). Caching g_pApp->m_pVM in esi and g_pApp->m_pSubsystems in eax before the first GetSubsystem(0x27) call matches the exact register scheduling (mov eax,[eax+0xb4]; push 0x27; mov ecx,eax). Calling ScriptVM::PushInt (je_crt_00694940) and returning pushed ? 0 : -99 produces the branchless neg/sbb/and 0x63/add 0xffffff9d epilogue. Edge cases: If subsystem 0x27 is not initialized (returns null), the handler pushes -1 onto the VM stack without touching the clock fields. If PushInt fails (returns 0, e.g., stack overflow), the command returns error code -99 (0xffffff9d); otherwise it returns 0 (success). Modders altering time scale or inspecting elapsed game time via script should note that m_dSeconds is truncated toward zero rather than rounded and that m_nDays * g_nTimeScale wraps at 32-bit signed int limits.
 */

#include "je_common.h"

extern int32_t g_nTimeScale;

struct GameClock {
    uint8_t pad_0[0x190c];
    int32_t m_nDays;
    double m_dSeconds;

    int32_t GetTime() {
        return m_nDays * g_nTimeScale + (int32_t)m_dSeconds;
    }
};

struct SubsystemManager {
    GameClock* GetSubsystem(int32_t id);
};

struct ScriptVM {
    int32_t PushInt(int32_t value);
};

struct GameApp {
    uint8_t pad_0[0x9c];
    ScriptVM* m_pVM;
    uint8_t pad_a0[0x14];
    SubsystemManager* m_pSubsystems;
};

extern GameApp* g_pApp;

int32_t __stdcall sub_00482630(int32_t commandId, int32_t numParams) {
    ScriptVM* vm = g_pApp->m_pVM;
    SubsystemManager* mgr = g_pApp->m_pSubsystems;
    int32_t value;
    if (mgr->GetSubsystem(0x27) != 0) {
        value = g_pApp->m_pSubsystems->GetSubsystem(0x27)->GetTime();
    } else {
        value = -1;
    }
    return vm->PushInt(value) ? 0 : -99;
}
