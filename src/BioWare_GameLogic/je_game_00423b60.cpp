// Function: je_game_00423b60
// Address:  0x00423b60 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:42:12.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423b60
/*
 * Notes:
 * CArea::GetLayout() (0x00423b60, 63 B) retrieves a pointer/reference to the area's layout resource reference (`CResRef`) in the BioWare Aurora/Odyssey area subsystem, defined in carea.h (line 312 / 0x138).
 * 
 * Parameters & Key Struct Offsets (`CArea`, `this` in ECX via `__thiscall`, 0 stack args):
 * - `+0x1c` (`CResArea* m_pResObject`): Pointer to the area's static resource object (`CResObject`).
 * - `CResArea +0x118` (`CResRef m_resLayout`): Layout resource reference embedded within the area resource data.
 * 
 * Globals & Algorithm:
 * - Checks `g_bUseOverrideLayout` (0x76cc4c, 32-bit flag). If nonzero, immediately returns `&g_resOverrideLayout` (0x76cc50), bypassing the area's own static resource object (useful for debug/development layout overrides).
 * - Otherwise, verifies `m_pResObject != NULL`. If null, logs an assertion via `g_pExoBase->m_pExoDebug->Assert(0x138, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetLayout() Static CResObject NULL")` (`g_pExoBase` at 0x76c588, `m_pExoDebug` at +0x8, `Assert` at 0x6531f0).
 * - Returns `&m_pResObject->m_resLayout` (`m_pResObject + 0x118`).
 * 
 * Edge Cases & Compiler Codegen:
 * - Because `Assert` may return without terminating in release builds, `m_pResObject` is reloaded from `[esi+0x1c]` after the call and offset by `+0x118` (`add eax, 0x118`).
 * - Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this`, the override-flag check is hoisted before `push esi`, and the early-return path emits an inline `pop esi; ret` epilogue with 0 stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    uint32_t m_pad00[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;
extern int g_bUseOverrideLayout;
extern CResRef g_resOverrideLayout;

struct CResArea {
    uint8_t m_pad000[0x118];
    CResRef m_resLayout;
};

class CArea {
public:
    uint8_t m_pad00[0x1C];
    CResArea* m_pResObject;

    CResRef* GetLayout();
};

CResRef* CArea::GetLayout() {
    if (g_bUseOverrideLayout) {
        return &g_resOverrideLayout;
    }
    if (!m_pResObject) {
        g_pExoBase->m_pExoDebug->Assert(
            0x138,
            "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
            "CArea::GetLayout() Static CResObject NULL");
    }
    return &m_pResObject->m_resLayout;
}
