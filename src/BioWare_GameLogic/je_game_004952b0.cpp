// Function: je_game_004952b0
// Address:  0x004952b0 (235 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:02:18.059Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004952b0
/*
 * Notes:
 * CScriptCommands::ExecuteCommandSetTime(int32_t nCommandId, int32_t nParameters) (0x004952b0, 235 bytes) implements the NWScript SetTime(int nHour, int nMinute, int nSecond, int nMillisecond) virtual machine command handler in BioWare_GameLogic.cpp.
 * 
 * Parameters & Globals:
 * - this (ecx): CScriptCommands handler object; nCommandId and nParameters (stack +0x4, +0x8, callee-cleaned via ret 0x8) are standard VM command dispatch arguments.
 * - g_pAppManager (0x0076c924): provides CVirtualMachine* m_pVirtualMachine at +0x9c and CWorldTimer* m_pWorldTimer at +0xd0.
 * - g_pDebugSystem (0x0076c588): provides CDebugLog* m_pLog at +0x08 for printf-style diagnostic logging (0x00654070).
 * 
 * Algorithm & Side Effects:
 * 1. Pops four integer parameters (nHour, nMinute, nSecond, nMillisecond) from the VM stack via CVirtualMachine::StackPopInteger (0x006948f0). If any pop fails, immediately returns -100 (0xffffff9c, stack underflow error).
 * 2. Logs "SetTime %02d:%02d:%02d.%03d" with the four popped values to g_pDebugSystem->m_pLog->Printf.
 * 3. Snapshots the current 64-bit world time via CWorldTimer::GetWorldTime() (0x004a5750), applies the new clock time via CWorldTimer::SetTime(nHour, nMinute, nSecond, nMillisecond) (0x004a5d90), computes the 64-bit delta nNewTime - nOldTime, and notifies subsystems via NotifyWorldTimeDelta(nDelta, 0) (0x0040a7f0, cdecl).
 * 4. Returns 0 (success).
 * 
 * Codegen Notes:
 * Using four separate if (!pVM->StackPopInteger(...)) return -100; checks keeps the shared error epilogue inline at L28 instead of sinking it to the function tail, and storing GetWorldTime() - nOldTime into a local int64_t nDelta schedules sbb edx,edi cleanly before push 0x0.
 */

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pValue);
};

class CWorldTimer {
public:
    int64_t GetWorldTime();
    void SetTime(int32_t nHour, int32_t nMinute, int32_t nSecond, int32_t nMillisecond);
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    uint8_t m_padA0[0x30];
    CWorldTimer* m_pWorldTimer;
};

struct CDebugLog {
    void __cdecl Printf(const char* szFormat, ...);
};

struct CDebugSystem {
    uint8_t m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CAppManager* g_pAppManager;
extern CDebugSystem* g_pDebugSystem;
extern "C" void NotifyWorldTimeDelta(int64_t nDelta, int32_t nFlags);

class CScriptCommands {
public:
    int32_t ExecuteCommandSetTime(int32_t nCommandId, int32_t nParameters);
};

int32_t CScriptCommands::ExecuteCommandSetTime(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nHour;
    int32_t nMinute;
    int32_t nSecond;
    int32_t nMillisecond;

    if (!pVM->StackPopInteger(&nHour))
        return -100;
    if (!pVM->StackPopInteger(&nMinute))
        return -100;
    if (!pVM->StackPopInteger(&nSecond))
        return -100;
    if (!pVM->StackPopInteger(&nMillisecond))
        return -100;

    g_pDebugSystem->m_pLog->Printf(
        "SetTime %02d:%02d:%02d.%03d",
        nHour, nMinute, nSecond, nMillisecond
    );

    int64_t nOldTime = g_pAppManager->m_pWorldTimer->GetWorldTime();
    g_pAppManager->m_pWorldTimer->SetTime(nHour, nMinute, nSecond, nMillisecond);
    int64_t nDelta = g_pAppManager->m_pWorldTimer->GetWorldTime() - nOldTime;
    NotifyWorldTimeDelta(nDelta, 0);
    return 0;
}
