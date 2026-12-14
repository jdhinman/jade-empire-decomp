// Function: je_game_00693680
// Address:  0x00693680 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:13:40.452Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693680
/*
 * Notes:
 * Role & Subsystem:
 * Default constructor (`CGameArcController::CGameArcController`) in `BioWare_GameLogic.cpp` for a polymorphic `CGameBaseController` subclass that initializes two angular/arc floating-point thresholds at offsets `0x130` (`45.0f`) and `0x134` (`180.0f`).
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, no stack arguments): pointer to `CGameArcController` (size >= `0x138` bytes).
 * - `0x000`: vtable pointer, overwritten with `CGameArcController::vftable` (`0x00714E38`, first slot `0x00682EC0`) after base construction.
 * - `0x000..0x12F`: `CGameBaseController` base subobject (`0x130` bytes), constructed by `0x00689520`.
 * - `0x130`: `m_fHalfArcDegrees` (`float`), initialized to `45.0f` (`0x42340000`).
 * - `0x134`: `m_fFullArcDegrees` (`float`), initialized to `180.0f` (`0x43340000`).
 * - Return (`EAX`, `CGameArcController*`): returns `this` per C++ constructor ABI.
 * 
 * Algorithm & Side Effects:
 * Preserves `this` in `ESI`, invokes base constructor `CGameBaseController::CGameBaseController()` (`0x00689520`), installs the derived vtable (`0x00714E38`) at `[this]`, writes `45.0f` to `[this + 0x130]` and `180.0f` to `[this + 0x134]`, and returns `this` in `EAX`.
 * 
 * Edge Cases & Invariants:
 * Because `CGameBaseController::CGameBaseController()` is non-throwing and no member subobjects have destructors, no SEH unwind frame (`fs:[0]`) is installed.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), constant `float` assignments to memory (`45.0f` and `180.0f`) are lowered directly to immediate 32-bit integer `mov DWORD PTR` stores (`0x42340000` and `0x43340000`) without touching the x87 FPU stack, finishing with `mov eax, esi; pop esi; ret`.
 */

#include "je_common.h"

class CGameBaseController {
public:
    CGameBaseController() throw();
    virtual void Update();

    unsigned char m_aBaseData[0x12C]; // 0x004..0x12F
};

class CGameArcController : public CGameBaseController {
public:
    CGameArcController();
    virtual void Update();

    float m_fHalfArcDegrees;          // 0x130
    float m_fFullArcDegrees;          // 0x134
};

CGameArcController::CGameArcController()
    : CGameBaseController()
{
    m_fHalfArcDegrees = 45.0f;
    m_fFullArcDegrees = 180.0f;
}
