// Function: je_game_00479dd0
// Address:  0x00479dd0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:42.052Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479dd0
/*
 * Notes:
 * Actor attribute getter `CGameActor::GetAlignmentFlag` (VA `0x00479dd0`, 31 bytes) in the BioWare game logic subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `this`), takes no stack arguments, returns `int` in `eax`, preserves `esi`, and uses zero local stack frame.
 * 
 * Algorithm and side effects:
 * 1. Saves `this` (`ecx`) in `esi` and dispatches virtual method slot 31 (`GetStats` at vtable offset `+0x7c`).
 * 2. If `GetStats()` returns `nullptr`, returns the default fallback value `1`.
 * 3. Otherwise, dispatches `GetStats()` a second time on `esi`, reads the 32-bit integer field `m_nAlignmentFlag` at offset `+0x70` of the returned `CActorStats` object, restores `esi`, and returns it.
 * 
 * Edge cases and codegen notes:
 * - Safely returns `1` when the actor has no attached stats sub-object.
 * - Calling `GetStats()` directly in both the null check and return expression reproduces the exact double virtual dispatch (`call [eax+0x7c]` followed by `call [edx+0x7c]`) under MSVC 7.1 `/O2 /Oy` with 15/15 exact instruction parity and `stack_delta == 0`.
 */

#include "je_common.h"

struct CActorStats {
    unsigned char m_pad000[0x70];
    int m_nAlignmentFlag; // +0x70
};

class CGameActor {
public:
    virtual void Pad00(); virtual void Pad01(); virtual void Pad02(); virtual void Pad03();
    virtual void Pad04(); virtual void Pad05(); virtual void Pad06(); virtual void Pad07();
    virtual void Pad08(); virtual void Pad09(); virtual void Pad10(); virtual void Pad11();
    virtual void Pad12(); virtual void Pad13(); virtual void Pad14(); virtual void Pad15();
    virtual void Pad16(); virtual void Pad17(); virtual void Pad18(); virtual void Pad19();
    virtual void Pad20(); virtual void Pad21(); virtual void Pad22(); virtual void Pad23();
    virtual void Pad24(); virtual void Pad25(); virtual void Pad26(); virtual void Pad27();
    virtual void Pad28(); virtual void Pad29(); virtual void Pad30();
    virtual CActorStats* GetStats(); // 0x7c (slot 31)

    int GetAlignmentFlag();
};

int CGameActor::GetAlignmentFlag() {
    if (GetStats() != 0) {
        return GetStats()->m_nAlignmentFlag;
    }
    return 1;
}
