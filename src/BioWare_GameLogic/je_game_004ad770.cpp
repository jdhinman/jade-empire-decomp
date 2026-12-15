// Function: je_game_004ad770
// Address:  0x004ad770 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:44:34.556Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad770
/*
 * Notes:
 * CGameObject::SendObjectEvent(uint32_t nParam1, uint32_t nParam2, uint32_t nParam3, uint32_t nParam4, uint32_t nUnused) (0x004ad770, 63 B) extracts a bitfield from a game object's flags/identifier word and forwards an event request to the global application's event dispatcher in the BioWare game logic subsystem.
 * 
 * Parameters & Key Struct Offsets (`this` in ECX via `__thiscall`, 5 stack args `ret 0x14`):
 * - `nParam1..nParam4` (`[esp+0x4]..[esp+0x10]`): Four 32-bit event parameters forwarded directly to `DispatchEvent`.
 * - `nUnused` (`[esp+0x14]`): Fifth stack parameter consumed by `ret 0x14` but unused by this forwarding wrapper.
 * - `CGameObject +0x08` (`uint32_t m_nObjectFlags`): Bit-packed object flags/handle word.
 * - Global `g_pGameApp` (0x76c924) -> `+0xa0` (`CGameEventDispatcher* m_pEventDispatcher`): Application-level event dispatcher (`DispatchEvent` at 0x460920, which switches on event type in range 2..15).
 * - Globals `g_nObjectTypeMask` (0x6e8340, value 0x07f80000) and `g_nObjectTypeShift` (0x6e8344, value 0x13 / 19): Bitmask and shift count extracting an 8-bit field (bits 19..26) via unsigned right shift (`shr edx, cl`).
 * 
 * Algorithm & Compiler Codegen:
 * - Caching `g_pGameApp->m_pEventDispatcher` into a local pointer `pDispatcher` before the call keeps `eax` live across all seven pushed arguments (`0`, `1`, `nParam4..nParam1`, extracted field).
 * - With `eax` occupied, MSVC 7.1 `/O2 /Oy` uses `edx` exclusively to stage each stack argument (`[esp+0x18]` after each push) and compute the masked shift, then moves `eax` into `ecx` before `call 0x460920; ret 0x14`, yielding an exact 20/20 instruction match with 0 stack delta.
 */

#include "je_common.h"

extern uint32_t g_nObjectTypeMask;
extern uint32_t g_nObjectTypeShift;

class CGameEventDispatcher {
public:
    int DispatchEvent(uint32_t nObjectType, uint32_t nParam1, uint32_t nParam2, uint32_t nParam3, uint32_t nParam4, int bFlag, int nReserved);
};

struct CGameApp {
    uint8_t m_pad00[0xA0];
    CGameEventDispatcher* m_pEventDispatcher;
};

extern CGameApp* g_pGameApp;

class CGameObject {
public:
    uint32_t m_pad00[2];
    uint32_t m_nObjectFlags;

    int SendObjectEvent(uint32_t nParam1, uint32_t nParam2, uint32_t nParam3, uint32_t nParam4, uint32_t nUnused);
};

int CGameObject::SendObjectEvent(uint32_t nParam1, uint32_t nParam2, uint32_t nParam3, uint32_t nParam4, uint32_t nUnused) {
    (void)nUnused;
    CGameEventDispatcher* pDispatcher = g_pGameApp->m_pEventDispatcher;
    return pDispatcher->DispatchEvent(
        (m_nObjectFlags & g_nObjectTypeMask) >> g_nObjectTypeShift,
        nParam1, nParam2, nParam3, nParam4, 1, 0);
}
