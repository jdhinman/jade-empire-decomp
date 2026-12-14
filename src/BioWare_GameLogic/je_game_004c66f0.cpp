// Function: je_game_004c66f0
// Address:  0x004c66f0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:37:00.923Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c66f0
/*
 * Notes:
 * Role & Subsystem:
 * `CCreature::GetSoundset()` accessor in BioWare_GameLogic.cpp (originally inline in `c:\backup\bioware\jadepc\warriors\CCreature.h`, line 0x425 / 1061; VA 0x004C66F0, 46 bytes). Retrieves the soundset identifier associated with a creature's static resource template.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` (`CCreature*`) in `ECX` and no stack arguments. At offset `+0x1C`, `CCreature` stores `CResObject* m_pStaticResObject`. The global `g_pExoBase` (VA `0x0076C588`) holds `CExoDebug* m_pcExoDebug` at offset `+0x08`.
 * 
 * Algorithm & Side Effects:
 * Checks whether `m_pStaticResObject` (`[this+0x1C]`) is null. If null, it logs/triggers an assertion via `g_pExoBase->m_pcExoDebug->Assert(0x425, "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h", "CCreature::GetSoundset() Static CResObject NULL")` (VA `0x006531F0`). It then reloads `m_pStaticResObject` and dispatches virtual slot 8 (`vtable + 0x20`, `CResObject::GetSoundset()`) to return the creature's soundset ID.
 * 
 * Edge Cases & Invariants:
 * In release builds where `CExoDebug::Assert` returns instead of aborting, execution falls straight through and dereferences `m_pStaticResObject`, which will crash if the static resource pointer is null.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) saves `this` in `ESI` across the potential `Assert` call, reloads `[esi+0x1C]` into `ECX`, pops `ESI`, and optimizes the final virtual call into a tail jump (`jmp DWORD PTR [edx+0x20]`) with `stack_delta = 0`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

struct CExoBase {
    uint32_t m_nPad00;
    uint32_t m_nPad04;
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CResObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual uint32_t GetSoundset() = 0;
};

class CCreature {
public:
    unsigned char m_pad00[0x1C];
    CResObject* m_pStaticResObject;

    uint32_t GetSoundset();
};

uint32_t CCreature::GetSoundset()
{
    if (m_pStaticResObject == 0)
    {
        g_pExoBase->m_pcExoDebug->Assert(
            0x425,
            "c:\\backup\\bioware\\jadepc\\warriors\\CCreature.h",
            "CCreature::GetSoundset() Static CResObject NULL");
    }
    return m_pStaticResObject->GetSoundset();
}
