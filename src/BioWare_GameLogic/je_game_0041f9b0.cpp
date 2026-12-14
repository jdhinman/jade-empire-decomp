// Function: je_game_0041f9b0
// Address:  0x0041f9b0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:56:14.660Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041f9b0
/*
 * Notes:
 * Role & Subsystem:
 * Derived action/controller constructor (`CGameBoundAction::CGameBoundAction`) in `BioWare_GameLogic.cpp`, called from `0x004E8D00` to construct a polymorphic `CGameBaseAction` subclass bound to an owner pointer and payload pointer.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 8 bytes via `ret 0x8`): pointer to `CGameBoundAction` (size >= `0x40` bytes).
 * - `pOwner` (`[esp+0x4]` at entry, `void*`): owner/parent object pointer forwarded to the base constructor `CGameBaseAction(pOwner)` (`0x00412450`) and also cached at `this + 0x3C`.
 * - `pPayload` (`[esp+0x8]` at entry, `void*`): secondary payload/context pointer stored at `this + 0x38`.
 * - `0x000`: vtable pointer, overwritten with `CGameBoundAction::vftable` (`0x006E376C`, first slot `0x00421560`) after base construction.
 * - `0x000..0x037`: `CGameBaseAction` base subobject (`0x38` bytes).
 * - `0x038`: `m_pPayload` (`void*`).
 * - `0x03C`: `m_pOwnerRef` (`void*`).
 * - Return (`EAX`, `CGameBoundAction*`): returns `this` per C++ constructor ABI.
 * 
 * Algorithm & Side Effects:
 * Preserves `this` in `ESI` and `pOwner` in `EDI`, invokes base constructor `CGameBaseAction::CGameBaseAction(pOwner)` (`0x00412450`), stores `pOwner` at `[this + 0x3C]` and `pPayload` at `[this + 0x38]`, installs the derived vtable (`0x006E376C`) at `[this]`, and returns `this` in `EAX`.
 * 
 * Edge Cases & Invariants:
 * No null checks are performed on `pOwner` or `pPayload`; any validation is deferred to `CGameBaseAction` or subsequent virtual calls. Because `CGameBaseAction` is non-throwing and no member subobjects have destructors, no SEH unwind frame is emitted.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `pOwner` is cached in `EDI` across the base constructor call, `[esi+0x3c]` is written before `[esi+0x38]`, `pop edi` is interleaved before the vtable store (`mov DWORD PTR [esi], <vftable>`), and the function finishes with `mov eax, esi; pop esi; ret 0x8`.
 */

#include "je_common.h"

class CGameBaseAction {
public:
    CGameBaseAction(void* pOwner) throw();
    virtual void Execute();

    unsigned char m_aBaseData[0x34]; // 0x04..0x37
};

class CGameBoundAction : public CGameBaseAction {
public:
    CGameBoundAction(void* pOwner, void* pPayload);
    virtual void Execute();

    void* m_pPayload;                // 0x38
    void* m_pOwnerRef;               // 0x3C
};

CGameBoundAction::CGameBoundAction(void* pOwner, void* pPayload)
    : CGameBaseAction(pOwner)
{
    m_pOwnerRef = pOwner;
    m_pPayload = pPayload;
}
