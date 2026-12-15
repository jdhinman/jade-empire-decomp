// Function: je_game_0047a0a0
// Address:  0x0047a0a0 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:09:13.420Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a0a0
/*
 * Notes:
 * CCreature::GetHeadType() returns the active head appearance index for a creature instance in BioWare_GameLogic.cpp (originally defined inline in `c:\backup\bioware\jadepc\warriors\CCreature.h` around line 1039). It supports per-instance head type overrides while falling back to the creature's static template resource (`CResObject`).
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to the CCreature instance.
 * - `m_pResObject` (`this + 0x1C`): pointer to the creature's static `CResObject` blueprint/template record, which stores the default `int m_nHeadType` at offset `0xEC`.
 * - `m_nHeadTypeOverride` (`this + 0x4D0`): signed 32-bit integer holding a runtime override head type; negative values (typically `-1`) indicate no override is set.
 * - `g_pExoBase` (global pointer): holds `CExoDebug* m_pExoDebug` at offset `0x08`.
 * 
 * Algorithm and side effects:
 * 1. Reads `m_nHeadTypeOverride` from `this + 0x4D0`. If it is non-negative (`>= 0`), returns it immediately.
 * 2. Otherwise checks whether `m_pResObject` (`this + 0x1C`) is null. If null, logs a debug assertion via `g_pExoBase->m_pExoDebug->Assert(0x40f, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetHeadType() Static CResObject NULL")`.
 * 3. Reloads `m_pResObject` and returns `m_pResObject->m_nHeadType` (`[ecx + 0xEC]`). Note that if `Assert` returns without terminating on a null `m_pResObject`, the subsequent dereference will fault.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), `this` is preserved in ESI across the conditional `CExoDebug::Assert` call. The signed non-negative check compiles to `mov eax, [esi+0x4d0]; test eax, eax; jge epilogue`, reusing EAX directly as the return register on the fast path.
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
    uint8_t m_pad00[0xec];
    int m_nHeadType;
};

class CCreature {
public:
    uint8_t m_pad00[0x1c];
    CResObject* m_pResObject;
    uint8_t m_pad20[0x4b0];
    int m_nHeadTypeOverride;

    int GetHeadType();
};

int CCreature::GetHeadType() {
    if (m_nHeadTypeOverride >= 0) {
        return m_nHeadTypeOverride;
    }
    if (m_pResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            0x40f,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetHeadType() Static CResObject NULL"
        );
    }
    return m_pResObject->m_nHeadType;
}
