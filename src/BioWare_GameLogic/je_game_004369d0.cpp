// Function: je_game_004369d0
// Address:  0x004369d0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:12:35.168Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004369d0
/*
 * Notes:
 * CCreature::GetRank (BioWare_GameLogic.cpp, originally inlined/emitted from `c:\backup\bioware\jadepc\warriors\CCreature.h` line 1064, 59 bytes, __thiscall) returns a creature's static rank integer from its associated `CResCreature` resource object, logging a diagnostic assertion if the static resource pointer is null.
 * 
 * Parameters & Key Struct Layout (CCreature in ECX):
 * - `CCreature+0x1c`: `m_pStaticResObject` (`CResCreature*`), pointer to the creature's static resource template object.
 * - `CResCreature+0xfc`: `m_nRank` (`int`), the creature's rank value returned in `EAX`.
 * - `g_pExoBase` (global VA `0x0076c588`): pointer to `CExoBase`, whose `m_pDebugLog` (`CExoDebug*`) sits at offset `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether `m_pStaticResObject == NULL`.
 * 2. If null, invokes `g_pExoBase->m_pDebugLog->WriteToLogFile(1064, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetRank() Static CResObject NULL")` (VA `0x006531f0`, `__thiscall` with 3 stack arguments).
 * 3. Dereferences `m_pStaticResObject->m_nRank` (`+0xfc`) and returns it (note: execution still dereferences `m_pStaticResObject` after the non-fatal log call, matching the original assertion macro behavior).
 * 
 * Compiler Codegen Notes:
 * - MSVC 7.1 `/O2` tail-duplicates the `return m_pStaticResObject->m_nRank;` epilogue across both control-flow paths: the post-assert path reloads `[esi+0x1c]` into `ecx`, while the non-null fast path loads `[esi+0x1c]` into `edx`, matching all 18 instructions and 59 bytes with stack_delta 0.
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
    unsigned char m_padCreature[0xfc];
    int m_nRank;
};

class CCreature {
public:
    int GetRank();

    unsigned char m_padBase[0x1c];
    CResCreature* m_pStaticResObject;
};

int CCreature::GetRank() {
    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pDebugLog->WriteToLogFile(
            1064,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetRank() Static CResObject NULL");
    }
    return m_pStaticResObject->m_nRank;
}
