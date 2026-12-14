// Function: je_game_0068de70
// Address:  0x0068de70 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:32:14.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068de70
/*
 * Notes:
 * Subsystem & Role:
 * Default constructor (`CMiniGame::CMiniGame`, setting vtable `0x007138b4` whose slot 0 is `CMiniGame::ScalarDeletingDestructor` at `0x00681790`, adjacent to `mgobjmanager.cpp`) in `BioWare_GameLogic.cpp`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` constructor convention (`this` passed in `ECX`, returned in `EAX`, plain `ret`):
 * - `this + 0x00..+0xd3`: `CMGObjectBase` base sub-object constructed via `0x00686240`.
 * - `this + 0xd4` (`m_nStateA`): 32-bit field zero-initialized.
 * - `this + 0xd8` (`m_nStateB`): 32-bit field zero-initialized.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves `ESI`, caches `this` (`ECX`) in `ESI`, and invokes base constructor `CMGObjectBase::CMGObjectBase()` (`0x00686240`).
 * 2. Clears `EAX` (`xor eax, eax`), zeroes `[esi+0xd4]` and `[esi+0xd8]`, and installs the `CMiniGame` vtable pointer `0x007138b4` into `[esi]`.
 * 3. Returns `this` (`ESI`) in `EAX` and restores `ESI`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, constructing a derived class with two zero-initialized members schedules the vtable store after the two zero stores, matching all 10 instructions (32 bytes) with zero stack delta.
 */

class CMGObjectBase {
public:
    unsigned char m_pad04[0xd0];
    CMGObjectBase();
    virtual ~CMGObjectBase();
};

class CMiniGame : public CMGObjectBase {
public:
    int m_nStateA;
    int m_nStateB;

    CMiniGame();
    virtual ~CMiniGame();
};

CMiniGame::CMiniGame()
    : m_nStateA(0)
    , m_nStateB(0)
{
}
