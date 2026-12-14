// Function: je_game_0068e080
// Address:  0x0068e080 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:13:29.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e080
/*
 * Notes:
 * BioWare Aurora Engine gameplay effect constructor (BioWare_GameLogic.cpp, VA 0x0068e080, 38 bytes): `CGameEffectRangeNode::CGameEffectRangeNode()`, a `__thiscall` derived-class constructor that constructs its `0xf4`-byte base sub-object, installs the derived vtable, and initializes two trailing float bounds to `0.0f` and `FLT_MAX`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGameEffectRangeNode`, returned in `eax` per the C++ constructor ABI.
 * - Base sub-object `CGameEffectNodeBase` (`this+0x00..0xf3`, size `0xf4`): initialized via `CGameEffectNodeBase::CGameEffectNodeBase()` (VA 0x006866a0).
 * - `vtable` (`this+0x00`): set to `CGameEffectRangeNode`'s vtable pointer (VA 0x007147f0).
 * - `float m_fMinDistance` (`this+0xf4`): initialized to `0.0f` (0x00000000).
 * - `float m_fMaxDistance` (`this+0xf8`): initialized to `FLT_MAX` (`3.402823466e+38f`, bit pattern `0x7f7fffff`).
 * 
 * Algorithm & Side Effects:
 * - Runs the base constructor, overwrites `[this]` with the derived vtable, sets `m_fMinDistance = 0.0f` and `m_fMaxDistance = FLT_MAX`, and returns `this`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Saves `esi` for `this` across the base constructor call, emits immediate `mov DWORD PTR` stores for `0x0` and `0x7f7fffff` directly to memory without touching x87 FPU registers, returns `esi` in `eax`, and restores `esi`.
 */

class CGameEffectNodeBase {
public:
    unsigned char m_pad04[0xf0];

    CGameEffectNodeBase();
    virtual ~CGameEffectNodeBase();
};

class CGameEffectRangeNode : public CGameEffectNodeBase {
public:
    float m_fMinDistance;
    float m_fMaxDistance;

    CGameEffectRangeNode();
    virtual ~CGameEffectRangeNode();
};

CGameEffectRangeNode::CGameEffectRangeNode()
    : CGameEffectNodeBase(), m_fMinDistance(0.0f), m_fMaxDistance(3.402823466e+38f) {
}
