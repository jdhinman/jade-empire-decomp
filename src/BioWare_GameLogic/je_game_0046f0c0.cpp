// Function: je_game_0046f0c0
// Address:  0x0046f0c0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:53.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f0c0
/*
 * Notes:
 * Subsystem & Role:
 * String getter (`CGameObject::GetTag`, adjacent to `CGameObject::VisualEffect_Create` and `cgameobject.h`) in `BioWare_GameLogic.cpp` that returns a copy of the `CExoString` member at offset `+0x68` by value.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` hidden-return-slot convention (`this` in `ECX`, pointer to caller-allocated `CExoStringObj` return slot at `[esp+0xc]` after prologue pushes, callee-cleaned via `ret 0x4`):
 * - `this + 0x68` (`m_sTag`): embedded `CExoStringObj` member copied into the hidden return slot.
 * Returns the hidden return-slot pointer in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 4 bytes on the stack (`push ecx`) for MSVC's internal return-object construction flag and saves `ESI`.
 * 2. Loads the hidden return-slot pointer into `ESI`, computes `&this->m_sTag` (`ecx + 0x68`), pushes it, sets `ECX = ESI`, zeroes the construction flag `[esp+0x8] = 0`, and invokes `CExoStringObj::CExoStringObj(const CExoStringObj&)` (`0x00653540`).
 * 3. Returns `ESI` in `EAX`, restores `ESI` and stack, and pops the hidden pointer (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * Returning a class with a non-trivial copy constructor by value (`return m_sTag;`) causes MSVC 7.1 `/O2 /Oy` to emit the hidden return-UDT flag (`push ecx` + `mov DWORD PTR [esp+0x8], 0x0`) and exact 12-instruction, 32-byte sequence with zero stack delta.
 */

class CExoStringObj {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoStringObj(const CExoStringObj& rOther);
    ~CExoStringObj() throw();
};

class CGameObject {
public:
    unsigned char m_pad00[0x68];
    CExoStringObj m_sTag;

    CExoStringObj GetTag();
};

CExoStringObj CGameObject::GetTag() {
    return m_sTag;
}
