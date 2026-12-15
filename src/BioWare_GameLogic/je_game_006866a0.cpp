// Function: je_game_006866a0
// Address:  0x006866a0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:40:19.920Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006866a0
/*
 * Notes:
 * CGameBehaviorNode::CGameBehaviorNode (BioWare_GameLogic.cpp, VA 0x006866A0) is the default constructor (__thiscall, 0 stack args, returning `this` in EAX) for a polymorphic game-logic behavior/state node derived from CGameBehaviorBase.
 * 
 * Layout and initialization:
 * - Base class `CGameBehaviorBase` occupies bytes `+0x00..+0xD3` (including the vtable pointer at `+0x00`) and is initialized first via `CGameBehaviorBase::CGameBehaviorBase()` (VA 0x00686240).
 * - Derived fields zero-initialized in the constructor body: four 32-bit fields at `+0xD4`, `+0xD8`, `+0xDC`, and `+0xE0` (state, flags, priority, timer), two 32-bit fields at `+0xEC` and `+0xF0` (target pointer/id), and a 1-byte active flag at `+0xE4`. Bytes `+0xE5..+0xEB` are left uninitialized padding/reserved space.
 * - The derived vtable pointer (0x00714084) is installed at `[this+0x00]` and `this` is returned in EAX.
 * 
 * Edge cases and invariants: because no throwing calls occur after the base constructor returns and no derived members have non-trivial destructors, no SEH frame (`fs:[0]`) is needed.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): `eax` is zeroed once (`xor eax, eax`) and reused for all six 32-bit zero stores plus the `al` byte store at `+0xE4`. Because `[esi+0x00]` does not alias the derived fields, MSVC sinks the vtable assignment `mov DWORD PTR [esi], <vftable>` to immediately precede `mov eax, esi; pop esi; ret`.
 */

#include "je_common.h"

class CGameBehaviorBase {
public:
    unsigned char m_pad04[0xD0];

    CGameBehaviorBase();
    virtual void Reset();
};

class CGameBehaviorNode : public CGameBehaviorBase {
public:
    int m_nState;
    int m_nFlags;
    int m_nPriority;
    int m_nTimer;
    unsigned char m_bActive;
    unsigned char m_padE5[7];
    int m_pTarget;
    int m_nTargetId;

    CGameBehaviorNode();
    virtual void Reset();
};

CGameBehaviorNode::CGameBehaviorNode() {
    m_nState = 0;
    m_nFlags = 0;
    m_nPriority = 0;
    m_nTimer = 0;
    m_pTarget = 0;
    m_nTargetId = 0;
    m_bActive = 0;
}
