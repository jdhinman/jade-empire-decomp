// Function: je_game_005059c0
// Address:  0x005059c0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:15:16.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005059c0
/*
 * Notes:
 * CCreature::GetExperienceValue (BioWare_GameLogic.cpp, originally emitted from `c:\backup\bioware\jadepc\warriors\CCreature.h` line 1063, 59 bytes, __thiscall) returns the experience-point value awarded by a creature from its static `CResCreature` resource template, logging an assertion if the static resource pointer is null.
 * 
 * Parameters & Key Struct Layout (`CCreature` in ECX):
 * - `CCreature+0x1c`: `m_pStaticResObject` (`CResCreature*`), pointer to the creature's static resource template object.
 * - `CResCreature+0x114`: `m_nExperienceValue` (`int`), the creature's base XP value returned in `EAX`.
 * - `g_pExoBase` (global VA `0x0076c588`): pointer to `CExoBase`, whose `m_pDebugLog` (`CExoDebug*`) sits at offset `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Tests whether `m_pStaticResObject == NULL`.
 * 2. If null, logs a diagnostic assertion via `g_pExoBase->m_pDebugLog->WriteToLogFile(1063, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetExperienceValue() Static CResObject NULL")` (VA `0x006531f0`).
 * 3. Loads and returns `m_pStaticResObject->m_nExperienceValue` (`+0x114`), still dereferencing after the non-fatal assertion log.
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 `/O2` tail-duplicates the return sequence across both branches: the post-log path reloads `[esi+0x1c]` into `ecx`, whereas the fast non-null path loads `[esi+0x1c]` into `edx`, matching all 18 instructions and 59 bytes with stack_delta 0.
 */

class CExoDebug {
public:
    void WriteToLogFile(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    void* m_pApp;
    void* m_pResMan;
    CExoDebug* m_pDebugLog;
};

extern CExoBase* g_pExoBase;

struct CResCreature {
    unsigned char m_padCreature[0x114];
    int m_nExperienceValue;
};

class CCreature {
public:
    int GetExperienceValue();

    unsigned char m_padBase[0x1c];
    CResCreature* m_pStaticResObject;
};

int CCreature::GetExperienceValue() {
    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pDebugLog->WriteToLogFile(
            1063,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetExperienceValue() Static CResObject NULL");
    }
    return m_pStaticResObject->m_nExperienceValue;
}
