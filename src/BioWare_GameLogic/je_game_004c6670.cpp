// Function: je_game_004c6670
// Address:  0x004c6670 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:47:06.810Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6670
/*
 * Notes:
 * Role & Subsystem: Exact BioWare game logic accessor `CCreature::GetFullName()` (VA 0x004C6670, 47 bytes), originally defined inline in `c:\backup\bioware\jadepc\warriors\CCreature.h` at line 1058 (0x422) and emitted into BioWare_GameLogic.cpp. Returns a pointer/reference to the creature's localized/full name stored inside its static resource object.
 * 
 * Parameters & Struct Layout: Uses __thiscall (this in ECX, 0 stack args) returning a pointer (or C++ reference) in EAX. CCreature holds a pointer `m_pStaticResObject` at offset +0x1C, whose target struct stores `m_sFullName` at offset +0xA0. On assertion failure, reads global `g_pExoBase` (0x0076C588) and dereferences `m_pExoDebug` at +0x08 to call `CExoDebug::Assert` (0x006531F0).
 * 
 * Algorithm, Side Effects & Edge Cases: Preserves ESI for `this`. Checks whether `m_pStaticResObject` (+0x1C) is null; if null, invokes `g_pExoBase->m_pExoDebug->Assert(0x422, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetFullName() Static CResObject NULL")`. Afterward, unconditionally reloads `m_pStaticResObject` (+0x1C) and returns `m_pStaticResObject + 0xA0`. If `Assert` returns instead of aborting when null, the returned pointer is `0x000000A0` (invalid).
 * 
 * Compiler Codegen: MSVC 7.1 /O2 emits a direct memory compare `cmp DWORD PTR [esi+0x1C], 0`, pushes the three `__thiscall` Assert arguments right-to-left (message, file, line `0x422`), and reloads `[esi+0x1C]` with `add eax, 0xA0` before `pop esi; ret`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CCreatureStaticResObject {
    uint8_t m_pad00[0xA0];
    CExoString m_sFullName;
};

class CCreature {
public:
    uint8_t m_pad00[0x1C];
    CCreatureStaticResObject* m_pStaticResObject;

    CExoString* GetFullName();
};

CExoString* CCreature::GetFullName() {
    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x422,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetFullName() Static CResObject NULL");
    }
    return &m_pStaticResObject->m_sFullName;
}
