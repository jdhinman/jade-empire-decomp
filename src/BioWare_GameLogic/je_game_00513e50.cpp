// Function: je_game_00513e50
// Address:  0x00513e50 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:28:31.605Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513e50
/*
 * Notes:
 * Function role and subsystem:
 * Member accessor `CAreaMap::GetMapName` in the BioWare game logic subsystem (associated with `careamap.cpp`, adjacent to `mapselect` and `mappoint` area-map strings). It returns a copy of the `CExoString` member stored at offset `+0x40` by value.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CAreaMap*`) in `ecx` and MSVC's hidden return-value pointer (`CExoString* pResult`) passed as `[esp+0x4]` (callee-cleaned via `ret 0x4`).
 * - `this + 0x40`: `CExoString m_sMapName` (8-byte BioWare string object).
 * 
 * Algorithm and side effects:
 * 1. Allocates a 4-byte local stack slot (`push ecx`) used by MSVC's return-value construction tracking, saves `esi`, and loads the hidden return pointer into `esi`.
 * 2. Computes `&this->m_sMapName` (`add ecx, 0x40`) and pushes it as the source reference for `CExoString`'s copy constructor.
 * 3. Sets `ecx = esi` (destination `CExoString*`), initializes the compiler tracking slot to `0`, and invokes `CExoString::CExoString(const CExoString&)` (at VA 0x004238C0).
 * 4. Returns `esi` (the constructed `CExoString*` destination) in `eax`, restores `esi`, pops the scratch slot, and returns (`ret 0x4`).
 * 
 * Edge cases and compiler codegen:
 * Under MSVC 7.1 `/O2 /Oy /EHsc`, returning a non-trivial class (`CExoString`) by value emits the exact 12-instruction hidden-pointer copy-constructor sequence with a 4-byte `push ecx` / `mov [esp+0x8], 0` tracking slot.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString(const CExoString& rhs);
    ~CExoString();
};

class CAreaMap {
public:
    unsigned char m_pad00[0x40];
    CExoString m_sMapName;

    CExoString GetMapName();
};

CExoString CAreaMap::GetMapName() {
    return m_sMapName;
}
