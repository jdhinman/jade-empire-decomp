// Function: je_game_00687b70
// Address:  0x00687b70 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:12:25.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687b70
/*
 * Notes:
 * BioWare Aurora Engine gameplay effect constructor (BioWare_GameLogic.cpp, VA 0x00687b70, 38 bytes): `CGameEffectDerived::CGameEffectDerived()`, a `__thiscall` derived-class constructor that invokes its base class constructor, installs its vtable pointer, and initializes two trailing float fields to `0.0f` and `1.0f`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGameEffectDerived`, returned in `eax` per the C++ constructor ABI.
 * - Base sub-object `CGameEffectBase` (`this+0x00..0xd3`, size `0xd4`): initialized by `CGameEffectBase::CGameEffectBase()` (VA 0x00686240).
 * - `vtable` (`this+0x00`): overwritten with `CGameEffectDerived`'s vtable pointer (VA 0x0071416c).
 * - `float m_fElapsedTime` (`this+0xd4`): initialized to `0.0f` (0x00000000).
 * - `float m_fTimeScale` (`this+0xd8`): initialized to `1.0f` (0x3f800000).
 * 
 * Algorithm & Side Effects:
 * - Calls `CGameEffectBase::CGameEffectBase()` on `this`, overwrites `[this]` with the derived vtable, sets `m_fElapsedTime = 0.0f` and `m_fTimeScale = 1.0f`, and returns `this`.
 * - No exception-handling frame is needed because neither member initializer can throw after base construction completes.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Saves `esi` to hold `this` across the base constructor call, emits direct immediate `mov DWORD PTR` stores for `0.0f` (`0x0`) and `1.0f` (`0x3f800000`) without touching x87 registers, moves `esi` to `eax`, restores `esi`, and returns.
 */

class CGameEffectBase {
public:
    unsigned char m_pad04[0xd0];

    CGameEffectBase();
    virtual ~CGameEffectBase();
};

class CGameEffectDerived : public CGameEffectBase {
public:
    float m_fElapsedTime;
    float m_fTimeScale;

    CGameEffectDerived();
    virtual ~CGameEffectDerived();
};

CGameEffectDerived::CGameEffectDerived()
    : CGameEffectBase(), m_fElapsedTime(0.0f), m_fTimeScale(1.0f) {
}
