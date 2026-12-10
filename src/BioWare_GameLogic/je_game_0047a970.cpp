// Function: je_game_0047a970
// Address:  0x0047a970 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:57:34.831Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a970
/*
 * Notes:
 * Subsystem: NWScript Engine Type-Name Reflection (`GetScriptTypeName`, BioWare_GameLogic.cpp).
 * Role: Maps an integer NWScript engine-structure type index (`0`, `1`, `2`) to its corresponding `CExoString` type name (`"effect"`, `"event"`, `"location"`), returning an empty `CExoString("")` for any unrecognized type ID.
 * 
 * Parameters & ABI (`ret 0x8`):
 * - Hidden sret pointer (`CExoString*`, `[esp+0x4]`): caller-allocated `CExoString` destination constructed in-place via `CExoString::CExoString(const char*)` (`0x6534b0`) and returned in `eax`.
 * - `nType` (`int`, `[esp+0x8]`): engine-structure type identifier (`0` = `effect`, `1` = `event`, `2` = `location`).
 * 
 * Algorithm & Codegen Details:
 * Tests `nType` sequentially against `0`, `1`, and `2`, constructing the returned `CExoString` directly in the caller's hidden return slot (`esi`) with `"effect"` (`0x6eb0ec`), `"event"` (`0x6eb0e4`), `"location"` (`0x6eb0d8`), or `""` (`0x6e1635`) and returning `esi` in `eax`. MSVC 7.1 reserves a 4-byte stack slot (`push ecx; mov [esp+0x4], 0`) for its hidden sret construction-state tracker whenever a function returns a class with a non-trivial constructor across multiple return statements. Modders adding custom NWScript engine struct types can extend this dispatch alongside the script VM type table.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString(const char* sText);
    ~CExoString();
};

CExoString __stdcall GetScriptTypeName(int nType) {
    if (nType == 0) {
        return CExoString("effect");
    }
    if (nType == 1) {
        return CExoString("event");
    }
    if (nType == 2) {
        return CExoString("location");
    }
    return CExoString("");
}
