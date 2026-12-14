// Function: je_game_0068a790
// Address:  0x0068a790 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:24:02.237Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a790
/*
 * Notes:
 * Function Role & Subsystem:
 * CGameEntityDerived::CGameEntityDerived (BioWare_GameLogic.cpp) is the default constructor for a polymorphic game-logic entity class derived from CGameEntityBase, initializing the base subobject, installing the derived vtable, and zero-initializing four trailing 32-bit member fields.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall constructor taking `this` in ECX, zero stack arguments, and returning `this` in EAX.
 * Key object offsets:
 * - +0x00 (vtable pointer): overwritten with the derived class vftable pointer after base construction.
 * - +0x04..+0x14F: inherited CGameEntityBase fields initialized by `CGameEntityBase::CGameEntityBase()`.
 * - +0x150, +0x154, +0x158, +0x15C: four derived-class 32-bit fields (`m_nField150`..`m_nField15C`) zero-initialized during construction.
 * 
 * Algorithm, Side Effects & Invariants:
 * 1. Invokes the base-class constructor `CGameEntityBase::CGameEntityBase()`.
 * 2. Zero-initializes the four contiguous 32-bit derived members at `+0x150` through `+0x15C`.
 * 3. Installs the derived vtable pointer at `[this+0x00]` and returns `this`.
 * No exception-handling frame is needed because the base class has no non-trivial destructor.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) saves `this` in ESI, reuses ECX directly for the base constructor call, clears EAX once with `xor eax, eax` to store all four zero fields sequentially, and schedules the vtable store `mov DWORD PTR [esi], <vftable>` after the four zero stores before returning `this` in EAX.
 */

class CGameEntityBase {
public:
    CGameEntityBase();
    virtual void Update();

    uint8_t m_pad04[0x14C];
};

class CGameEntityDerived : public CGameEntityBase {
public:
    uint32_t m_nField150;
    uint32_t m_nField154;
    uint32_t m_nField158;
    uint32_t m_nField15C;

    CGameEntityDerived();
    virtual void Update();
};

CGameEntityDerived::CGameEntityDerived()
    : CGameEntityBase()
    , m_nField150(0)
    , m_nField154(0)
    , m_nField158(0)
    , m_nField15C(0)
{
}
