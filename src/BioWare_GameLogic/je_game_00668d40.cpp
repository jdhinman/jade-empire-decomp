// Function: je_game_00668d40
// Address:  0x00668d40 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:18:41.971Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668d40
/*
 * Notes:
 * CArea::GetNumberEnvironmentTriggers() returns the count of environment trigger entries defined in an area's static resource template (`CResObject`) in BioWare_GameLogic.cpp (originally defined inline in `c:\backup\bioware\jadepc\warriors\carea.h` at line 325 / 0x145).
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the `CArea` instance.
 * - `m_pResObject` (`this + 0x1C`): pointer to the area's static `CResObject` blueprint/template record, which stores `int m_nNumEnvironmentTriggers` at offset `0x14C`.
 * - `g_pExoBase` (global pointer): holds `CExoDebug* m_pExoDebug` at offset `0x08`.
 * 
 * Algorithm and side effects:
 * Checks whether `m_pResObject` (`this + 0x1C`) is NULL. If NULL, reports a debug assertion via `g_pExoBase->m_pExoDebug->Assert(0x145, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetNumberEnvironmentTriggerss() Static CResObject NULL")` (preserving the original double-`s` typo in the assertion string). Then dereferences `m_pResObject` and returns `m_nNumEnvironmentTriggers` in EAX.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), `this` is preserved in ESI across the conditional `CExoDebug::Assert` call, and the compiler tail-duplicates the final load-and-return epilogue (`mov ecx/edx, [esi+0x1c]; mov eax, [reg+0x14c]; pop esi; ret`) across both the assertion fallthrough path (ECX) and the non-null fast path (EDX).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CResObject {
public:
    uint8_t m_pad00[0x14c];
    int m_nNumEnvironmentTriggers;
};

class CArea {
public:
    uint8_t m_pad00[0x1c];
    CResObject* m_pResObject;

    int GetNumberEnvironmentTriggers();
};

int CArea::GetNumberEnvironmentTriggers() {
    if (m_pResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x145,
            "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
            "CArea::GetNumberEnvironmentTriggerss() Static CResObject NULL"
        );
    }
    return m_pResObject->m_nNumEnvironmentTriggers;
}
