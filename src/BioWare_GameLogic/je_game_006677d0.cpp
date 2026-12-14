// Function: je_game_006677d0
// Address:  0x006677d0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:26:16.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006677d0
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CXbInput::InitializeKeyBindings` in the input subsystem (associated with `xbinput.cpp` and `CXbInput::GetGUIInput()`). It forwards three internal binding-table member arrays along with the entry count (`0x29` = 41) and mode flag (`0`) to the shared binding-table initializer.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CXbInput*`) passed in `ecx` and no stack parameters (`ret`).
 * - `this + 0xD818`: `m_aKeyMapPrimary` (primary key/control binding array).
 * - `this + 0xDC98`: `m_aKeyMapSecondary` (secondary binding array).
 * - `this + 0xDD48`: `m_aKeyMapState` (binding state array).
 * 
 * Algorithm and side effects:
 * 1. Pushes `0` (`nFlags`) and `0x29` (`nCount` = 41).
 * 2. Computes and pushes the addresses of `m_aKeyMapState` (`ecx + 0xDD48`), `m_aKeyMapSecondary` (`ecx + 0xDC98`), and `m_aKeyMapPrimary` (`ecx + 0xD818`).
 * 3. Calls `CXbInput::InitBindingTable` (at VA 0x006676C0) with `this` still in `ecx` and returns.
 * 
 * Edge cases and compiler codegen:
 * Under MSVC 7.1 `/O2 /Oy`, `this` remains undisturbed in `ecx` while `eax` and `edx` compute the three member offsets via `lea`, producing a frameless 10-instruction forwarding method.
 */

class CXbInput {
public:
    unsigned char m_pad00[0xD818];
    unsigned char m_aKeyMapPrimary[0x480];
    unsigned char m_aKeyMapSecondary[0xB0];
    unsigned char m_aKeyMapState[0x100];

    void InitBindingTable(void* pPrimary, void* pSecondary, void* pState, int nCount, int nFlags);
    void InitializeKeyBindings();
};

void CXbInput::InitializeKeyBindings() {
    InitBindingTable(m_aKeyMapPrimary, m_aKeyMapSecondary, m_aKeyMapState, 0x29, 0);
}
