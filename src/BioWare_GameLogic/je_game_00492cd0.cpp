// Function: je_game_00492cd0
// Address:  0x00492cd0 (423 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:01:51.450Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492cd0
/*
 * Notes:
 * Role/Subsystem:
 * Part of BioWare's NWScript virtual machine command implementer (`CVirtualMachineCmdImplementer::ExecuteCommandSetCalendar` in `BioWare_GameLogic.cpp`). Implements the `SetCalendar(int nYear, int nMonth, int nDay)` script command, normalizing overflowed day/month values against calendar globals and advancing the world clock forward without allowing backward time travel.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CVirtualMachineCmdImplementer*` (unused); `(int nCommandId, int nParameters)` on stack (`ret 0x8`).
 * - `g_pAppManager` (`0x76c924`): `+0x9c` = `m_pVirtualMachine` (`StackPopInteger` at `0x6948f0`), `+0xd0` = `m_pWorldTimer` (`GetWorldTime` `0x4a5b40`, `GetCalendarDayFromAdjustedTime` `0x4a5770`, `CompareWorldTimes` `0x4a5940`, `GetWorldTimeCalendarDayAndTime` `0x4a5750`, `SetWorldTime` `0x4a5820`).
 * - `g_pExoBase` (`0x76c588`) -> `+0x08` (`m_pDebug`): logs `"SetCalendar %d/%d/%d"` via `WriteToLogFile` (`0x654070`).
 * - Calendar bounds in `.rdata`/`.data`: `g_nDaysPerMonth` (`0x6ec844` = `28`), `g_nMonthsPerYear` (`0x6ec838` = `11`), `g_nMaxCalendarYear` (`0x6ec82c` = `1400`).
 * 
 * Algorithm & Side Effects:
 * 1. Pops `nYear`, `nMonth`, and `nDay` via `StackPopInteger`; returns `-100` (`0xffffff9c`) if any pop fails.
 * 2. Logs `"SetCalendar %d/%d/%d"` with `(nDay, nMonth, nYear)`.
 * 3. If all three values are non-negative, wraps `nDay` modulo `g_nDaysPerMonth + 1` (carrying into `nMonth`) and `nMonth` modulo `g_nMonthsPerYear + 1` (carrying into `nYear`).
 * 4. If `(unsigned int)nYear <= g_nMaxCalendarYear`, fetches current `(nCurDay, nCurTime)` and computes `nNewDay`. Only if `CompareWorldTimes(nCurDay, nCurTime, nNewDay, nCurTime) != 1` (i.e., new date is not in the past) does it snapshot the 64-bit world tick, apply `SetWorldTime(nNewDay, nCurTime, 0)`, and call `AdvanceGameTimers(nNewTotal - nOldTotal, 0)` (`0x40a7f0`). Returns `0`.
 * 
 * Modding & Codegen Notes:
 * Explains why NWScript `SetCalendar` silently refuses negative arguments, years above `1400`, or dates earlier than the current game day. Uses unsigned `div` for carry quotients and signed `idiv` for remainders, matching the mixed unsigned/signed calendar arithmetic in Aurora's timer code.
 */

class CExoDebug {
public:
    void WriteToLogFile(const char* szFormat, ...);
};

class CExoBase {
public:
    unsigned char m_pad00[8];
    CExoDebug* m_pDebug;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
};

class CWorldTimer {
public:
    void GetWorldTime(unsigned int* pnDay, unsigned int* pnTimeOfDay);
    unsigned int GetCalendarDayFromAdjustedTime(int nYear, int nMonth, int nDay);
    int CompareWorldTimes(unsigned int nDay1, unsigned int nTime1, unsigned int nDay2, unsigned int nTime2);
    unsigned __int64 GetWorldTimeCalendarDayAndTime();
    void SetWorldTime(unsigned int nDay, unsigned int nTimeOfDay, int bForce);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x30];
    CWorldTimer* m_pWorldTimer;
    CWorldTimer* GetWorldTimer() { return m_pWorldTimer; }
};

extern CAppManager* g_pAppManager;
extern CExoBase* g_pExoBase;
extern unsigned int g_nDaysPerMonth;
extern unsigned int g_nMonthsPerYear;
extern unsigned int g_nMaxCalendarYear;

extern "C" void AdvanceGameTimers(__int64 nDelta, int bFlag);

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandSetCalendar(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetCalendar(int nCommandId, int nParameters) {
    int nDay;
    int nMonth;
    int nYear;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nYear)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nMonth)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nDay)) {
        return -100;
    }
    g_pExoBase->m_pDebug->WriteToLogFile("SetCalendar %d/%d/%d", nDay, nMonth, nYear);
    if (nYear < 0 || nMonth < 0 || nDay < 0) {
        return 0;
    }
    unsigned int nDaysInMonth = g_nDaysPerMonth + 1;
    nMonth += (unsigned int)nDay / nDaysInMonth;
    nDay %= (int)nDaysInMonth;
    unsigned int nMonthsInYear = g_nMonthsPerYear + 1;
    nYear += (unsigned int)nMonth / nMonthsInYear;
    nMonth %= (int)nMonthsInYear;
    if ((unsigned int)nYear <= g_nMaxCalendarYear) {
        unsigned int nCurDay;
        unsigned int nCurTime;
        g_pAppManager->GetWorldTimer()->GetWorldTime(&nCurDay, &nCurTime);
        unsigned int nNewDay = g_pAppManager->GetWorldTimer()->GetCalendarDayFromAdjustedTime(nYear, nMonth, nDay);
        if (g_pAppManager->GetWorldTimer()->CompareWorldTimes(nCurDay, nCurTime, nNewDay, nCurTime) != 1) {
            unsigned __int64 nOldTotal = g_pAppManager->GetWorldTimer()->GetWorldTimeCalendarDayAndTime();
            CWorldTimer* pTimer = g_pAppManager->GetWorldTimer();
            pTimer->SetWorldTime(pTimer->GetCalendarDayFromAdjustedTime(nYear, nMonth, nDay), nCurTime, 0);
            unsigned __int64 nNewTotal = g_pAppManager->GetWorldTimer()->GetWorldTimeCalendarDayAndTime();
            unsigned __int64 nDelta = nNewTotal - nOldTotal;
            AdvanceGameTimers(nDelta, 0);
        }
    }
    return 0;
}
