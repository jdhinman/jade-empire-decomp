// Function: je_game_00505960
// Address:  0x00505960 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:01:44.700Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505960
/*
 * Notes:
 * Dispatches a typed gameplay event/action through a table of 56 (`0x38`) member-function handlers (`CGameEventDispatcher::DispatchEvent` in `BioWare_GameLogic.cpp`).
 * 
 * Parameters & Layout:
 * - `this` (`CGameEventDispatcher*`, in `ecx`): dispatcher holding `m_pHandlers` (`EventHandlerFn*` at `+0x8`), an array of 4-byte single-inheritance member function pointers indexed by event type.
 * - `nParam` (`int`, `[esp+0x4]`): context parameter forwarded unchanged to the selected handler.
 * - `pEvent` (`CGameEvent*`, `[esp+0x8]`): event payload containing `m_nEventType` (`uint16_t` at `+0x8`).
 * - Return value (`int`, in `eax`): handler result, or `1` when the event type is out of range or has no registered handler.
 * 
 * Algorithm & Side Effects:
 * - Zero-extends `pEvent->m_nEventType` (`+0x8`) into `int nType`.
 * - Validates `0 < nType < 0x38` (valid IDs `1..55`). If out of bounds, returns `1`.
 * - Looks up `pfnHandler = m_pHandlers[nType]`; if non-null, tail-calls `(this->*pfnHandler)(nParam, pEvent)`, otherwise returns `1`.
 * 
 * Edge Cases & Invariants:
 * - Event type `0` and types `>= 0x38` (56) are safely ignored with return code `1`.
 * - Assumes `pEvent` is non-null and `m_pHandlers` is allocated with at least `0x38` entries.
 * 
 * Codegen Notes:
 * - Storing `nType` in a signed `int` reproduces `movzx eax, WORD PTR [edx+0x8]; test eax, eax; jle; cmp eax, 0x38; jge`, lazy `push/pop esi` around `m_pHandlers[nType]`, and the indirect tail-call `mov [esp+0x8], edx; jmp eax`.
 */

#include "je_common.h"

struct CGameEvent {
    unsigned char m_pad00[0x8];
    uint16_t m_nEventType;
};

class CGameEventDispatcher {
public:
    typedef int (CGameEventDispatcher::*EventHandlerFn)(int nParam, CGameEvent* pEvent);

    unsigned char m_pad00[0x8];
    EventHandlerFn* m_pHandlers;

    int DispatchEvent(int nParam, CGameEvent* pEvent);
};

int CGameEventDispatcher::DispatchEvent(int nParam, CGameEvent* pEvent)
{
    int nType = pEvent->m_nEventType;
    if (nType > 0 && nType < 0x38)
    {
        EventHandlerFn pfnHandler = m_pHandlers[nType];
        if (pfnHandler != 0)
        {
            return (this->*pfnHandler)(nParam, pEvent);
        }
    }
    return 1;
}
