// Function: je_game_004c6370
// Address:  0x004c6370 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:15:20.704Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6370
/*
 * Notes:
 * CCreature::GetGender() returns the creature's gender identifier byte from its static template resource (`CResObject`) in BioWare_GameLogic.cpp (originally defined inline in `c:\backup\bioware\jadepc\warriors\CCreature.h` at line 1042 / 0x412, right after `CCreature::GetHeadType()`).
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the `CCreature` instance.
 * - `m_pResObject` (`this + 0x1C`): pointer to the creature's static `CResObject` blueprint/template record, which stores `uint8_t m_nGender` at offset `0xD0`.
 * - `g_pExoBase` (global pointer): holds `CExoDebug* m_pExoDebug` at offset `0x08`.
 * 
 * Algorithm and side effects:
 * Checks whether `m_pResObject` (`this + 0x1C`) is NULL. If NULL, reports a debug assertion via `g_pExoBase->m_pExoDebug->Assert(0x412, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetGender() Static CResObject NULL")`. Then loads `m_pResObject` and returns `m_pResObject->m_nGender` in `AL`. As with other `CResObject` accessors in `CCreature.h`, if the assertion does not abort on a NULL `m_pResObject`, dereferencing `m_pResObject + 0xD0` will fault.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), `this` is saved in ESI across the conditional `CExoDebug::Assert` call, and the compiler tail-duplicates the final load-and-return sequence (`mov ecx/edx, [esi+0x1c]; mov al, [reg+0xd0]; pop esi; ret`) across both the assertion fallthrough path (using ECX) and the non-null fast path (using EDX).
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
    uint8_t m_pad00[0xd0];
    uint8_t m_nGender;
};

class CCreature {
public:
    uint8_t m_pad00[0x1c];
    CResObject* m_pResObject;

    uint8_t GetGender();
};

uint8_t CCreature::GetGender() {
    if (m_pResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x412,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetGender() Static CResObject NULL"
        );
    }
    return m_pResObject->m_nGender;
}
