// Function: je_game_00505990
// Address:  0x00505990 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:01:44.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00505990
/*
 * Notes:
 * CNWSEffectListHandler::OnEffectRemoved (BioWare_GameLogic.cpp, 0x00505990, 43B) dispatches a game effect callback by indexing a table of single-inheritance member-function pointers using the effect's 16-bit type ID.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CNWSEffectListHandler` instance (`__thiscall`, 2 stack arguments, `ret 8`).
 *   - `+0x0C`: `EffectHandlerFn* m_pEffectHandlers` — array of 56 4-byte member-function pointers (`int32_t (CNWSEffectListHandler::*)(CWSObject*, CGameEffect*)`).
 * - `pObject` (`[esp+0x4]`): target `CWSObject*` forwarded unchanged on the stack.
 * - `pEffect` (`[esp+0x8]`): `CGameEffect*` whose `uint16_t m_nType` resides at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Reads `int32_t nType = pEffect->m_nType` (`movzx eax, WORD PTR [edx+0x8]`).
 * 2. Checks `nType > 0 && nType < 56` (`0x38` effect types).
 * 3. Loads `pfnHandler = m_pEffectHandlers[nType]`; if non-null, tail-calls `(this->*pfnHandler)(pObject, pEffect)`.
 * 4. If `nType` is out of range or has no registered handler, returns `1`.
 * 
 * Edge Cases & Codegen:
 * Assumes `pEffect` and `m_pEffectHandlers` are non-null. Because the single-inheritance PMF has size 4 and identical `__thiscall` signature, MSVC 7.1 `/O2` emits a sibling tail call (`mov [esp+8], edx; jmp eax`), popping `esi` between `test eax, eax` and `je` so the tail jump has zero stack cleanup overhead.
 */

#include "je_common.h"

class CWSObject;

class CGameEffect {
public:
    uint64_t m_nID;
    uint16_t m_nType;
};

class CNWSEffectListHandler {
public:
    typedef int32_t (CNWSEffectListHandler::*EffectHandlerFn)(CWSObject*, CGameEffect*);

    uint8_t m_pad00[0xC];
    EffectHandlerFn* m_pEffectHandlers;

    int32_t OnEffectRemoved(CWSObject* pObject, CGameEffect* pEffect);
};

int32_t CNWSEffectListHandler::OnEffectRemoved(CWSObject* pObject, CGameEffect* pEffect) {
    int32_t nType = pEffect->m_nType;
    if (nType > 0 && nType < 56) {
        EffectHandlerFn pfnHandler = m_pEffectHandlers[nType];
        if (pfnHandler != 0) {
            return (this->*pfnHandler)(pObject, pEffect);
        }
    }
    return 1;
}
